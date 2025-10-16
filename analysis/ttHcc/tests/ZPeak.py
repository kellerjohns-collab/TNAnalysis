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
    sign_label,
)
from ttHcc.common import SamplesZ

massEdges = linear_scale(40, 50, 130)
pEdges = log_scale(30, 30, 1000)
pEdgesLin = linear_scale(15, 0, 150)
etaEdges = linear_scale(60, -3, 3, False)
etaEdgesPlot = linear_scale(30, -3, 3, False)
phiEdges = linear_scale(650, -3.25, 3.25, False)
phiEdgesPlot = linear_scale(26, -3.25, 3.25, False)


def generate_histograms():
    h = [
        Hist(Quantity.Mass2l, massEdges, fit=True),
        Hist(Quantity.Mass2l, massEdges),
        Hist(Quantity.Ptl1, pEdges, True),
        Hist(Quantity.Ptl1, pEdgesLin, suffix="xlin", plot_only=True),
        Hist(Quantity.Etal1, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Phil1, phiEdges, binEdgesPlot=phiEdgesPlot),
        Hist(Quantity.Ptl2, pEdges, True),
        Hist(Quantity.Ptl2, pEdgesLin, suffix="xlin", plot_only=True),
        Hist(Quantity.Etal2, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Phil2, phiEdges, binEdgesPlot=phiEdgesPlot),
    ]

    return add_log_plots(h)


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
            "scan",
            LeptonSign.AnySign,
            "Z-peak",
            ranges=[
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 60, 120),
            ],
        ),
        Variation(
            "scan",
            LeptonSign.OppositeSign,
            f"Z-peak, {sign_label(LeptonSign.OppositeSign)}",
            ranges=[
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 60, 120),
            ],
        ),
        Variation(
            "scan",
            LeptonSign.SameSign,
            f"Z-peak, {sign_label(LeptonSign.SameSign)}",
            ranges=[
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 60, 120),
            ],
        ),
        Variation(
            "2b",
            LeptonSign.AnySign,
            "Z-peak + 2b",
            ranges=[
                Range(Quantity.NBJets, 2, "inf"),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 60, 120),
            ],
        ),
        Variation(
            "2b",
            LeptonSign.OppositeSign,
            f"Z-peak + 2b, {sign_label(LeptonSign.OppositeSign)}",
            ranges=[
                Range(Quantity.NBJets, 2, "inf"),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 60, 120),
            ],
        ),
        Variation(
            "2b",
            LeptonSign.SameSign,
            f"Z-peak + 2b, {sign_label(LeptonSign.SameSign)}",
            ranges=[
                Range(Quantity.NBJets, 2, "inf"),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 60, 120),
            ],
        ),
    ]

    samples = SamplesZ
    histograms = generate_histograms()
