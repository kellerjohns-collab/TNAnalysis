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



def generate_regions():
    variations = []

    pt2l_bins = [(75, 150), (150, 250), (250, 'inf')]
    nlj_bins = [('any', 0, 'inf'), ('0j', 0, 0), ('1j', 1, 1), ('2j', 2, 'inf')]

    for pt2l_min, pt2l_max in pt2l_bins:
        for suffix, nlj_min, nlj_max in nlj_bins:
            label = f'VHbb, {suffix.replace("j", " light jets")}, {pt2l_min}-{pt2l_max} GeV' if pt2l_max != 'inf' else f'VHbb, {suffix.replace("j", " light jets")}, ≥ {pt2l_min} GeV'
            name = f'VHbb{suffix}_{pt2l_min}_{pt2l_max}' if pt2l_max != 'inf' else f'VHbb{suffix}_{pt2l_min}'
            variations.append(
                Variation(name, LeptonSign.OppositeSign, label=label, ranges=[
                    Range(Quantity.Ptl1, 30, 'inf'),
                    Range(Quantity.Pt2l, pt2l_min, pt2l_max),
                    Range(Quantity.Mass2l, 81, 101, inversed=False),
                    Range(Quantity.NBJets, 2, 2),
                    Range(Quantity.NLightJets, nlj_min, nlj_max),
                ])
            )

    return variations


class JobConfig(JobConfigBase):
    disableFakes = True
    enableHiggs = False
    eventsPerJob = 5000000
    minJets = 2
    fillMode = Fill.DiLepton
    triggerType = Trigger.SingleLepton
    chargeFlipMode = ChargeFlip.Egamma
    channels = [
        LeptonChannel.DiLepton
    ]

    variations = generate_regions()

    samples = Samples
    signals = Signals
    histograms = generate_histograms()
