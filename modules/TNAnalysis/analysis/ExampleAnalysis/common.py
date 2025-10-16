from TNAnalysis.samples import Top_other, Diboson, DrellYan, DrellYan_light, DrellYan_heavy, WJets, \
    Top_ttbar_inclusive, Top_ttbar_enhanced, Top_ttbar_inclusive_sliced_HT, Top_ttbar_inclusive_sliced_MET, \
    Top_single_inclusive_DR_dyn, \
    Top_single_inclusive_Wt_DR, Top_single_inclusive_Wt_DR_dyn, \
    Top_single_inclusive_Wt_DS, Top_single_inclusive_Wt_DS_dyn, \
    Top_single_inclusive_noWt, Top_rare, \
    Fakes, Dijet_fakes

SamplesZPeak = [
    Dijet_fakes,
    Fakes,
    WJets,
    Diboson,
    Top_rare,
    Top_single_inclusive_noWt,
    Top_single_inclusive_DR_dyn,
    Top_ttbar_enhanced,
    DrellYan,
]

SamplesPreselection = [
    Diboson,
    Top_rare,
    DrellYan_heavy,
    DrellYan_light,
    WJets,
    Top_single_inclusive_Wt_DR,
    Top_single_inclusive_Wt_DR_dyn,
    Top_single_inclusive_Wt_DS,
    Top_single_inclusive_Wt_DS_dyn,
    Top_single_inclusive_noWt,
    Top_ttbar_inclusive,
    Top_ttbar_inclusive_sliced_HT,
    Top_ttbar_inclusive_sliced_MET
]

SamplesUnfolding = [
    Top_ttbar_enhanced,
    Top_single_inclusive_Wt_DR,
    Top_single_inclusive_Wt_DR_dyn,
    Top_single_inclusive_Wt_DS,
    Top_single_inclusive_Wt_DS_dyn,
]

SamplesFakes = [
    Top_other,
    Top_single_inclusive_DR_dyn,
    Top_ttbar_enhanced,
    Diboson,
    DrellYan,
    WJets,
    Dijet_fakes,
    Fakes,
]
