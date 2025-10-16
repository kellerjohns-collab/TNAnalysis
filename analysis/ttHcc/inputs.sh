if [[ $INPUT_SAMPLE = "ttH_cc" || $INPUT_SAMPLE = "ttH_bb" || $INPUT_SAMPLE = "ttH_other" ]]; then
  INPUT_FIND="-iname ttH_MC*.root"
  INPUT_META_FIND="-iname ttH_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_HFlight" || $INPUT_SAMPLE = "ttbar_inclusive_HF1c" || $INPUT_SAMPLE = "ttbar_inclusive_HF1C" || $INPUT_SAMPLE = "ttbar_inclusive_HF2cNo1C" || $INPUT_SAMPLE = "ttbar_inclusive_HF2c" || $INPUT_SAMPLE = "ttbar_inclusive_HF1b" || $INPUT_SAMPLE = "ttbar_inclusive_HF1B" || $INPUT_SAMPLE = "ttbar_inclusive_HF2bNo1B" || $INPUT_SAMPLE = "ttbar_inclusive_HF2b" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_enhanced_HFlight" || $INPUT_SAMPLE = "ttbar_enhanced_HF1c" || $INPUT_SAMPLE = "ttbar_enhanced_HF1C" || $INPUT_SAMPLE = "ttbar_enhanced_HF2cNo1C" || $INPUT_SAMPLE = "ttbar_enhanced_HF2c" || $INPUT_SAMPLE = "ttbar_enhanced_HF1b" || $INPUT_SAMPLE = "ttbar_enhanced_HF1B" || $INPUT_SAMPLE = "ttbar_enhanced_HF2bNo1B" || $INPUT_SAMPLE = "ttbar_enhanced_HF2b" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_MC*.root -o -iname ttbar_inclusive_sliced_HT_MC*.root -o -iname ttbar_inclusive_sliced_MET_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_MC.root -o -iname ttbar_inclusive_sliced_HT_MC.root -o -iname ttbar_inclusive_sliced_MET_MC.root"
elif [[ $INPUT_SAMPLE = "EWK" ]]; then
  # V+jets and VV+jets
  INPUT_FIND="-iname Wjets_MC*.root -o -iname Zjets_MC*.root -o -iname Zjets_light_MC*.root -o -iname diboson_MC*.root"
  INPUT_META_FIND="-iname Wjets_MC.root -o -iname Zjets_MC.root -o -iname Zjets_light_MC.root -o -iname diboson_MC.root"
elif [[ $INPUT_SAMPLE = "EWK_allhad" ]]; then
  # V+jets and VV+jets (allhad)
  INPUT_FIND="-iname Wjets_allhad_MC*.root -o -iname Zjets_allhad_MC*.root -o -iname Zjets_bb_MC*.root -o -iname diboson_MC*.root"
  INPUT_META_FIND="-iname Wjets_allhad_MC.root -o -iname Zjets_allhad_MC.root -o -iname Zjets_bb_MC.root -o -iname diboson_MC.root"
elif [[ $INPUT_SAMPLE = "othertop" ]]; then
  # single-top + ttX + rare top
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_MC*.root -o -iname singletop_inclusive_noWt_MC*.root -o -iname raretop_MC*.root -o -iname ttX_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_MC.root -o -iname singletop_inclusive_noWt_MC.root -o -iname raretop_MC.root -o -iname ttX_MC.root"
elif [[ $INPUT_SAMPLE = "othertop_nottX" ]]; then
  # single-top + rare top (without ttW and ttZ)
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_MC*.root -o -iname singletop_inclusive_noWt_MC*.root -o -iname raretop_MC*.root -o -iname ttX_ttWW_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_MC.root -o -iname singletop_inclusive_noWt_MC.root -o -iname raretop_MC.root -o -iname ttX_ttWW_MC.root"
elif [[ $INPUT_SAMPLE = "ttW" ]]; then
  # ttW
  INPUT_FIND="-iname ttX_ttW_MC*.root"
  INPUT_META_FIND="-iname ttX_ttW_MC.root"
elif [[ $INPUT_SAMPLE = "ttZ" ]]; then
  # ttZ
  INPUT_FIND="-iname ttX_ttZ_MC*.root"
  INPUT_META_FIND="-iname ttX_ttZ_MC.root"
fi
