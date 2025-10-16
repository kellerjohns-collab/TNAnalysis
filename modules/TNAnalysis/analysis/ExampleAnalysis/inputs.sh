# Other top
if [[ $INPUT_SAMPLE = "other_top_noWt" ]]; then
  INPUT_FIND="-iname singletop_inclusive_noWt_MC*.root -o -iname raretop_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_noWt_MC.root -o -iname raretop_MC.root"
fi
