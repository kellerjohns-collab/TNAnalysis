from ExampleAnalysis.common import SamplesFakes
from TNAnalysis.config import (Hist, JobConfigBase, Range, Variation,
                               add_log_plots, linear_scale, log_scale)
from TNAnalysis.enums import (ChargeFlip, FakeEstimation, Fill, LeptonChannel,
                              LeptonSign, Quantity, Trigger)

pEdges = log_scale(50, 10, 1000)
pEdgesLinear = linear_scale(50, 10, 260)
etaEdges = linear_scale(50, -2.5, 2.5, False)

metEdges = log_scale(50, 20, 1000)
metEdgesPlot = linear_scale(25, 0, 100)
metSigEdges = linear_scale(100, 0, 25, False)
metSigEdgesPlot = linear_scale(25, 0, 25, False)


def generate_histograms():
    h = [
        Hist(Quantity.Ptl1, pEdges, True, systematics=True),
        Hist(Quantity.Ptl1, pEdgesLinear, suffix="xlin",
             plot_only=True, systematics=True),
        Hist(Quantity.Etal1, etaEdges, systematics=True),
        Hist(Quantity.MET, metEdges, binEdgesPlot=metEdgesPlot, systematics=True),
        Hist(Quantity.MET, metEdges, True, suffix="full",
             plot_only=True, systematics=True),
        Hist(Quantity.METSig, metSigEdges,
             binEdgesPlot=metSigEdgesPlot, systematics=True),
        Hist(Quantity.TransverseMass, metEdges,
             binEdgesPlot=metEdgesPlot, systematics=True),
        Hist(Quantity.TransverseMass, metEdges, True,
             suffix="full", plot_only=True, systematics=True),
        Hist(Quantity.NJets, linear_scale(
            10, -0.5, 9.5, False), systematics=True),
        Hist(Quantity.NLightJets, linear_scale(
            10, -0.5, 9.5, False), systematics=True),
        Hist(Quantity.NBJets, linear_scale(
            10, -0.5, 9.5, False), systematics=True),
        Hist(Quantity.Mu, linear_scale(70, 0, 70), systematics=True),
    ]

    h = add_log_plots(h)

    return h


class JobConfig(JobConfigBase):
    disableFakes = True
    minJets = 2
    fillMode = Fill.FakeElectronClosure
    chargeFlipMode = ChargeFlip.Disabled
    fakeEstimationMode = FakeEstimation.HighPtElectrons

    triggerType = Trigger.SingleElectronFakes
    channels = [LeptonChannel.SingleElectron]
    variations = [
        Variation(
            "validation",
            LeptonSign.AnySign,
            "closure",
            ranges=[Range(Quantity.Ptl1, 30, "inf"),
                    Range(Quantity.NBJets, 0, 0)],
        ),
    ]

    samples = SamplesFakes

    # download from https://cernbox.cern.ch/s/1YMHWCcRmlnA9Qq
    electronFakesModel = [
        "ratioModel_FTTransformer_Sun_Mar_30_13_14_23_2025_pt_ptBaselineLow_pt28",
        "ratioModel_FTTransformer_Sun_Mar_30_13_14_23_2025_pt_pt28_pt120",
        "ratioModel_FTTransformer_Sun_Mar_30_13_14_23_2025_pt_pt120_ptUnprescaledEl",
        "ratioModel_FTTransformer_Sun_Mar_30_13_14_23_2025_pt_ptUnprescaledEl_ptMax",
    ]

    histograms = generate_histograms()
