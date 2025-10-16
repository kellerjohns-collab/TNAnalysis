from TNAnalysis.enums import FakeEstimation, Fill, LeptonChannel, LeptonSign, Quantity
from TNAnalysis.config import JobConfigBase, Hist, Range, Variation, add_log_plots, generate_n1_variations, linear_scale, log_scale, make_double_ratio

from ExampleAnalysis.common import SamplesZPeak


def generate_histograms():
    pEdges = log_scale(30, 24, 2000)
    pEdgesLin = linear_scale(150, 0, 150)
    etaEdges = linear_scale(60, -3, 3, False)
    etaEdgesPlot = linear_scale(30, -3, 3, False)
    phiEdges = linear_scale(650, -3.25, 3.25, False)
    phiEdgesPlot = linear_scale(26, -3.25, 3.25, False)

    h = [
        Hist(Quantity.Ptl1, pEdges, True),
        Hist(Quantity.Ptl1, pEdgesLin, suffix='xlin', plot_only=True),
        Hist(Quantity.Etal1, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Phil1, phiEdges, binEdgesPlot=phiEdgesPlot),

        Hist(Quantity.TruthPtl1, pEdges, True),
        Hist(Quantity.TruthEtal1, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.TruthPhil1, phiEdges, binEdgesPlot=phiEdgesPlot),

        Hist(Quantity.NLeptons, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.NElectrons, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.NMuons, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.NJets, linear_scale(20, -0.5, 19.5, False)),
        Hist(Quantity.NBJets, linear_scale(15, -0.5, 14.5, False)),

        Hist(Quantity.Mu, linear_scale(70, 0, 70)),
    ]

    return make_double_ratio(add_log_plots(h))


class JobConfig(JobConfigBase):
    eventsPerJob = 5000000
    disableOverflow = True
    minJets = 3
    fakeEstimationMode = FakeEstimation.HighPt
    fillMode = Fill.SingleLepton
    channels = [
        LeptonChannel.SingleLepton,
        LeptonChannel.SingleElectron,
        LeptonChannel.SingleMuon
    ]
    variations = generate_n1_variations([
        Variation('scan', LeptonSign.AnySign,
                  ranges=[
                      Range(Quantity.NJets, '-inf', 5),
                      Range(Quantity.NBJets, 1, 'inf'),
                      Range(Quantity.Ptl1, 40, 'inf'),
                      Range(Quantity.MET, 30, 'inf'),
                      Range(Quantity.TransverseMassLepMET, 60, 'inf'),
                      Range(Quantity.Ptj4, 40, 'inf', optional=True),
                  ]),
    ])

    samples = SamplesZPeak
    histograms = generate_histograms()
