from TNAnalysis.enums import ElectronID, ElectronIsolation, MuonReco, MuonIsolation, FlavourTagging, Publication, StatEnhancementTT
from TNAnalysis.config import GlobalConfigBase


class GlobalConfig(GlobalConfigBase):
    allJobs = []
    wildcardJobs = []

    publication = Publication.Internal

    enableFJVT = False
    enablePhotons = False
    enableTruth = False  # needs to be set to True for unfolding and/or truth branches
    truthMCTC = True

    eventWeightThreshold = 0

    eventsPerJob = 1000000

    jetPtMin = 25
    jetEtaMax = 2.5
    electronPtMin = 10
    muonPtMin = 10
    photonPtMin = 20

    electronIdTight = ElectronID.LHTight
    electronIsolation = ElectronIsolation.PLImprovedTight
    muonRecoTight = MuonReco.Medium
    muonRecoEqual = True
    muonIsolation = MuonIsolation.PLImprovedTight
    flavourTagging = FlavourTagging.DL1r
    flavourTaggingEff = 77

    statEnhancementTT = StatEnhancementTT.HTMET
