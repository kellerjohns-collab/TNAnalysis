from enum import Enum

from TNAnalysis.config import (
    Hist,
    JobConfigBase,
    Range,
    Variation,
    add_log_plots,
    linear_scale,
)
from TNAnalysis.enums import Fill, HiggsEstimation, LeptonChannel, LeptonSign, Quantity
from ttHcc.common import Samples, SamplesMultijet, Signals

massHEdges = linear_scale(50, 0, 500)
mass2lEdges = linear_scale(50, 0, 500)
mass2bEdges = linear_scale(40, 0, 1000)
nJetsEdges = linear_scale(10, -0.5, 9.5, False)
pEdges = linear_scale(25, 0, 500)
pBJetEdges = linear_scale(25, 0, 500)
etaEdges = linear_scale(30, -3, 3, False)
phiEdges = linear_scale(26, -3.25, 3.25, False)
metEdges = linear_scale(40, 0, 1000)
runNumbers = linear_scale(88900, 276000, 365000)
runNumbersPlot = linear_scale(89, 276000, 365000)


def generate_histograms(id: str) -> list[Hist]:
    h = [
        Hist(Quantity.MassH, massHEdges),
        Hist(Quantity.Run, runNumbers, binEdgesPlot=runNumbersPlot),
        Hist(Quantity.NJets, nJetsEdges),
        Hist(Quantity.NLightJets, nJetsEdges),
        Hist(Quantity.NBJets, nJetsEdges),
        Hist(Quantity.NCJets, nJetsEdges),
        Hist(Quantity.Ptb1, pBJetEdges),
        Hist(Quantity.Ptb2, pBJetEdges),
        Hist(Quantity.Mass2b, mass2bEdges),
        Hist(Quantity.MET, metEdges),
    ]

    if id == "1L" or id == "2L":
        h.append(Hist(Quantity.Ptl1, pEdges))
        h.append(Hist(Quantity.Etal1, etaEdges))
        h.append(Hist(Quantity.Phil1, phiEdges))
    if id == "2L":
        h.append(Hist(Quantity.Ptl2, pEdges))
        h.append(Hist(Quantity.Etal2, etaEdges))
        h.append(Hist(Quantity.Phil2, phiEdges))
        h.append(Hist(Quantity.Mass2l, mass2lEdges))

    return add_log_plots(h)


class WP(Enum):
    Tight = 5
    Medium = 4
    Loose = 3
    Charm = 2
    NoTag = 1


selection: dict[WP, tuple[str, list[int]]] = {}
selection[WP.Tight] = ("T", [4, 4])
selection[WP.Medium] = ("M", [3, 3])
selection[WP.Loose] = ("L", [2, 2])
selection[WP.Charm] = ("C", [2, 5])
selection[WP.NoTag] = ("N", [1, 1])


def generate_regions(id: str, wps: list[WP]) -> list[Variation]:
    variations = []

    variations.append(
        Variation(
            "preselection",
            LeptonSign.AnySign,
            label="preselection",
            ranges=[
                Range(Quantity.NBJets, 2, 2),
            ],
        )
    )

    for hj1 in wps:
        for hj2 in wps:
            if hj1.value < hj2.value:
                continue
            reg = selection[hj1][0] + selection[hj2][0]

            variations.append(
                Variation(
                    f"{reg}any",
                    LeptonSign.AnySign,
                    label=f"{reg}, any jets",
                    ranges=[
                        Range(Quantity.NBJets, 2, 2),
                        Range(
                            Quantity.CharmQuantileHj1,
                            selection[hj1][1][0],
                            selection[hj1][1][1],
                        ),
                        Range(
                            Quantity.CharmQuantileHj2,
                            selection[hj2][1][0],
                            selection[hj2][1][1],
                        ),
                    ],
                )
            )
            variations.append(
                Variation(
                    f"{reg}4j",
                    LeptonSign.AnySign,
                    label=f"{reg}, 4 jets",
                    ranges=[
                        Range(Quantity.NBJets, 2, 2),
                        Range(Quantity.NJets, 4, 4),
                        Range(
                            Quantity.CharmQuantileHj1,
                            selection[hj1][1][0],
                            selection[hj1][1][1],
                        ),
                        Range(
                            Quantity.CharmQuantileHj2,
                            selection[hj2][1][0],
                            selection[hj2][1][1],
                        ),
                    ],
                )
            )
            variations.append(
                Variation(
                    f"{reg}5j",
                    LeptonSign.AnySign,
                    label=f"{reg}, 5 jets",
                    ranges=[
                        Range(Quantity.NBJets, 2, 2),
                        Range(Quantity.NJets, 5, 5),
                        Range(
                            Quantity.CharmQuantileHj1,
                            selection[hj1][1][0],
                            selection[hj1][1][1],
                        ),
                        Range(
                            Quantity.CharmQuantileHj2,
                            selection[hj2][1][0],
                            selection[hj2][1][1],
                        ),
                    ],
                )
            )
            variations.append(
                Variation(
                    f"{reg}6j",
                    LeptonSign.AnySign,
                    label=f"{reg}, 6 jets",
                    ranges=[
                        Range(Quantity.NBJets, 2, 2),
                        Range(Quantity.NJets, 6, 6),
                        Range(
                            Quantity.CharmQuantileHj1,
                            selection[hj1][1][0],
                            selection[hj1][1][1],
                        ),
                        Range(
                            Quantity.CharmQuantileHj2,
                            selection[hj2][1][0],
                            selection[hj2][1][1],
                        ),
                    ],
                )
            )
            variations.append(
                Variation(
                    f"{reg}7j",
                    LeptonSign.AnySign,
                    label=f"{reg}, 7 jets",
                    ranges=[
                        Range(Quantity.NBJets, 2, 2),
                        Range(Quantity.NJets, 7, 7),
                        Range(
                            Quantity.CharmQuantileHj1,
                            selection[hj1][1][0],
                            selection[hj1][1][1],
                        ),
                        Range(
                            Quantity.CharmQuantileHj2,
                            selection[hj2][1][0],
                            selection[hj2][1][1],
                        ),
                    ],
                )
            )
            variations.append(
                Variation(
                    f"{reg}8j",
                    LeptonSign.AnySign,
                    label=f"{reg}, 8+ jets",
                    ranges=[
                        Range(Quantity.NBJets, 2, 2),
                        Range(Quantity.NJets, 8, "inf"),
                        Range(
                            Quantity.CharmQuantileHj1,
                            selection[hj1][1][0],
                            selection[hj1][1][1],
                        ),
                        Range(
                            Quantity.CharmQuantileHj2,
                            selection[hj2][1][0],
                            selection[hj2][1][1],
                        ),
                    ],
                )
            )

    for variation in variations:
        if id == "1L" or id == "2L":
            variation.ranges.append(Range(Quantity.Ptl1, 30, "inf"))
        if id == "2L":
            variation.ranges.append(Range(Quantity.Mass2l, 70, 110, inversed=True))

        # manual blinding
        # variation.ranges.append(Range(Quantity.MassH, 100, 150, inversed=True))

    return variations


class JobConfigCommon(JobConfigBase):
    disableFakes = True
    eventsPerJob = 5000000
    minJets = 4

    signals = Signals
    higgsEstimationMode = HiggsEstimation.TightestCharmJet

    ratioMin = 0
    ratioMax = 1.99999


class JobConfig0LBase(JobConfigCommon):
    enableLightLeptons = False
    fillMode = Fill.ZeroLepton
    channels = [
        LeptonChannel.ZeroLepton,
    ]

    variations = generate_regions(
        "0L", [WP.Tight, WP.Medium, WP.Loose, WP.Charm, WP.NoTag]
    )
    histograms = generate_histograms("0L")

    samples = SamplesMultijet


class JobConfig1LBase(JobConfigCommon):
    fillMode = Fill.SingleLepton
    channels = [
        LeptonChannel.SingleLepton,
        LeptonChannel.SingleElectron,
        LeptonChannel.SingleMuon,
    ]

    variations = generate_regions(
        "1L", [WP.Tight, WP.Medium, WP.Loose, WP.Charm, WP.NoTag]
    )
    histograms = generate_histograms("1L")

    samples = Samples


class JobConfig2LBase(JobConfigCommon):
    fillMode = Fill.DiLepton
    channels = [
        LeptonChannel.DiLepton,
        LeptonChannel.DiElectron,
        LeptonChannel.DiMuon,
        LeptonChannel.ElectronMuon,
    ]

    variations = generate_regions(
        "2L", [WP.Tight, WP.Medium, WP.Loose, WP.Charm, WP.NoTag]
    )
    histograms = generate_histograms("2L")

    samples = Samples
