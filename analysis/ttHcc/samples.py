from TNAnalysis.config import Sample
from TNAnalysis.enums import Color
from TNAnalysis.samples import (
    Dijet,
    Dijet_bb,
    Fakes,
    Top_ttbar_enhanced,
    Top_ttbar_inclusive,
    VH_inclusive,
    ttH_inclusive,
)

Fakes.fill = Fakes.line = Color.AtlasGray
Fakes.line_width = 0
Dijet.fill = Dijet.line = Color.AtlasGray
Dijet.line_width = 0
Dijet_bb.fill = Dijet_bb.line = Color.AtlasGray
Dijet_bb.line_width = 0
VH_inclusive.fill = VH_inclusive.line = Color.MicroCvdPurple5
VH_inclusive.line_width = 0
ttH_inclusive.fill = ttH_inclusive.line = Color.AtlasBlue
ttH_inclusive.line_width = 0
Top_ttbar_enhanced.fill = Top_ttbar_enhanced.line = Color.AtlasYellow
Top_ttbar_enhanced.line_width = 0
Top_ttbar_inclusive.fill = Top_ttbar_inclusive.line = Color.AtlasYellow
Top_ttbar_inclusive.line_width = 0

ttH_cc = Sample(
    "ttH_cc",
    "t#bar{t}H#rightarrowcc",
    Color.MicroCvdPurple3,
    Color.MicroCvdPurple3,
    id_override=True,
)
ttH_cc.line_width = 0
ttH_cc_signal = Sample(
    "ttH_cc",
    "t#bar{t}H#rightarrowcc x 100",
    Color.MicroCvdBlue4,
    Color.MicroCvdBlue4,
    id_override=True,
    scale=100,
)
ttH_bb = Sample(
    "ttH_bb",
    "t#bar{t}H#rightarrowbb",
    Color.MicroCvdPurple1,
    Color.MicroCvdPurple1,
    id_override=True,
)
ttH_bb.line_width = 0
ttH_other = Sample(
    "ttH_other",
    "t#bar{t}H#rightarrowother",
    Color.MicroCvdPurple4,
    Color.MicroCvdPurple4,
    id_override=True,
)
ttH_other.line_width = 0
Top_ttbar_inclusive_HFlight = Sample(
    "ttbar_inclusive_HFlight",
    "t#bar{t}^{} + light",
    Color.MicroCvdTurquoise1,
    Color.MicroCvdTurquoise1,
    id_override=True,
)
Top_ttbar_inclusive_HFlight.line_width = 0
Top_ttbar_inclusive_HF1c = Sample(
    "ttbar_inclusive_HF1c",
    "t#bar{t}^{} + 1c",
    Color.MicroCvdTurquoise2,
    Color.MicroCvdTurquoise2,
    id_override=True,
)
Top_ttbar_inclusive_HF1c.line_width = 0
Top_ttbar_inclusive_HF2c = Sample(
    "ttbar_inclusive_HF2c",
    "t#bar{t}^{} #geq 2c",
    Color.MicroCvdTurquoise3,
    Color.MicroCvdTurquoise3,
    id_override=True,
)
Top_ttbar_inclusive_HF2c.line_width = 0
Top_ttbar_inclusive_HF1C = Sample(
    "ttbar_inclusive_HF1C",
    "t#bar{t}^{} 1C",
    Color.MicroCvdBlue3,
    Color.MicroCvdBlue3,
    id_override=True,
)
Top_ttbar_inclusive_HF1C.line_width = 0
Top_ttbar_inclusive_HF2cNo1C = Sample(
    "ttbar_inclusive_HF2cNo1C",
    "t#bar{t}^{} #geq 2c",
    Color.MicroCvdTurquoise3,
    Color.MicroCvdTurquoise3,
    id_override=True,
)
Top_ttbar_inclusive_HF2cNo1C.line_width = 0
Top_ttbar_inclusive_HF1b = Sample(
    "ttbar_inclusive_HF1b",
    "t#bar{t}^{} + 1b",
    Color.MicroCvdTurquoise4,
    Color.MicroCvdTurquoise4,
    id_override=True,
)
Top_ttbar_inclusive_HF1b.line_width = 0
Top_ttbar_inclusive_HF2b = Sample(
    "ttbar_inclusive_HF2b",
    "t#bar{t}^{} #geq 2b",
    Color.MicroCvdTurquoise5,
    Color.MicroCvdTurquoise5,
    id_override=True,
)
Top_ttbar_inclusive_HF2b.line_width = 0
Top_ttbar_inclusive_HF1B = Sample(
    "ttbar_inclusive_HF1B",
    "t#bar{t}^{} + 1B",
    Color.MicroCvdBlue5,
    Color.MicroCvdBlue5,
    id_override=True,
)
Top_ttbar_inclusive_HF1B.line_width = 0
Top_ttbar_inclusive_HF2bNo1B = Sample(
    "ttbar_inclusive_HF2bNo1B",
    "t#bar{t}^{} #geq 2b",
    Color.MicroCvdTurquoise5,
    Color.MicroCvdTurquoise5,
    id_override=True,
)
Top_ttbar_inclusive_HF2bNo1B.line_width = 0
Top_ttbar_enhanced_HFlight = Sample(
    "ttbar_enhanced_HFlight",
    "t#bar{t}^{} + light",
    Color.MicroCvdTurquoise1,
    Color.MicroCvdTurquoise1,
    id_override=True,
)
Top_ttbar_enhanced_HFlight.line_width = 0
Top_ttbar_enhanced_HF1c = Sample(
    "ttbar_enhanced_HF1c",
    "t#bar{t}^{} + 1c",
    Color.MicroCvdTurquoise2,
    Color.MicroCvdTurquoise2,
    id_override=True,
)
Top_ttbar_enhanced_HF1c.line_width = 0
Top_ttbar_enhanced_HF2c = Sample(
    "ttbar_enhanced_HF2c",
    "t#bar{t}^{} #geq 2c",
    Color.MicroCvdTurquoise3,
    Color.MicroCvdTurquoise3,
    id_override=True,
)
Top_ttbar_enhanced_HF2c.line_width = 0
Top_ttbar_enhanced_HF1C = Sample(
    "ttbar_enhanced_HF1C",
    "t#bar{t}^{} + 1C",
    Color.MicroCvdBlue3,
    Color.MicroCvdBlue3,
    id_override=True,
)
Top_ttbar_enhanced_HF1C.line_width = 0
Top_ttbar_enhanced_HF2cNo1C = Sample(
    "ttbar_enhanced_HF2cNo1C",
    "t#bar{t}^{} #geq 2c",
    Color.MicroCvdTurquoise3,
    Color.MicroCvdTurquoise3,
    id_override=True,
)
Top_ttbar_enhanced_HF2cNo1C.line_width = 0
Top_ttbar_enhanced_HF1b = Sample(
    "ttbar_enhanced_HF1b",
    "t#bar{t}^{} + 1b",
    Color.MicroCvdTurquoise4,
    Color.MicroCvdTurquoise4,
    id_override=True,
)
Top_ttbar_enhanced_HF1b.line_width = 0
Top_ttbar_enhanced_HF2b = Sample(
    "ttbar_enhanced_HF2b",
    "t#bar{t}^{} #geq 2b",
    Color.MicroCvdTurquoise5,
    Color.MicroCvdTurquoise5,
    id_override=True,
)
Top_ttbar_enhanced_HF2b.line_width = 0
Top_ttbar_enhanced_HF1B = Sample(
    "ttbar_enhanced_HF1B",
    "t#bar{t}^{} + 1B ",
    Color.MicroCvdBlue5,
    Color.MicroCvdBlue5,
    id_override=True,
)
Top_ttbar_enhanced_HF1B.line_width = 0
Top_ttbar_enhanced_HF2bNo1B = Sample(
    "ttbar_enhanced_HF2bNo1B",
    "t#bar{t}^{} #geq 2b",
    Color.MicroCvdTurquoise5,
    Color.MicroCvdTurquoise5,
    id_override=True,
)
Top_ttbar_enhanced_HF2bNo1B.line_width = 0
V_plus_VV_jets = Sample("EWK", "V(V)+jets", Color.AtlasOrange, Color.AtlasOrange)
V_plus_VV_jets.line_width = 0
V_plus_VV_jets_allhad = Sample(
    "EWK_allhad", "V(V)+jets", Color.AtlasOrange, Color.AtlasOrange
)
V_plus_VV_jets_allhad.line_width = 0
Top_other = Sample("othertop", "Other top", Color.AtlasRedDarker, Color.AtlasRedDarker)
Top_other.line_width = 0
Top_other_nottX = Sample(
    "othertop_nottX", "Other top", Color.AtlasRedDarker, Color.AtlasRedDarker
)
Top_other_nottX.line_width = 0
Top_ttZ = Sample("ttZ", "ttZ", Color.AtlasGreenDarker, Color.AtlasGreenDarker)
Top_ttZ.line_width = 0
Top_ttW = Sample("ttW", "ttW", Color.MicroBrown1, Color.MicroBrown1)
Top_ttW.line_width = 0

# Change labels for ttHcc
VH_inclusive.label = "VH(bb/cc)"
