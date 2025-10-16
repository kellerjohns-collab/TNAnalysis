import math
import sys
from os import getenv
from pathlib import Path
from ROOT import TFile, TH1D

from ttHcc.common import Samples, SamplesMultijet, Signals

if len(sys.argv) > 2:
    job = sys.argv[1]
    lepton_channel = sys.argv[2]
else:
    print("Usage: python limits.py <job_name> <channel>")
    print("Allowed channel values: j, l, ll\n\n")
    sys.exit(1)

basePath = getenv('ANALYSIS_OUTPUT_DIR')
outPath = Path(basePath) / getenv('ANALYSIS_NAME') / job / 'latex'
inPath = Path(basePath) / getenv('ANALYSIS_NAME') / job / 'hist'
folder = 'NOSYS/hist'

charm_channels = ['TT','TM','TL','TN','MM','ML']
variable = 'massh'

if lepton_channel == 'j':
    bkg_samples = [x.id for x in SamplesMultijet if x.id not in ['fakes', 'ttH_cc']]
elif lepton_channel in ['l','ll']:
    bkg_samples = [x.id for x in Samples if x.id not in ['fakes', 'ttH_cc']]
else:
    print("Allowed channel values: j, l, ll\n\n")
sig_samples = [x.id for x in Signals]

def bkg_scale_factor(samples, hname):

    mc = get_yield([0,600],samples,hname)
    dataFile  = TFile(f'{inPath}/data.Nominal.root')
    data = get_yield([0,600],[dataFile],hname)
    return data/mc

def read_samples(samples):

    files = []
    for sample in samples:
        files.append(TFile(f'{inPath}/{sample}.Nominal.root'))
    return files

def get_yield(mh_range, samples, hname):

    tot_yield = 0.
    for sample in samples:
        sample_hist = sample.Get(hname)
        sample_yield = sample_hist.Integral(mh_range[0],mh_range[1])
        tot_yield = tot_yield + sample_yield
    return tot_yield

def get_sig2(mh_range, hname, sf=1.):

    b = sf*get_yield(mh_range, backgrounds, hname)
    s = get_yield(mh_range, signals, hname)
    return 2*((s + b)*math.log(1+s/b) - s)

def get_sig2_bins(mh_range, hname, bin_width, sf=1.):

    s2 = 0.
    for i in range(mh_range[0], mh_range[1], bin_width):
        b = sf*get_yield([i, i+bin_width-1], backgrounds, hname)
        s = get_yield([i, i+bin_width-1], signals, hname)

        if s<=0 or b<=0: continue
        s2 = s2 + 2*((s + b)*math.log(1 + s/b) - s)

    return s2

def evaluate_channels(mh_range, binned, bin_width, jet_channels, comb):

    column_comb = {}
    for charm_channel in charm_channels:
        column_comb[charm_channel] = 0.

    for jet_channel, line in jet_channels.items():
        totsig2 = 0.

        for charm_channel in charm_channels:

            hname = f'{folder}/{lepton_channel}_{charm_channel}{jet_channel}_{variable}'

            if lepton_channel == 'j':
                sf = bkg_scale_factor(backgrounds, hname)
            else:
                sf = 1.

            if binned: sig2 = get_sig2_bins(mh_range, hname, bin_width, sf)
            else: sig2 = get_sig2(mh_range, hname, sf)
            totsig2 = totsig2 + sig2
            column_comb[charm_channel] = column_comb[charm_channel] + sig2

            lim = 2./math.sqrt(sig2)
            line = f'{line} & {lim:.2f}'

        line = f'{line} & {2./math.sqrt(totsig2):.2f}'

        f.write(f'{line}\\\\\n')

    if comb:
        line = 'comb. '
        totsig2 = 0.

        for sig2 in column_comb.values():
            totsig2 = totsig2 + sig2

            line = f'{line} & {2./math.sqrt(sig2):.2f}'

        line = f'{line} & {2./math.sqrt(totsig2):.2f}'

        f.write('\\hline\n')
        f.write(f'{line}\\\\\n')

    f.write('\\hline\n')

def significance_table(mh_range, binned, bin_width=10):

    cs = len(charm_channels)*'c'
    f.write(f'\\begin{{tabular}}{{|c|{cs}|c|}}\n')
    f.write('\\hline\n')

    labels = ' & '.join(charm_channels)
    header = f' & {labels} & comb. '
    f.write(f'{header}\\\\\n')
    f.write('\\hline\n')
    f.write('\\hline\n')

    jet_channels = {"any": "any jets"}
    evaluate_channels(mh_range, binned, bin_width, jet_channels, False)
    f.write('\\hline\n')

    jet_channels = {"4j": "4 jets","5j": "5 jets","6j": "6 jets","7j": "7 jets","8j": "8+ jets"}
    evaluate_channels(mh_range, binned, bin_width, jet_channels, True)

    f.write('\end{tabular}\\\\\\\\\n\n')

backgrounds = read_samples(bkg_samples)
signals = read_samples(sig_samples)

f = open(f'{outPath}/limits.tex', 'w')

f.write('\\documentclass[11pt]{article}\n')
f.write('\\usepackage[table]{xcolor}\n')
f.write('\\usepackage{amsmath}\n')
f.write('\\begin{document}\n\n')
f.write('\n\n\n')

f.write('Limits [$\\sigma_{\\text{SM}}$], 100 GeV $< m_{H} <$ 150 GeV, inclusive:\n\n')
significance_table([100,150], False)

f.write('Limits [$\\sigma_{\\text{SM}}$], 100 GeV $< m_{H} <$ 150 GeV, bin width 10 GeV:\n\n')
significance_table([100,150], True, bin_width=10)

f.write('Limits [$\\sigma_{\\text{SM}}$], 100 GeV $< m_{H} <$ 150 GeV, bin width 5 GeV:\n\n')
significance_table([100,150], True, bin_width=5)

f.write('\end{document}\n')
