from TNAnalysis.enums import Fill, LeptonChannel, LeptonSign, Quantity, Trigger
from TNAnalysis.config import JobConfigBase, Range, Variation

from ExampleAnalysis.common import SamplesZPeak


class JobConfig(JobConfigBase):
    eventsPerJob = 25000000
    disableFakes = True
    disableOverflow = True
    minJets = 2
    fillMode = Fill.DiLeptonPreselectionML
    triggerType = Trigger.SingleLepton
    channels = [
        LeptonChannel.DiLepton,
    ]
    variations = [
        Variation('loose', LeptonSign.AnySign,
                  ranges=[
                      Range(Quantity.NBJets, 1, 'inf'),
                      Range(Quantity.Ptl1, 28, 'inf'),
                      Range(Quantity.Ptl2, 28, 'inf'),
                  ]),
        Variation('tight', LeptonSign.AnySign,
                  ranges=[
                      Range(Quantity.NBJets, 2, 'inf'),
                      Range(Quantity.Ptl1, 28, 'inf'),
                      Range(Quantity.Ptl2, 28, 'inf'),
                  ]),
    ]

    samples = SamplesZPeak
    quantitiesML = [
        Quantity.MCChannelNumber,

        Quantity.Mass2l,

        Quantity.Pt2l,
        Quantity.Ptl1,
        Quantity.Ptl2,
        Quantity.Etal1,
        Quantity.Etal2,
        Quantity.Phil1,
        Quantity.Phil2,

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
        Quantity.NBJets,
    ]
