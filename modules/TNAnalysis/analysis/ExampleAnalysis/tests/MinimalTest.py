from TNAnalysis.enums import FakeEstimation, Fill, LeptonChannel, LeptonSign, Quantity
from TNAnalysis.config import JobConfigBase, Hist, Hist2D, Range, Variation, add_log_plots, linear_scale, log_scale, make_double_ratio

from ExampleAnalysis.common import SamplesZPeak, SamplesUnfolding

unfoldingBase = linear_scale(100, 0, 1000)
unfoldingBaseReco = linear_scale(200, 0, 1000)
pEdges = log_scale(20, 30, 300)
pEdgesReco = log_scale(40, 30, 300)
pEdgesLin = linear_scale(150, 0, 150)
etaEdges = linear_scale(60, -3, 3, False)
etaEdgesPlot = linear_scale(30, -3, 3, False)
phiEdges = linear_scale(650, -3.25, 3.25, False)
phiEdgesPlot = linear_scale(26, -3.25, 3.25, False)


def generate_histograms():
    h = [
        Hist(Quantity.Ptl1, pEdges, True),
        Hist(Quantity.Ptl1, pEdgesLin, suffix='xlin', plot_only=True),
        Hist(Quantity.Etal1, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Phil1, phiEdges, binEdgesPlot=phiEdgesPlot),

        Hist(Quantity.MET, pEdges, True),
        Hist(Quantity.MET, pEdgesLin, suffix='xlin', plot_only=True),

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


def generate_histograms_2d():
    h = [
        Hist2D(Quantity.Ptl1, Quantity.TruthPtl1,
               binEdgesX=unfoldingBaseReco, binEdgesY=unfoldingBase,
               binEdgesXExport=pEdgesReco, binEdgesYExport=pEdges,
               systematics=True),
    ]

    return h


class JobConfig(JobConfigBase):
    eventsPerJob = 1000000
    minJets = 4
    fakeEstimationMode = FakeEstimation.HighPt
    fillMode = Fill.SingleLepton
    channels = [
        LeptonChannel.SingleLepton,
        LeptonChannel.SingleElectron,
        LeptonChannel.SingleMuon
    ]
    variations = [
        Variation('scan', LeptonSign.AnySign, label='1 lep., 4+ jets, 2+ bjet', truth_match=True,
                  ranges=[
                      Range(Quantity.NBJets, 2, 'inf'),
                      Range(Quantity.Ptl1, 30, 'inf'),
                      Range(Quantity.MET, 250, 'inf',
                            channels=[LeptonChannel.SingleElectron]),
                      Range(Quantity.TransverseMassLepMET, 60, 'inf'),
                      Range(Quantity.Ptj4, 40, 'inf', optional=True),
                  ]),
    ]

    samples = SamplesZPeak
    unfoldingSamples = SamplesUnfolding
    histograms = generate_histograms()
    histograms2D = generate_histograms_2d()
