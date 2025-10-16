#! /usr/bin/env python
import ROOT
ROOT.gROOT.SetBatch(True)

from TNAnalysis.enums import channel_id, quantity_name
from TNAnalysis.script import argparser
import copy
import lhapdf
import numpy as np

from importlib import import_module
from os import environ
from re import sub


def hist_to_array_1D(folder, item):
    hist = folder.Get(item if isinstance(item, str) else item.GetName())
    return np.array([
        hist.GetBinContent(i) for i in range(1, hist.GetNbinsX() + 1)
    ])


def hist_to_array_2D(folder, item):
    hist = folder.Get(item if isinstance(item, str) else item.GetName())
    array = np.array([
        np.array(
            [hist.GetBinContent(i, j) for i in range(1, hist.GetNbinsX() + 1)]
        ) for j in range(1, hist.GetNbinsY() + 1)
    ])
    return array.flatten()


def process_histogram(pset, histograms, hist_nominal, name, channel):
    # AlphaS variations
    if len(histograms) != pset.size:
        print("Processing AlphaS variations for quantity '{}' and channel '{}'".format(
            name, channel))

        as_1down = histograms[pset.size]
        as_1up = histograms[pset.size + 1]

        asvars_1down = np.absolute(as_1down - hist_nominal)
        asvars_1up = np.absolute(as_1up - hist_nominal)
        asvars = (asvars_1down + asvars_1up) / 2

    # PDF variations
    print("Processing PDF variations for quantity '{}' and channel '{}'".format(
        name, channel))

    bins = len(histograms[0])
    pdfvars = np.zeros((pset.size, bins))
    for var in range(pset.size):
        pdfvars[var, :] = histograms[var]

    pdfcen = np.array(
        [pset.uncertainty(pdfvars[:, i]).central for i in range(bins)]
    )
    pdfsym = np.array(
        [pset.uncertainty(pdfvars[:, i]).errsymm for i in range(bins)]
    )
    # pdfup = np.array(
    #     [pset.uncertainty(pdfvars[:, i]).errplus for i in range(bins)]
    # )
    # pdfdown = np.array(
    #     [pset.uncertainty(pdfvars[:, i]).errminus for i in range(bins)]
    # )

    # Final combined uncertainty
    print("Processing final uncertainty for quantity '{}' and channel '{}'".format(
        name, channel))

    if len(histograms) != pset.size:
        finalvar = np.sqrt(np.square(asvars) + np.square(pdfsym))
    else:
        finalvar = pdfsym

    # print(finalvar)
    print()

    return pdfcen, finalvar


def process_channel(pset, folders, items, is_2d, name, channel):
    folder_nominal, folder, folder_1up, folder_1down = folders

    outname = items[0].GetName()
    outname = sub(r'_GEN_.*', '', outname)

    if is_2d:
        histograms = [hist_to_array_2D(folder, item) for item in items]
        hist_nominal_array = hist_to_array_2D(folder_nominal, outname)
    else:
        histograms = [hist_to_array_1D(folder, item) for item in items]
        hist_nominal_array = hist_to_array_1D(folder_nominal, outname)

    central, variation = process_histogram(
        pset, histograms, hist_nominal_array, name, channel)

    hist_nominal = folder_nominal.Get(outname)
    hist_1up = folder.Get(items[0].GetName()).Clone(outname)
    hist_1down = folder.Get(items[0].GetName()).Clone(outname)

    if is_2d:
        n_x = hist_1up.GetNbinsX()
        n_y = hist_1up.GetNbinsY()
        for i in range(n_x):
            for j in range(n_y):
                rel = variation[j * n_x + i] / central[j *
                                                       n_x + i] if central[j * n_x + i] > 0 else 0
                hist_1up.SetBinContent(
                    i + 1, j + 1, max(0., hist_nominal.GetBinContent(i + 1, j + 1) * (1.0 + rel)))
                hist_1down.SetBinContent(
                    i + 1, j + 1, max(0., hist_nominal.GetBinContent(i + 1, j + 1) * (1.0 - rel)))
    else:
        for i in range(hist_1up.GetNbinsX()):
            rel = variation[i] / central[i] if central[i] > 0 else 0
            hist_1up.SetBinContent(
                i + 1, max(0., hist_nominal.GetBinContent(i + 1) * (1.0 + rel)))
            hist_1down.SetBinContent(
                i + 1, max(0., hist_nominal.GetBinContent(i + 1) * (1.0 - rel)))

    folder_1up.cd()
    hist_1up.Write()

    folder_1down.cd()
    hist_1down.Write()


def process_folder(args, analysis_job, file, folder_name, pset, sample):
    keys = [key.GetName() for key in file.GetListOfKeys()]
    if f'{folder_name}_{sample}' not in keys:
        return

    print(f'{folder_name}_{sample}')

    folder_nominal = file.Get(f'THEORY_NOSYS_{sample}/hist')
    folder = file.Get(f'{folder_name}_{sample}/hist')
    folder_1up = file.Get(f'{folder_name}_{sample}__1up/hist')
    folder_1down = file.Get(f'{folder_name}_{sample}__1down/hist')
    folders = (folder_nominal, folder, folder_1up, folder_1down)
    items_all = folder.GetListOfKeys()

    for v in analysis_job.JobConfig.variations:
        print(f'Variation: {v.id}')

        for h in analysis_job.JobConfig.histograms:
            if not h.systematics or h.logyAuto:
                continue

            if h.variations and v.id not in h.variations:
                continue

            histName = quantity_name(h.quantity)
            if h.suffix:
                histName += f'_{h.suffix}'

            # loop over all channels
            for channel in analysis_job.JobConfig.channels:
                ch = channel_id(channel)
                items = []
                for i in items_all:
                    i_name = str(i.GetName()).split('_GEN')[0]
                    if i_name == f'{ch}_{v.id}_{histName}':
                        items.append(i)

                process_channel(pset, folders, items, False, histName, ch)

        if not args.unfolding_signal:
            continue

        for h in analysis_job.JobConfig.histograms2D:
            if not h.systematics:
                continue

            if h.variations and v.id not in h.variations:
                continue

            histName = f'{quantity_name(h.quantityX)}_{quantity_name(h.quantityY)}'
            if h.suffix:
                histName += f'_{h.suffix}'

            # loop over all channels
            for channel in analysis_job.JobConfig.channels:
                ch = channel_id(channel)
                items = []
                for i in items_all:
                    i_name = str(i.GetName()).split('_GEN')[0]
                    if i_name == f'{ch}_{v.id}_{histName}':
                        items.append(i)

                process_channel(pset, folders, items, True, histName, ch)

    # Cleanup
    file.rmdir(f'{folder_name}_{sample}')


def execute(opt, args):
    analysis = environ['ANALYSIS_NAME']
    analysis_job = import_module(f"{analysis}.{opt['job']}")
    sample = opt['sample']

    print(sample)

    from ROOT import TFile
    file = TFile(opt['output'], 'update')

    if opt['PDF4LHC']:
        if ('singletop_inclusive_Wt_DR_dyn' in sample) or ("MiNNLO" in sample and "stable" in sample):
            pset = lhapdf.getPDFSet('PDF4LHC21_40_pdfas')
        elif "MiNNLO" in sample:
            pset = lhapdf.getPDFSet('NNPDF30_nnlo_as_0118')
        elif ('singletop' in sample and 'dyn' in sample) or ('ttbar' in sample and 'madspin' in sample):
            pset = lhapdf.getPDFSet('PDF4LHC15_nlo_30_pdfas')
        elif 'ttbar' in sample or 'singletop' in sample:
            pset = lhapdf.getPDFSet('PDF4LHC15_nlo_30')
        elif 'diboson' in sample or 'Wjets' in sample or 'Zjets' in sample or 'multiboson' in sample:
            pset = lhapdf.getPDFSet('PDF4LHC15_nnlo_30_pdfas')
        else:
            print('Error: Unknown sample for theory systematics!')
            exit(1000)
    else:
        if 'SeeSaw' in analysis and ('sig' in sample or 'recast' in sample):
            pset = lhapdf.getPDFSet('NNPDF30_lo_as_0130')
        elif 'DCH' in analysis and ('sig' in sample or 'recast' in sample):
            pset = lhapdf.getPDFSet('NNPDF23_lo_as_0130_qed')
        elif "MiNNLO" in sample:
            pset = lhapdf.getPDFSet('NNPDF30_nnlo_as_0118')
        elif 'ttbar' in sample or 'singletop' in sample:
            pset = lhapdf.getPDFSet('NNPDF30_nlo_as_0118')
        elif 'diboson' in sample or 'Wjets' in sample or 'Zjets' in sample or 'multiboson' in sample:
            pset = lhapdf.getPDFSet('NNPDF30_nnlo_as_0118_hessian')
        else:
            print('Error: Unknown sample for theory systematics!')
            exit(1000)

    # pdfs = pset.mkPDFs()

    unfolding_samples = analysis_job.JobConfig.unfoldingSamples
    for s in unfolding_samples:
        if s.id == sample:
            sample = 'signal'
            break

    variations = analysis_job.JobConfig.variations
    variations_matched = []
    for v in variations:
        if v.truth_match and not args.truth:
            new = copy.deepcopy(v)
            new.id = f'matched_{v.id}'
            variations_matched.append(new)
    variations += variations_matched

    if opt['PDF4LHC']:
        process_folder(args, analysis_job, file,
                       'THEORY_PDF4LHC_VARIATION', pset, sample)
    else:
        process_folder(args, analysis_job, file,
                       'THEORY_PDF_VARIATION', pset, sample)

    file.Close()


if __name__ == "__main__":
    # Parse the options
    parameters = [
        ('job', {'type': str, 'help': 'job path'}),
        ('sample', {'type': str, 'help': 'sample'}),
        ('output', {'type': str, 'help': 'output file'}),
        ('--PDF4LHC', {'dest': 'PDF4LHC',
                       'action': 'store_true', 'help': 'use PDF4LHC tree'}),
        ('--truth', {'dest': 'truth',
                     'action': 'store_true', 'help': 'truth tree'}),
        ('--unfolding-signal', {'dest': 'unfolding_signal',
                                'action': 'store_true', 'help': 'unfolding signal'}),
        ('--alternative', {'dest': 'alternative',
                           'action': 'store_true', 'help': 'alternative sample'})
    ]
    parser = argparser('postprocess_lhapdf', parameters)
    args = parser.parse_args()
    opt = vars(args)

    execute(opt, args)
