from TNAnalysis.enums import Fill, LeptonChannel, LeptonSign, Quantity, ChargeFlip, Trigger
from TNAnalysis.config import JobConfigBase, Hist, Range, Variation, add_log_plots, linear_scale

from ttHcc.common import Samples, Signals

massHEdges = linear_scale(50, 0, 500)
mass2lEdges = linear_scale(50, 0, 500)
mass2bEdges = linear_scale(50, 0, 500)
pEdges = linear_scale(20, 0, 500)
etaEdges = linear_scale(30, -3, 3, False)
phiEdges = linear_scale(26, -3.25, 3.25, False)
nJetsEdges = linear_scale(10, -0.5, 9.5, False)
pBJetEdges = linear_scale(25, 0, 500)
metEdges = linear_scale(40, 0, 1000)


def generate_histograms():
    h = [
        Hist(Quantity.MassH, massHEdges),
        Hist(Quantity.Mass2l, mass2lEdges),
        Hist(Quantity.Ptl1, pEdges),
        Hist(Quantity.Etal1, etaEdges),
        Hist(Quantity.Phil1, phiEdges),
        Hist(Quantity.Ptl2, pEdges),
        Hist(Quantity.Pt2l, pEdges),
        Hist(Quantity.NJets, nJetsEdges),
        Hist(Quantity.NLightJets, nJetsEdges),
        Hist(Quantity.Ptb1, pBJetEdges),
        Hist(Quantity.Ptb2, pBJetEdges),
        Hist(Quantity.Mass2b, mass2bEdges),
        Hist(Quantity.MET, metEdges),
    ]

    return add_log_plots(h)


from enum import Enum


class WP(Enum):
    Tight = 5
    Medium = 4
    Loose = 3
    Charm = 2
    NoTag = 1


selection = {}
selection[WP.Tight] = ['T', [4, 4]]
selection[WP.Medium] = ['M', [3, 3]]
selection[WP.Loose] = ['L', [2, 2]]
selection[WP.Charm] = ['C', [2, 5]]
selection[WP.NoTag] = ['N', [1, 1]]


def generate_regions(wps):
    variations = []

    pt2l_bins = [(75, 150), (150, 250), (250, 'inf')]
    nlj_bins = [('any', 0, 'inf'), ('0j', 0, 0), ('1j', 1, 1), ('2j', 2, 'inf')]

    for hj1 in wps:
        for hj2 in wps:
            if hj1.value < hj2.value:
                continue
            reg = selection[hj1][0] + selection[hj2][0]

            for pt2l_min, pt2l_max in pt2l_bins:
                for suffix, nlj_min, nlj_max in nlj_bins:
                    label = f'{reg}, {suffix.replace("j", "light jets")}, Pt2l: {pt2l_min}-{pt2l_max} GeV' if pt2l_max != 'inf' else f'{reg}, {suffix.replace("j", "light jets")}, Pt2l ≥ {pt2l_min} GeV'
                    name = f'{reg}{suffix}_{pt2l_min}_{pt2l_max}' if pt2l_max != 'inf' else f'{reg}{suffix}_{pt2l_min}'
                    variations.append(
                        Variation(name, LeptonSign.OppositeSign, label=label, ranges=[
                            Range(Quantity.Ptl1, 30, 'inf'),
                            Range(Quantity.Pt2l, pt2l_min, pt2l_max),
                            Range(Quantity.Mass2l, 81, 101, inversed=False),
                            Range(Quantity.NLightJets, nlj_min, nlj_max),
                            Range(Quantity.CharmQuantileHj1, selection[hj1][1][0], selection[hj1][1][1]),
                            Range(Quantity.CharmQuantileHj2, selection[hj2][1][0], selection[hj2][1][1]),
                        ])
                    )

    return variations


class JobConfig(JobConfigBase):
    disableFakes = True
    enableHiggs = True
    eventsPerJob = 5000000
    minJets = 2
    fillMode = Fill.DiLepton
    triggerType = Trigger.SingleLepton
    chargeFlipMode = ChargeFlip.Egamma
    channels = [
        LeptonChannel.DiLepton
    ]

    variations = generate_regions(
        [WP.Tight, WP.Medium, WP.Loose, WP.Charm, WP.NoTag])

    samples = Samples
    signals = Signals
    histograms = generate_histograms()
