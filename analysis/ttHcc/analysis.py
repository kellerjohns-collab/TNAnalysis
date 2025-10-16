from TNAnalysis.config import GlobalConfigBase
from TNAnalysis.enums import (
    ElectronID,
    ElectronIsolation,
    FlavourTagging,
    MuonIsolation,
    MuonReco,
    Publication,
    StatEnhancementTT,
)


class GlobalConfig(GlobalConfigBase):
    allJobs = []
    wildcardJobs = ["SensitivityStudy", "SensitivityStudy_0L"]

    isLegacy = False
    publication = Publication.Internal

    enableCJets = True
    enableFJVT = False
    enableTruth = False
    truthMCTC = True
    truthMCTCChargeFlipFallback = True

    eventWeightThreshold = 0

    eventsPerJob = 10000000

    jetPtMin = 20
    jetEtaMax = 2.5
    electronPtMin = 10
    muonPtMin = 10

    electronIdTight = ElectronID.LHTight
    electronIsolation = ElectronIsolation.Tight_VarRad
    muonRecoTight = MuonReco.Medium
    muonRecoEqual = True
    muonIsolation = MuonIsolation.Tight_VarRad
    flavourTagging = FlavourTagging.GN2v01
    flavourTaggingEff = 77

    statEnhancementTT = StatEnhancementTT.HTMET
