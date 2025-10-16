from TNAnalysis.enums import FakeEstimation, Fill, LeptonChannel, LeptonSign, Quantity, Trigger
from TNAnalysis.config import JobConfigBase, Hist, Range, Variation, add_log_plots, linear_scale, log_scale

from ExampleAnalysis.common import SamplesZPeak


def generate_histograms():
    massEdges = log_scale(3000, 30, 3000)
    massEdgesPlot = log_scale(50, 30, 3000)
    massEdgesLin = linear_scale(180, 50, 230)
    minimaxEdgesLin = linear_scale(100, 0, 300)
    metEdges = log_scale(30, 30, 2000)
    metSigEdges = linear_scale(200, 0, 50, False)
    metSigEdgesPlot = linear_scale(20, 0, 50, False)
    pEdges = log_scale(50, 24, 2000)
    pEdgesLin = linear_scale(150, 0, 150)
    etaEdges = linear_scale(60, -3, 3, False)
    etaEdgesPlot = linear_scale(30, -3, 3, False)
    phiEdges = linear_scale(650, -3.25, 3.25, False)
    phiEdgesPlot = linear_scale(26, -3.25, 3.25, False)

    h = [
        Hist(Quantity.Mass2l, massEdges, True, binEdgesPlot=massEdgesPlot),
        Hist(Quantity.Mass2l, massEdgesLin, suffix='xlin', plot_only=True),
        Hist(Quantity.MassMinimax, massEdges,
             True, binEdgesPlot=massEdgesPlot),
        Hist(Quantity.MassMinimax, minimaxEdgesLin,
             suffix='xlin', plot_only=True),

        Hist(Quantity.MET, metEdges, True),
        Hist(Quantity.METSig, metSigEdges, binEdgesPlot=metSigEdgesPlot),

        Hist(Quantity.Ptl1, pEdges, True),
        Hist(Quantity.Ptl1, pEdgesLin, suffix='xlin', plot_only=True),
        Hist(Quantity.Ptl2, pEdges, True),
        Hist(Quantity.Ptl2, pEdgesLin, suffix='xlin', plot_only=True),
        Hist(Quantity.Etal1, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Etal2, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Phil1, phiEdges, binEdgesPlot=phiEdgesPlot),
        Hist(Quantity.Phil2, phiEdges, binEdgesPlot=phiEdgesPlot),

        Hist(Quantity.Ptj1, pEdges, True),
        Hist(Quantity.Ptj1, pEdgesLin, suffix='xlin', plot_only=True),
        Hist(Quantity.Ptj2, pEdges, True),
        Hist(Quantity.Ptj2, pEdgesLin, suffix='xlin', plot_only=True),
        Hist(Quantity.Ptj3, pEdges, True),
        Hist(Quantity.Ptj3, pEdgesLin, suffix='xlin', plot_only=True),
        Hist(Quantity.Ptj4, pEdges, True),
        Hist(Quantity.Ptj4, pEdgesLin, suffix='xlin', plot_only=True),
        Hist(Quantity.Etaj1, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Etaj2, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Etaj3, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Etaj4, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Phij1, phiEdges, binEdgesPlot=phiEdgesPlot),
        Hist(Quantity.Phij2, phiEdges, binEdgesPlot=phiEdgesPlot),
        Hist(Quantity.Phij3, phiEdges, binEdgesPlot=phiEdgesPlot),
        Hist(Quantity.Phij4, phiEdges, binEdgesPlot=phiEdgesPlot),

        Hist(Quantity.Ptb1, pEdges, True),
        Hist(Quantity.Ptb1, pEdgesLin, suffix='xlin', plot_only=True),
        Hist(Quantity.Ptb2, pEdges, True),
        Hist(Quantity.Ptb2, pEdgesLin, suffix='xlin', plot_only=True),
        Hist(Quantity.Etab1, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Etab2, etaEdges, binEdgesPlot=etaEdgesPlot),
        Hist(Quantity.Phib1, phiEdges, binEdgesPlot=phiEdgesPlot),
        Hist(Quantity.Phib2, phiEdges, binEdgesPlot=phiEdgesPlot),

        Hist(Quantity.NLeptons, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.NElectrons, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.NMuons, linear_scale(10, -0.5, 9.5, False)),

        Hist(Quantity.NJets, linear_scale(20, -0.5, 19.5, False)),
        Hist(Quantity.NBJets, linear_scale(15, -0.5, 14.5, False)),

        Hist(Quantity.Mu, linear_scale(70, 0, 70)),
    ]

    return add_log_plots(h)


class JobConfig(JobConfigBase):
    blinded = False
    disableOverflow = True
    # disableFakes = True
    minJets = 3
    fillMode = Fill.DiLepton
    fakeEstimationMode = FakeEstimation.HighPt
    triggerType = Trigger.SingleLepton
    channels = [
        LeptonChannel.DiLepton,
        LeptonChannel.DiElectron,
        LeptonChannel.DiMuon,
        LeptonChannel.ElectronMuon
    ]
    variations = [
        Variation('scan', LeptonSign.AnySign,
                  ranges=[
                      Range(Quantity.NBJets, 1, 'inf'),
                      Range(Quantity.Ptl1, 28, 'inf'),
                      Range(Quantity.Ptl2, 28, 'inf'),
                  ]),
        Variation('Z', LeptonSign.AnySign, label='Z',
                  ranges=[
                      Range(Quantity.NBJets, 1, 'inf'),
                      Range(Quantity.Ptl1, 40, 'inf'),
                      Range(Quantity.Ptl2, 40, 'inf'),
                      Range(Quantity.Mass2l, 60, 120),
                  ]),
        Variation('offZ_2b', LeptonSign.AnySign, label='off-Z',
                  ranges=[
                      Range(Quantity.NBJets, 2, 2),
                      Range(Quantity.Ptl1, 40, 'inf'),
                      Range(Quantity.Ptl2, 40, 'inf'),
                      Range(Quantity.Mass2l, 105, 'inf'),
                  ]),
    ]

    samples = SamplesZPeak
    histograms = generate_histograms()
