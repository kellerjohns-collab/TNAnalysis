from TNAnalysis.enums import Fill, LeptonChannel, LeptonSign, Quantity, Trigger
from TNAnalysis.config import Hist, JobConfigBase, Range, Variation, linear_scale

from ttHcc.common import Samples
from ttHcc.common import Signals


class JobConfig(JobConfigBase):
    eventsPerJob = 10000000
    disableFakes = True
    disableOverflow = True
    minJets = 5
    fillMode = Fill.SingleLeptonPreselectionML
    triggerType = Trigger.SingleLepton
    channels = [
        LeptonChannel.SingleLepton,
    ]
    variations = [
        Variation('selected', LeptonSign.AnySign, truth_match=True,
                  ranges=[
                      Range(Quantity.NJets, 5, 'inf'),
                      Range(Quantity.NBJets, 2, 'inf'),
                      Range(Quantity.Ptl1, 28, 'inf'),
                  ]),
    ]

    histograms = [
        Hist(Quantity.NJets, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.NLightJets, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.NBJets, linear_scale(10, -0.5, 9.5, False)),
        Hist(Quantity.Ptl1, linear_scale(150, 0, 150)),
    ]

    samples = Signals #jk
    quantitiesML = [
        Quantity.TruthWeight,
        Quantity.MCChannelNumber,
        Quantity.MCRun,
        Quantity.GenFiltMET,

        Quantity.MET,
        Quantity.METPhi,

        Quantity.Ptl1,
        Quantity.Etal1,
        Quantity.Phil1,

        #Quantity.Ptj1,
        #Quantity.Ptj2,
        #Quantity.Ptj3,
        #Quantity.Ptj4,
        #Quantity.Etaj1,
        #Quantity.Etaj2,
        #Quantity.Etaj3,
        #Quantity.Etaj4,
        #Quantity.Phij1,
        #Quantity.Phij2,
        #Quantity.Phij3,
        #Quantity.Phij4,
        #
        #Quantity.Ptb1,
        #Quantity.Ptb2,
        #Quantity.Etab1,
        #Quantity.Etab2,
        #Quantity.Phib1,
        #Quantity.Phib2,

        #Quantity.NLeptons,

        Quantity.NElectrons,
        #Quantity.NMuons,

        Quantity.NJets,
        Quantity.NLightJets,
        Quantity.NBJets,

        Quantity.Pba1,
        Quantity.Pba2,
        Quantity.Pba3,
        Quantity.Pba4,
        Quantity.Pba5,
        Quantity.Pba6,
        Quantity.Pba7,
        Quantity.Pba8,
        Quantity.Pba9,
        Quantity.Pba10,
        
        Quantity.Pca1,
        Quantity.Pca2,
        Quantity.Pca3,
        Quantity.Pca4,
        Quantity.Pca5,
        Quantity.Pca6,
        Quantity.Pca7,
        Quantity.Pca8,
        Quantity.Pca9,
        Quantity.Pca10,
        
        Quantity.Pua1,
        Quantity.Pua2,
        Quantity.Pua3,
        Quantity.Pua4,
        Quantity.Pua5,
        Quantity.Pua6,
        Quantity.Pua7,
        Quantity.Pua8,
        Quantity.Pua9,
        Quantity.Pua10,
        
        Quantity.Ptaua1,
        Quantity.Ptaua2,
        Quantity.Ptaua3,
        Quantity.Ptaua4,
        Quantity.Ptaua5,
        Quantity.Ptaua6,
        Quantity.Ptaua7,
        Quantity.Ptaua8,
        Quantity.Ptaua9,
        Quantity.Ptaua10,
        
        Quantity.Pta1,
        Quantity.Pta2,
        Quantity.Pta3,
        Quantity.Pta4,
        Quantity.Pta5,
        Quantity.Pta6,
        Quantity.Pta7,
        Quantity.Pta8,
        Quantity.Pta9,
        Quantity.Pta10,
        
        Quantity.Etaa1,
        Quantity.Etaa2,
        Quantity.Etaa3,
        Quantity.Etaa4,
        Quantity.Etaa5,
        Quantity.Etaa6,
        Quantity.Etaa7,
        Quantity.Etaa8,
        Quantity.Etaa9,
        Quantity.Etaa10,
        
        Quantity.Phia1,
        Quantity.Phia2,
        Quantity.Phia3,
        Quantity.Phia4,
        Quantity.Phia5,
        Quantity.Phia6,
        Quantity.Phia7,
        Quantity.Phia8,
        Quantity.Phia9,
        Quantity.Phia10,

        Quantity.Ea1,
        Quantity.Ea2,
        Quantity.Ea3,
        Quantity.Ea4,
        Quantity.Ea5,
        Quantity.Ea6,
        Quantity.Ea7,
        Quantity.Ea8,
        Quantity.Ea9,
        Quantity.Ea10,
        
        Quantity.TruthFlava1,
        Quantity.TruthFlava2,
        Quantity.TruthFlava3,
        Quantity.TruthFlava4,
        Quantity.TruthFlava5,
        Quantity.TruthFlava6,
        Quantity.TruthFlava7,
        Quantity.TruthFlava8,
        Quantity.TruthFlava9,
        Quantity.TruthFlava10,

        Quantity.Pthc1,
        Quantity.Pthc2,
        Quantity.Etahc1,
        Quantity.Etahc2,
        Quantity.Phihc1,
        Quantity.Phihc2,
        Quantity.Ehc1,
        Quantity.Ehc2,

    ]
