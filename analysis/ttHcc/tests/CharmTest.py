from TNAnalysis.config import (
    Hist,
    JobConfigBase,
    Range,
    Variation,
    add_log_plots,
    linear_scale,
)
from TNAnalysis.enums import (
    ChargeFlip,
    Fill,
    LeptonChannel,
    LeptonSign,
    Quantity,
    Trigger,
)
from ttHcc.common import Samples, Signals

massEdges = linear_scale(40, 0, 400)


def generate_histograms():
    h = [
        Hist(Quantity.MassH, massEdges),
    ]

    h = add_log_plots(h)
    for hist in h:
        if hist.logy:
            hist.ymin = 0.01

    return h


class JobConfig(JobConfigBase):
    signalMC = True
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
    minJets = 4
    variations = [
        Variation(
            "tight",
            LeptonSign.AnySign,
            "Charm tagging, TT",
            ranges=[
                Range(Quantity.NBJets, 2, 2),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 70, 110, inversed=True),
                Range(Quantity.CharmQuantileHj1, 4, 4),
                Range(Quantity.CharmQuantileHj2, 4, 4),
            ],
        ),
        Variation(
            "tight_noZveto",
            LeptonSign.AnySign,
            "Charm tagging, TT, no Z-veto",
            ranges=[
                Range(Quantity.NBJets, 2, 2),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.CharmQuantileHj1, 4, 4),
                Range(Quantity.CharmQuantileHj2, 4, 4),
            ],
        ),
        Variation(
            "tm",
            LeptonSign.AnySign,
            "Charm tagging, TM",
            ranges=[
                Range(Quantity.NBJets, 2, 2),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 70, 110, inversed=True),
                Range(Quantity.CharmQuantileHj1, 4, 4),
                Range(Quantity.CharmQuantileHj2, 3, 4),
            ],
        ),
        Variation(
            "tl",
            LeptonSign.AnySign,
            "Charm tagging, TL",
            ranges=[
                Range(Quantity.NBJets, 2, 2),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 70, 110, inversed=True),
                Range(Quantity.CharmQuantileHj1, 4, 4),
                Range(Quantity.CharmQuantileHj2, 2, 4),
            ],
        ),
        Variation(
            "tn",
            LeptonSign.AnySign,
            "Charm tagging, TN",
            ranges=[
                Range(Quantity.NBJets, 2, 2),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 70, 110, inversed=True),
                Range(Quantity.CharmQuantileHj1, 4, 4),
                Range(Quantity.CharmQuantileHj2, 1, 1),
            ],
        ),
        Variation(
            "medium",
            LeptonSign.AnySign,
            "Charm tagging, MM",
            ranges=[
                Range(Quantity.NBJets, 2, 2),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 70, 110, inversed=True),
                Range(Quantity.CharmQuantileHj1, 3, 4),
                Range(Quantity.CharmQuantileHj2, 3, 4),
            ],
        ),
        Variation(
            "medium_noZveto",
            LeptonSign.AnySign,
            "Charm tagging, MM, no Z-veto",
            ranges=[
                Range(Quantity.NBJets, 2, 2),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.CharmQuantileHj1, 3, 4),
                Range(Quantity.CharmQuantileHj2, 3, 4),
            ],
        ),
        Variation(
            "loose",
            LeptonSign.AnySign,
            "Charm tagging, LL",
            ranges=[
                Range(Quantity.NBJets, 2, 2),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.Mass2l, 70, 110, inversed=True),
                Range(Quantity.CharmQuantileHj1, 2, 4),
                Range(Quantity.CharmQuantileHj2, 2, 4),
            ],
        ),
        Variation(
            "loose_noZveto",
            LeptonSign.AnySign,
            "Charm tagging, LL, no Z-veto",
            ranges=[
                Range(Quantity.NBJets, 2, 2),
                Range(Quantity.Ptl1, 30, "inf"),
                Range(Quantity.Ptl2, 30, "inf"),
                Range(Quantity.CharmQuantileHj1, 2, 4),
                Range(Quantity.CharmQuantileHj2, 2, 4),
            ],
        ),
    ]

    samples = Samples
    signals = Signals
    histograms = generate_histograms()
