from TNAnalysis.config import (
    Hist,
    JobConfigBase,
    Range,
    Variation,
    add_log_plots,
    linear_scale,
    log_scale,
)
from TNAnalysis.enums import (
    ChargeFlip,
    Fill,
    LeptonChannel,
    LeptonSign,
    Quantity,
    Trigger,
)
from ttHcc.common import Samples

massEdges = linear_scale(50, 100, 150)
pEdges = log_scale(30, 30, 1000)
pEdgesLin = linear_scale(15, 0, 150)
etaEdges = linear_scale(60, -3, 3, False)
etaEdgesPlot = linear_scale(30, -3, 3, False)
phiEdges = linear_scale(650, -3.25, 3.25, False)
phiEdgesPlot = linear_scale(26, -3.25, 3.25, False)


def generate_histograms():
    h = [
        Hist(Quantity.Mass2a, massEdges),
        Hist(Quantity.Mass2j, massEdges),
        Hist(Quantity.Ptl1, pEdges, True),
        Hist(Quantity.Ptl1, pEdgesLin, suffix="xlin", plot_only=True),
        Hist(Quantity.Etal1, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Phil1, phiEdges, binEdgesPlot=phiEdgesPlot),
        Hist(Quantity.Ptl2, pEdges, True),
        Hist(Quantity.Ptl2, pEdgesLin, suffix="xlin", plot_only=True),
        Hist(Quantity.Etal2, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Phil2, phiEdges, binEdgesPlot=phiEdgesPlot),
        Hist(Quantity.Pta1, pEdges, True),
        Hist(Quantity.Pta1, pEdgesLin, suffix="xlin", plot_only=True),
        Hist(Quantity.Pta2, pEdges, True),
        Hist(Quantity.Pta2, pEdgesLin, suffix="xlin", plot_only=True),
        Hist(Quantity.Ptb1, pEdges, True),
        Hist(Quantity.Ptb1, pEdgesLin, suffix="xlin", plot_only=True),
        Hist(Quantity.Ptb2, pEdges, True),
        Hist(Quantity.Ptb2, pEdgesLin, suffix="xlin", plot_only=True),
        Hist(Quantity.Ptj1, pEdges, True),
        Hist(Quantity.Ptj1, pEdgesLin, suffix="xlin", plot_only=True),
        Hist(Quantity.Ptj2, pEdges, True),
        Hist(Quantity.Ptj2, pEdgesLin, suffix="xlin", plot_only=True),
    ]

    h = add_log_plots(h)
    for hist in h:
        if hist.logy:
            hist.ymin = 0.01

    return h


class JobConfig(JobConfigBase):
    disableFakes = True
    eventsPerJob = 5000000
    fillMode = Fill.DiLepton
    triggerType = Trigger.SingleLepton
    chargeFlipMode = ChargeFlip.Egamma
    channels = [
        LeptonChannel.DiLepton,
        LeptonChannel.DiElectron,
        LeptonChannel.DiMuon,
        LeptonChannel.ElectronMuon,
    ]
    minJets = 2
    variations = [
        Variation(
            "any",
            LeptonSign.AnySign,
            "Jet peak, any jets",
            ranges=[
                Range(Quantity.NBJets, 2, "inf"),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 70, 110, inversed=True),
                Range(Quantity.Mass2a, 100, 150),
            ],
        ),
        Variation(
            "light",
            LeptonSign.AnySign,
            "Jet peak, light jets",
            ranges=[
                Range(Quantity.NBJets, 2, "inf"),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 70, 110, inversed=True),
                Range(Quantity.Mass2j, 100, 150),
            ],
        ),
    ]

    samples = Samples
    histograms = generate_histograms()
