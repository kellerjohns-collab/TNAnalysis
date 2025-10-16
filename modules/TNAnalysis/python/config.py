"""Common job configurations (legacy setups)."""

from __future__ import annotations

import copy

from TNAnalysis.enums import (
    ChargeFlip,
    ElectronID,
    ElectronIsolation,
    FakeEstimation,
    Fill,
    FlavourTagging,
    HadronicTopEstimation,
    HadronicWEstimation,
    HiggsEstimation,
    LeptonChannel,
    LeptonSign,
    MuonIsolation,
    MuonReco,
    ORSelection,
    PhotonIsolation,
    Publication,
    Quantity,
    Ratio,
    StatEnhancementTT,
    TauID,
    Trigger,
    TTbarReweighting,
    quantity_name,
)


def generate_n1_variations(variations: list[Variation]) -> list[Variation]:
    """Generate N-1 variations for each variation in the list."""
    out_variations = []

    for variation in variations:
        out_variations.append(variation)
        for r in variation.ranges:
            new_id = f"{variation.id}_minus_{quantity_name(r.quantity)}"
            new_ranges = copy.deepcopy(variation.ranges)
            index = variation.ranges.index(r)
            del new_ranges[index]
            out_variations.append(
                Variation(
                    new_id,
                    variation.sign,
                    variation.label + ", N-1 plot" if variation.label else "N-1 plot",
                    ranges=new_ranges,
                    reco_only=variation.reco_only,
                    mc_only=variation.mc_only,
                    disable_unfolding=variation.disable_unfolding,
                ),
            )

    return out_variations


def add_log_plots(hists: list[Hist]) -> list[Hist]:
    """Add logarithmic plots for each histogram in the list."""
    hists_with_log = []

    for hist in hists:
        if hist.fit:
            hists_with_log.append(hist)
            continue

        h = copy.deepcopy(hist)
        h.plot_only = True
        h.logy = True
        h.logyAuto = True

        if len(h.suffix):
            h.suffix = h.suffix + "_log"
        else:
            h.suffix = "log"

        hists_with_log.append(hist)
        if h.quantity != Quantity.WWClassification:
            hists_with_log.append(h)

    return hists_with_log


def make_large_ratio(hists: list[Hist]) -> list[Hist]:
    """Set all histograms to have a large ratio."""
    for hist in hists:
        if hist.ratio == Ratio.Disabled:
            continue

        hist.ratio = Ratio.Large
    return hists


def make_double_ratio(
    hists: list[Hist],
    ratio_min: float = 0,
    ratio_max: float = 0,
    ratio_divisions: int = 0,
) -> list[Hist]:
    """Set all histograms to have a double ratio with specified limits."""
    for hist in hists:
        if hist.ratio == Ratio.Disabled:
            continue

        hist.ratio = Ratio.Double
        if ratio_min > 0:
            hist.ratioMin = ratio_min
        if ratio_max > 0:
            hist.ratioMax = ratio_max
        if ratio_divisions > 0:
            hist.ratioDivisions = ratio_divisions
    return hists


def unfold_all(hists: list[Hist2D]) -> list[Hist2D]:
    """Set all histograms to be unfolded."""
    for hist in hists:
        hist.unfolded = True
    return hists


def linear_scale(
    n_bins: int,
    start: float,
    end: float,
    rounded: bool = True,
) -> list[int | float]:
    """Generate linear scale edges for a given number of bins."""
    edges: list[int | float] = []
    for i in range(n_bins + 1):
        if rounded:
            edges.append(round(start + i * (end - start) / n_bins))
        else:
            edges.append(start + i * (end - start) / n_bins)

    return edges


def log_scale(
    n_bins: int,
    start: float,
    end: float,
    rounded: bool = True,
) -> list[int | float]:
    """Generate logarithmic scale edges for a given number of bins."""
    f = pow(end / start, 1.0 / n_bins)

    edges: list[int | float] = []
    for i in range(n_bins + 1):
        if rounded:
            edges.append(round(start * pow(f, i)))
        else:
            edges.append(start * pow(f, i))

    return edges


class GlobalConfigBase:
    """Base class for global configuration."""

    # General settings
    sqrtS = 13
    label = ""
    eventsPerJob = 2000000
    truthMCTC = False

    isLegacy = True

    eventWeightThreshold = 0
    sherpaWeightThreshold = 0

    enableFJVT = False
    enableBJets = True
    enableCJets = False
    enablePhotons = False
    enableLightLeptons = True
    enableTaus = False
    enableTruth = False
    enableTruthOverlapRemoval = False
    usePDF4LHC = True
    disableTriggerMatching = False
    ORSelection = ORSelection.NoTaus

    # Jobs list
    allJobs: list[str] = []
    wildcardJobs: list[str] = []

    # Metadata and plotting
    publication = Publication.Internal
    fittedBackgrounds: list[str] = []
    signalMassRange: list[float] = []
    signals: list[str] = []
    plots: dict[str, list[str]] = {}

    # Object definitions
    jetPtMin = 20
    jetEtaMax = "inf"
    electronPtMin = 30
    muonPtMin = 30
    muonHighPtThreshold = -1
    tauPtMin = 30
    photonPtMin = 30
    leadingLeptonPairPtMin = -1
    WCandidateMassMin = 60
    WCandidateMassMax = 100
    ZCandidateMassMin = 71
    ZCandidateMassMax = 111
    ZCandidateIncludeSS = True
    HCandidateMassMin = 100
    HCandidateMassMax = 150

    electronIdTight = ElectronID.LHMedium
    electronIdEqual = False
    electronIsolation = ElectronIsolation.FCLoose
    alternativeElectronSelection = False
    muonRecoTight = MuonReco.Medium
    muonRecoEqual = False
    muonIsolation = MuonIsolation.FCTightTrackOnly
    tauIdLoose = TauID.Loose
    tauIdTight = TauID.Medium
    photonIsolation = PhotonIsolation.FixedCutTight
    flavourTagging = FlavourTagging.DL1r
    flavourTaggingEff = 77

    vetoSameFlavourLeptons = False
    statEnhancementTT = StatEnhancementTT.Disabled

    fakeError = -1


class JobConfigBase:
    """Base class for job configuration."""

    id = "Default"
    exportId = ""
    exportGroup = ""
    eventsPerJob = 0
    fillMode = Fill.Unknown
    chargeFlipMode = ChargeFlip.Egamma
    fakeEstimationMode = FakeEstimation.Hybrid
    hadronicWEstimationMode = HadronicWEstimation.Disabled
    hadronicTopEstimationMode = HadronicTopEstimation.Disabled
    higgsEstimationMode = HiggsEstimation.Disabled
    ttbarReweightingMode = TTbarReweighting.Disabled
    triggerType = Trigger.Unknown

    eventWeightThreshold = 0
    sherpaWeightThreshold = 0

    signalMC = False
    blinded = False
    normalized = False
    divideByBinWidth = False
    minJets = 0
    maxJets = -1
    electronPtMin = -1
    muonPtMin = -1
    muonHighPtThreshold = -1
    tagLeptonPtMin = -1
    leadingLeptonPairPtMin = -1
    photonPtMin = -1
    jetPtMin = -1
    WCandidateMassMin = -1
    WCandidateMassMax = -1
    ZCandidateMassMin = -1
    ZCandidateMassMax = -1
    ZCandidateIncludeSS = True
    HCandidateMassMin = -1
    HCandidateMassMax = -1
    flavourTagging = -1
    flavourTaggingEff = -1

    fakesMaxError = 0.00075
    fakesMaxErrorHighPt = 0.0005

    disableFakes = False

    ratioMin = 0.501
    ratioMax = 1.499
    ratioDivisions = 0
    ratioLabel = ""
    sysMax = 0.2
    disableOverflow = False

    label = ""
    fit = ""

    channels: list[LeptonChannel] = []
    fittedChannels: list[LeptonChannel] = []
    variations: list[Variation] = []
    histograms: list[Hist] = []
    histograms2D: list[Hist2D] = []
    histograms3D: list[Hist3D] = []
    samples: list[Sample] = []
    signals: list[Sample] = []
    unfoldingSamples: list[Sample] = []
    samplesWithoutTheorySys: list[Sample] = []
    samplesWithNormalizedSys: list[Sample] = []
    samplesCrossSectionSys: dict[str, dict[str, float | bool]] = {}
    quantitiesML: list[Quantity] = []
    finalSignals: list[str] = []

    samplesRename: dict[str, str] = {}
    samplesScale: dict[str, float] = {}
    samplesChannelSplit: list[str] = []

    systematicsFlavourSplit: list[str] = []

    def __str__(self) -> str:
        """Return a string representation of the job configuration."""
        return f"{self.id} {self.exportId}"


class Variation:
    """Variation class to define variations for the analysis selection."""

    def __init__(
        self,
        variation_id: str,
        sign: LeptonSign = LeptonSign.AnySign,
        label: str = "",
        ranges: list[Range] | None = None,
        cutout: list[Range] | None = None,
        truth_match: bool = False,
        excluded: bool = False,
        reco_only: bool = False,
        mc_only: bool = False,
        disable_unfolding: bool = False,
    ) -> None:
        """Initialize a variation."""
        if ranges is None:
            ranges = []

        if cutout is None:
            cutout = []

        self.id = variation_id
        self.sign = sign
        self.label = label
        self.ranges = copy.deepcopy(ranges)
        self.cutout = copy.deepcopy(cutout)
        self.truth_match = truth_match
        self.excluded = excluded
        self.reco_only = reco_only
        self.mc_only = mc_only
        self.disable_unfolding = disable_unfolding

    def __repr__(self) -> str:
        """Return a string representation of the variation."""
        basename = self.id + "_" + str(self.sign)
        for r in self.ranges:
            basename += "_" + r.__repr__()
        if self.cutout:
            basename += "_cutout"
            for r in self.cutout:
                basename += "_" + r.__repr__()
        return basename


class Range:
    """Selection range for a specific quantity."""

    def __init__(
        self,
        quantity: Quantity,
        min: float,  # noqa: A002
        max: float | str = "inf",  # noqa: A002
        inversed: bool = False,
        optional: bool = False,
        scale: Quantity = Quantity.Unknown,
        constant: float = 0,
        channels: list[str] | None = None,
    ) -> None:
        """Initialize a range for a specific quantity."""
        if channels is None:
            channels = []

        self.quantity = quantity
        self.min = min
        self.max = max
        self.inversed = inversed
        self.optional = optional
        self.scale = scale
        self.constant = constant
        self.channels = channels

    def __repr__(self) -> str:
        """Return a string representation of the range."""
        return str(self.quantity) + "_" + str(self.min) + "_" + str(self.max)


class Sample:
    """Sample definition class."""

    def __init__(
        self,
        sample_id: str,
        label: str,
        fill: int = 920,
        line: int = 1,
        line_width: int = 2,
        scale: float = 1.0,
        line_style: int = 1,
        long_label: str = "",
        in_public_results: bool = True,
        nominal_composition_only: bool = False,
        fake_composition_only: bool = False,
        theory_only: bool = False,
        is_alternative_to: str = "",
        alternative_suffix: str = "",
        id_override: bool = False,
    ) -> None:
        """Initialize a sample with its properties."""
        self.id = sample_id
        self.label = label
        self.long_label = long_label
        self.fill = fill
        self.line = line
        self.line_width = line_width
        self.line_style = line_style
        self.scale = scale
        self.in_public_results = in_public_results
        self.nominal_composition_only = nominal_composition_only
        self.fake_composition_only = fake_composition_only
        self.theory_only = theory_only
        self.is_alternative_to = is_alternative_to
        self.alternative_suffix = alternative_suffix
        self.id_override = id_override

    def __repr__(self) -> str:
        """Return a string representation of the sample."""
        return self.id


class Hist:
    """Histogram definition class."""

    def __init__(
        self,
        quantity: Quantity,
        binEdges: list[float],
        logx: bool = False,
        logy: bool = False,
        suffix: str = "",
        ymin: float = 0,
        ymax: float = 0,
        ratioMin: float = 0,
        ratioMax: float = 0,
        ratioDivisions: int = 0,
        yminUnfolded: float = 0,
        ymaxUnfolded: float = 0,
        sysMax: float = 0,
        sysMaxTheory: float = 0,
        plot_only: bool = False,
        binEdgesPlot: list[float] | None = None,
        binEdgesExport: list[float] | None = None,
        keepOverflowBin: bool = False,
        ratio: Ratio = Ratio.Normal,
        fit: bool = False,
        systematics: bool = False,
        exported: bool = False,
        reverseSignificance: bool = False,
        legendColumns: int = 2,
        legendSignalLeft: bool = False,
        labelsBottom: bool = False,
        variations: list[str] | None = None,
    ) -> None:
        """Initialize a histogram with its properties."""
        if binEdgesPlot is None:
            binEdgesPlot = []

        if binEdgesExport is None:
            binEdgesExport = []

        if variations is None:
            variations = []

        self.quantity = quantity
        self.binEdges = copy.deepcopy(binEdges)
        self.binEdgesPlot = copy.deepcopy(binEdgesPlot)
        self.binEdgesExport = copy.deepcopy(binEdgesExport)
        self.logx = logx
        self.logy = logy
        self.logyAuto = False
        self.ymin = ymin
        self.ymax = ymax
        self.yminUnfolded = yminUnfolded
        self.ymaxUnfolded = ymaxUnfolded
        self.ratioMin = ratioMin
        self.ratioMax = ratioMax
        self.ratioDivisions = ratioDivisions
        self.sysMax = sysMax
        self.sysMaxTheory = sysMaxTheory
        self.suffix = suffix
        self.ratio = ratio
        self.plot_only = plot_only
        self.fit = fit
        self.systematics = systematics
        self.exported = exported
        self.keepOverflowBin = keepOverflowBin
        self.reverseSignificance = reverseSignificance
        self.legendColumns = legendColumns
        self.legendSignalLeft = legendSignalLeft
        self.labelsBottom = labelsBottom
        self.variations = variations

    def __repr__(self) -> str:
        """Return a string representation of the histogram."""
        return str(self.quantity)


class Hist2D:
    """2D Histogram definition class."""

    def __init__(
        self,
        quantityX: Quantity,
        quantityY: Quantity,
        binEdgesX: list[float],
        binEdgesY: list[float],
        logx: bool = False,
        logy: bool = False,
        binEdgesXPlot: list[float] | None = None,
        binEdgesYPlot: list[float] | None = None,
        binEdgesXExport: list[float] | None = None,
        binEdgesYExport: list[float] | None = None,
        suffix: str = "",
        systematics: bool = False,
        unfolded: bool = False,
        sysMax: float = 0,
        sysMaxTheory: float = 0,
        keepOverflowBin: bool = False,
        variations: list[str] | None = None,
    ) -> None:
        """Initialize a 2D histogram with its properties."""
        if binEdgesXPlot is None:
            binEdgesXPlot = []

        if binEdgesYPlot is None:
            binEdgesYPlot = []

        if binEdgesXExport is None:
            binEdgesXExport = []

        if binEdgesYExport is None:
            binEdgesYExport = []

        if variations is None:
            variations = []

        self.quantityX = quantityX
        self.quantityY = quantityY
        self.binEdgesX = copy.deepcopy(binEdgesX)
        self.binEdgesY = copy.deepcopy(binEdgesY)
        self.binEdgesXPlot = copy.deepcopy(binEdgesXPlot)
        self.binEdgesYPlot = copy.deepcopy(binEdgesYPlot)
        self.binEdgesXExport = copy.deepcopy(binEdgesXExport)
        self.binEdgesYExport = copy.deepcopy(binEdgesYExport)
        self.logx = logx
        self.logy = logy
        self.suffix = suffix
        self.systematics = systematics
        self.unfolded = unfolded
        self.sysMax = sysMax
        self.sysMaxTheory = sysMaxTheory
        self.keepOverflowBin = keepOverflowBin
        self.variations = variations


class Hist3D:
    """3D Histogram definition class."""

    def __init__(
        self,
        quantityX: Quantity,
        binEdgesX: list[float],
        quantityY: Quantity,
        binEdgesY: list[float],
        quantityZ: Quantity,
        binEdgesZ: list[float],
        suffix: str = "",
        binEdgesXPlot: list[float] | None = None,
    ) -> None:
        """Initialize a 3D histogram with its properties."""
        if binEdgesXPlot is None:
            binEdgesXPlot = []

        self.quantityX = quantityX
        self.quantityY = quantityY
        self.quantityZ = quantityZ
        self.binEdgesX = copy.deepcopy(binEdgesX)
        self.binEdgesXPlot = copy.deepcopy(binEdgesXPlot)
        self.binEdgesY = copy.deepcopy(binEdgesY)
        self.binEdgesZ = copy.deepcopy(binEdgesZ)
        self.suffix = suffix


class TriggerRunInfo:
    """Trigger run information class."""

    def __init__(
        self,
        triggers: list[str],
        min_run: int = 0,
        max_run: int | str = "inf",
        min_pt: float = 0,
        max_pt: float | str = "inf",
    ) -> None:
        """Initialize trigger run information with its properties."""
        self.triggers = triggers
        self.min_run = min_run
        self.max_run = max_run
        self.min_pt = min_pt
        self.max_pt = max_pt
