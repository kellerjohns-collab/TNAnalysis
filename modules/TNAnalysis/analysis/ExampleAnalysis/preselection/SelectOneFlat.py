from TNAnalysis.enums import Fill, LeptonChannel, LeptonSign, Quantity, Trigger
from TNAnalysis.config import Hist, JobConfigBase, Range, Variation, linear_scale

from ExampleAnalysis.common import SamplesZPeak


class JobConfig(JobConfigBase):
    eventsPerJob = 10000000
    disableFakes = True
    disableOverflow = True
    minJets = 3
    fillMode = Fill.SingleLeptonPreselectionML
    triggerType = Trigger.SingleLepton
    channels = [
        LeptonChannel.SingleLepton,
    ]
    variations = [
        Variation('selected', LeptonSign.AnySign, truth_match=True,
                  ranges=[
                      Range(Quantity.NJets, 4, 'inf'),
                      Range(Quantity.NBJets, 2, 'inf'),
                      Range(Quantity.Ptl1, 28, 'inf'),
                  ]),
    ]

    histograms = [
        Hist(Quantity.NJets, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.NLightJets, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.NBJets, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.Ptl1, linear_scale(150, 0, 150)),
        Hist(Quantity.NTruthLeptons, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.NTruthJets, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.NTruthLightJets, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.NTruthBJets, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.TruthPtl1, linear_scale(150, 0, 150)),
    ]

    samples = SamplesZPeak
    quantitiesML = [
        Quantity.TruthWeight,
        Quantity.MCChannelNumber,
        Quantity.MCRun,
        Quantity.GenFiltMET,

        Quantity.MET,

        Quantity.Ptl1,
        Quantity.Etal1,
        Quantity.Phil1,

        Quantity.Ptj1,
        Quantity.Ptj2,
        Quantity.Ptj3,
        Quantity.Ptj4,
        Quantity.Etaj1,
        Quantity.Etaj2,
        Quantity.Etaj3,
        Quantity.Etaj4,
        Quantity.Phij1,
        Quantity.Phij2,
        Quantity.Phij3,
        Quantity.Phij4,

        Quantity.Ptb1,
        Quantity.Ptb2,
        Quantity.Etab1,
        Quantity.Etab2,
        Quantity.Phib1,
        Quantity.Phib2,

        Quantity.NLeptons,
        Quantity.NElectrons,
        Quantity.NMuons,
        Quantity.NJets,
        Quantity.NLightJets,
        Quantity.NBJets,

        Quantity.TruthMET,

        Quantity.TruthPtl1,
        Quantity.TruthEtal1,
        Quantity.TruthPhil1,

        Quantity.TruthPtj1,
        Quantity.TruthPtj2,
        Quantity.TruthPtj3,
        Quantity.TruthPtj4,
        Quantity.TruthEtaj1,
        Quantity.TruthEtaj2,
        Quantity.TruthEtaj3,
        Quantity.TruthEtaj4,
        Quantity.TruthPhij1,
        Quantity.TruthPhij2,
        Quantity.TruthPhij3,
        Quantity.TruthPhij4,

        Quantity.TruthPtb1,
        Quantity.TruthPtb2,
        Quantity.TruthEtab1,
        Quantity.TruthEtab2,
        Quantity.TruthPhib1,
        Quantity.TruthPhib2,

        Quantity.NTruthLeptons,
        Quantity.NTruthElectrons,
        Quantity.NTruthMuons,
        Quantity.NTruthJets,
        Quantity.NTruthLightJets,
        Quantity.NTruthBJets,
    ]
