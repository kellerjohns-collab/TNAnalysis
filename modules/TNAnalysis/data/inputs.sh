#
# Common input definitions
#
:
# shellcheck disable=SC2154
if [[ $JOB_fakes -eq 1 ]]; then
  if [[ -z ${INPUT_FAKEINFO+x} ]]; then
    export INPUT_FAKEINFO="$INPUT_PATH/fake_factors.root"
  fi
fi

# Signals
if [[ $INPUT_SAMPLE = "sig"* ]]; then
  if [[ -f "$TNANALYSIS/python/$ANALYSIS_NAME/signal.sh" ]]; then
    # shellcheck disable=SC1090
    source "$TNANALYSIS/python/$ANALYSIS_NAME/signal.sh"
  fi
# Z+jets
elif [[ $INPUT_SAMPLE = "Zjets" ]]; then
  INPUT_FIND="-iname Zjets_MC*.root -o -iname Zjets_light_MC*.root -o -iname Zjets_Sherpa2211_MC*.root -o -iname Zjets_light_Sherpa2211_MC*.root"
  INPUT_META_FIND="-iname Zjets_MC.root -o -iname Zjets_light_MC.root -o -iname Zjets_Sherpa2211_MC.root -o -iname Zjets_light_Sherpa2211_MC.root"
elif [[ $INPUT_SAMPLE = "Zjets_heavy" ]]; then
  INPUT_FIND="-iname Zjets_MC*.root -o -iname Zjets_Sherpa2211_MC*.root"
  INPUT_META_FIND="-iname Zjets_MC.root -o -iname Zjets_Sherpa2211_MC.root"
elif [[ $INPUT_SAMPLE = "Zjets_light" ]]; then
  INPUT_FIND="-iname Zjets_light_MC*.root -o -iname Zjets_light_Sherpa2211_MC*.root"
  INPUT_META_FIND="-iname Zjets_light_MC.root -o -iname Zjets_light_Sherpa2211_MC.root"
elif [[ $INPUT_SAMPLE = "Zjets_allhad" ]]; then
  INPUT_FIND="-iname Zjets_allhad_MC*.root"
  INPUT_META_FIND="-iname Zjets_allhad_MC.root"
elif [[ $INPUT_SAMPLE = "Zjets_bb" ]]; then
  INPUT_FIND="-iname Zjets_bb_MC*.root"
  INPUT_META_FIND="-iname Zjets_bb_MC.root"
# W+jets
elif [[ $INPUT_SAMPLE = "Wjets" ]]; then
  INPUT_FIND="-iname Wjets_MC*.root -o -iname Wjets_Sherpa2211_MC*.root"
  INPUT_META_FIND="-iname Wjets_MC.root -o -iname Wjets_Sherpa2211_MC.root"
elif [[ $INPUT_SAMPLE = "Wjets_allhad" ]]; then
  INPUT_FIND="-iname Wjets_allhad_MC*.root"
  INPUT_META_FIND="-iname Wjets_allhad_MC.root"
# Top quarks
elif [[ $INPUT_SAMPLE = "ttbar_inclusive" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_enhanced" ]]; then
  if [[ "$OPT_systematics" = "HeavyFlavour" ]] || [[ $INPUT_TTBAR_HF_FORCE -eq 1 ]]; then
    INPUT_FIND="-iname ttbar_inclusive_fast_MC*.root"
    INPUT_META_FIND="-iname ttbar_inclusive_fast_MC.root"
  else
    INPUT_FIND="-iname ttbar_inclusive_MC*.root -o -iname ttbar_inclusive_sliced_HT_MC*.root -o -iname ttbar_inclusive_sliced_MET_MC*.root"
    INPUT_META_FIND="-iname ttbar_inclusive_MC.root -o -iname ttbar_inclusive_sliced_HT_MC.root -o -iname ttbar_inclusive_sliced_MET_MC.root"
  fi
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_fast" || $INPUT_SAMPLE = "ttbar_enhanced_fast"  ]]; then
  INPUT_FIND="-iname ttbar_inclusive_fast_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_fast_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_HT" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_sliced_HT_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_sliced_HT_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_MET" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_sliced_MET_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_sliced_MET_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_hdamp_fast" ||  $INPUT_SAMPLE = "ttbar_enhanced_hdamp_fast" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_hdamp_fast_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_hdamp_fast_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_pThard_fast" ||  $INPUT_SAMPLE = "ttbar_enhanced_pThard_fast" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_pThard_fast_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_pThard_fast_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_madspin_fast" ||  $INPUT_SAMPLE = "ttbar_enhanced_madspin_fast" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_madspin_fast_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_madspin_fast_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_Trec_fast" ||  $INPUT_SAMPLE = "ttbar_enhanced_Trec_fast" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_Trec_fast_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_Trec_fast_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_aMcAtNlo_fast" || $INPUT_SAMPLE = "ttbar_enhanced_aMcAtNlo_fast" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_aMcAtNlo_fast_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_aMcAtNlo_fast_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_Herwig71_fast" || $INPUT_SAMPLE = "ttbar_enhanced_Herwig71_fast" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_Herwig71_fast_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_Herwig71_fast_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_mtop169_fast" ||  $INPUT_SAMPLE = "ttbar_enhanced_mtop169_fast" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_mtop169_fast_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_mtop169_fast_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_mtop172_fast" ||  $INPUT_SAMPLE = "ttbar_enhanced_mtop172_fast" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_mtop172_fast_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_mtop172_fast_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_mtop173_fast" ||  $INPUT_SAMPLE = "ttbar_enhanced_mtop173_fast" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_mtop173_fast_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_mtop173_fast_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_mtop176_fast" ||  $INPUT_SAMPLE = "ttbar_enhanced_mtop176_fast" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_mtop176_fast_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_mtop176_fast_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_MiNNLO_stable" ||  $INPUT_SAMPLE = "ttbar_enhanced_MiNNLO_stable" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_MiNNLO_stable_MC*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_MiNNLO_stable_MC.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_MiNNLO_test" ||  $INPUT_SAMPLE = "ttbar_enhanced_MiNNLO_test" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_MiNNLO_TRUTH*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_MiNNLO_TRUTH.root"
elif [[ $INPUT_SAMPLE = "ttbar_inclusive_MiNNLO_test_alt" ||  $INPUT_SAMPLE = "ttbar_enhanced_MiNNLO_test_alt" ]]; then
  INPUT_FIND="-iname ttbar_inclusive_MiNNLO_alt_TRUTH*.root"
  INPUT_META_FIND="-iname ttbar_inclusive_MiNNLO_alt_TRUTH.root"
elif [[ $INPUT_SAMPLE = "ttbar_dilepton" ]]; then
  INPUT_FIND="-iname ttbar_dilepton_MC*.root"
  INPUT_META_FIND="-iname ttbar_dilepton_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_DR_dyn" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_MC*.root -o -iname singletop_inclusive_noWt_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_MC.root -o -iname singletop_inclusive_noWt_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_DS_dyn" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DS_dyn_MC*.root -o -iname singletop_inclusive_noWt_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DS_dyn_MC.root -o -iname singletop_inclusive_noWt_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_hdamp_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_hdamp_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_hdamp_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_pThard_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_pThard_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_pThard_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_madspin" ]]; then
  # TODO: temporary
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_Trec" ]]; then
  # TODO: temporary
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_aMcAtNlo_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_aMcAtNlo_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_aMcAtNlo_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_Herwig71_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_Herwig71_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_Herwig71_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_Herwig72_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_Herwig72_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_Herwig72_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_mtop169_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_mtop169_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_mtop169_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_mtop172_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_mtop172_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_mtop172_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_mtop173_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_mtop173_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_mtop173_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_mtop176_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DR_dyn_mtop176_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DR_dyn_mtop176_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DS" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DS_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DS_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DS_dyn" ]]; then
  INPUT_FIND="-iname singletop_inclusive_Wt_DS_dyn_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_Wt_DS_dyn_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_noWt" ]]; then
  INPUT_FIND="-iname singletop_inclusive_noWt_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_noWt_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_noWt_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_noWt_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_noWt_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_noWt_aMcAtNlo_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_noWt_aMcAtNlo_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_noWt_aMcAtNlo_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_inclusive_noWt_Herwig70_fast" ]]; then
  INPUT_FIND="-iname singletop_inclusive_noWt_Herwig70_fast_MC*.root"
  INPUT_META_FIND="-iname singletop_inclusive_noWt_Herwig70_fast_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_dilepton_DR_dyn" ]]; then
  INPUT_FIND="-iname singletop_dilepton_Wt_DR_dyn_MC*.root -o -iname singletop_inclusive_noWt_MC*.root"
  INPUT_META_FIND="-iname singletop_dilepton_Wt_DR_dyn_MC.root -o -iname singletop_inclusive_noWt_MC.root"
elif [[ $INPUT_SAMPLE = "singletop_dilepton_Wt_DR_dyn" ]]; then
  INPUT_FIND="-iname singletop_dilepton_Wt_DR_dyn_MC*.root"
  INPUT_META_FIND="-iname singletop_dilepton_Wt_DR_dyn_MC.root"
elif [[ $INPUT_SAMPLE = "ttX" ]]; then
  INPUT_FIND="-iname ttX_MC*.root"
  INPUT_META_FIND="-iname ttX_MC.root"
elif [[ $INPUT_SAMPLE = "ttH_inclusive" ]]; then
  INPUT_FIND="-iname ttH_MC*.root"
  INPUT_META_FIND="-iname ttH_MC.root"
elif [[ $INPUT_SAMPLE = "VH_inclusive" ]]; then
  INPUT_FIND="-iname VH_MC*.root"
  INPUT_META_FIND="-iname VH_MC.root"
elif [[ $INPUT_SAMPLE = "raretop" ]]; then
  INPUT_FIND="-iname raretop_MC*.root"
  INPUT_META_FIND="-iname raretop_MC.root"
elif [[ $INPUT_SAMPLE = "othertop" ]]; then
  INPUT_FIND="-iname raretop_MC*.root -o -iname ttX_MC*.root -o -iname ttH_MC*.root"
  INPUT_META_FIND="-iname raretop_MC.root -o -iname ttX_MC.root -o -iname ttH_MC.root"
# Diboson
elif [[ $INPUT_SAMPLE = "diboson" ]]; then
  INPUT_FIND="-iname diboson_MC*.root -o -iname diboson_Sherpa2211_MC*.root"
  INPUT_META_FIND="-iname diboson_MC.root -o -iname diboson_Sherpa2211_MC.root"
# Triboson
elif [[ $INPUT_SAMPLE = "multiboson" ]]; then
  INPUT_FIND="-iname multiboson_MC*.root"
  INPUT_META_FIND="-iname multiboson_MC.root"
# Dijet
elif [[ $INPUT_SAMPLE = "dijet" ]]; then
  INPUT_FIND="-iname dijet_MC*.root"
  INPUT_META_FIND="-iname dijet_MC.root"
elif [[ $INPUT_SAMPLE = "dijet_bb" ]]; then
  INPUT_FIND="-iname dijet_bb_MC*.root"
  INPUT_META_FIND="-iname dijet_bb_MC.root"
# V+gamma
elif [[ $INPUT_SAMPLE = "Vgamma" ]]; then
  INPUT_FIND="-iname Vgamma_MC*.root"
  INPUT_META_FIND="-iname Vgamma_MC.root"
# Data
elif [[ $INPUT_SAMPLE = "data" ]]; then
  INPUT_FIND="-iname Data_*.root"
  INPUT_META_FIND="-iname Data_*.root"
# Recast
elif [[ $INPUT_SAMPLE = "recast100" ]]; then
  INPUT_FIND="-iname signal*.root"
  INPUT_META_FIND="-iname signal.root"
# Generic
else
  INPUT_FIND="-iname ${INPUT_SAMPLE}.*.root"
  INPUT_META_FIND="-iname ${INPUT_SAMPLE}.root"
fi

if [[ -f "$TNANALYSIS/python/$ANALYSIS_NAME/inputs.sh" ]]; then
  # shellcheck disable=SC1090
  source "$TNANALYSIS/python/$ANALYSIS_NAME/inputs.sh"
fi

export INPUT_FIND
export INPUT_META_FIND
