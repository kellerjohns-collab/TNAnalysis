GRID_INPUT=""
GRID_INPUT_METADATA=""
GRID_NAME=""

if [[ -f "$TNANALYSIS/python/$ANALYSIS_NAME/grid_inputs.sh" ]]; then
  # shellcheck disable=SC1090
  source "$TNANALYSIS/python/$ANALYSIS_NAME/grid_inputs.sh"

  export GRID_INPUT
  export GRID_INPUT_METADATA
  export GRID_NAME
  export INPUT_META_FIND

elif [[ "$ANALYSIS_PRODUCTION_VERSION" = "WbWbSys.v5" ]]; then
  GRID_INPUT_METADATA="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.metadata"
  if [[ $INPUT_SAMPLE = "Wjets" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.Wjets_Sherpa2211_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.Wjets_Sherpa2211_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.Wjets_Sherpa2211_MC16e.r1_tree.root"
    GRID_NAME="Wjets_Sherpa2211_MC"
  elif [[ $INPUT_SAMPLE = "Zjets_heavy" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.Zjets_Sherpa2211_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.Zjets_Sherpa2211_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.Zjets_Sherpa2211_MC16e.r1_tree.root"
    GRID_NAME="Zjets_Sherpa2211_MC"
  elif [[ $INPUT_SAMPLE = "Zjets_light" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.Zjets_light_Sherpa2211_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.Zjets_light_Sherpa2211_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.Zjets_light_Sherpa2211_MC16e.r1_tree.root"
    GRID_NAME="Zjets_light_Sherpa2211_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_MC16e.r1_tree.root"
    GRID_NAME="ttbar_inclusive_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_HT" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_sliced_HT_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_sliced_HT_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_sliced_HT_MC16e.r1_tree.root"
    GRID_NAME="ttbar_inclusive_sliced_HT_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_MET" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_sliced_MET_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_sliced_MET_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_sliced_MET_MC16e.r1_tree.root"
    GRID_NAME="ttbar_inclusive_sliced_MET_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_fast" || $INPUT_SAMPLE = "ttbar_enhanced_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="ttbar_inclusive_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_hdamp_fast" || $INPUT_SAMPLE = "ttbar_enhanced_hdamp_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_hdamp_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_hdamp_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_hdamp_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="ttbar_inclusive_hdamp_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_pThard_fast" || $INPUT_SAMPLE = "ttbar_enhanced_pThard_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_pThard_fast_MC16a_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_pThard_fast_MC16d_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_pThard_fast_MC16e_fast.r10_tree.root"
    GRID_NAME="ttbar_inclusive_pThard_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_madspin_fast" || $INPUT_SAMPLE = "ttbar_enhanced_madspin_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_madspin_fast_MC16a_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_madspin_fast_MC16d_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_madspin_fast_MC16e_fast.r10_tree.root"
    GRID_NAME="ttbar_inclusive_madspin_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_Trec_fast" || $INPUT_SAMPLE = "ttbar_enhanced_Trec_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_Trec_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_Trec_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_Trec_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="ttbar_inclusive_Trec_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_aMcAtNlo_fast" || $INPUT_SAMPLE = "ttbar_enhanced_aMcAtNlo_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_aMcAtNlo_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_aMcAtNlo_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_aMcAtNlo_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="ttbar_inclusive_aMcAtNlo_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_Herwig71_fast" || $INPUT_SAMPLE = "ttbar_enhanced_Herwig71_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_Herwig71_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_Herwig71_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_Herwig71_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="ttbar_inclusive_Herwig71_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_mtop169_fast" || $INPUT_SAMPLE = "ttbar_enhanced_mtop169_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop169_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop169_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop169_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="ttbar_inclusive_mtop169_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_mtop172_fast" || $INPUT_SAMPLE = "ttbar_enhanced_mtop172_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop172_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop172_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop172_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="ttbar_inclusive_mtop172_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_mtop173_fast" || $INPUT_SAMPLE = "ttbar_enhanced_mtop173_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop173_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop173_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop173_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="ttbar_inclusive_mtop173_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_mtop176_fast" || $INPUT_SAMPLE = "ttbar_enhanced_mtop176_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop176_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop176_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop176_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="ttbar_inclusive_mtop176_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DR_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DR_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DR_MC16e.r1_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DR_dyn_MC16a.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DR_dyn_MC16d.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DR_dyn_MC16e.r10_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DS" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DS_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DS_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DS_MC16e.r1_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DS_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DS_dyn" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DS_dyn_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DS_dyn_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DS_dyn_MC16e.r1_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DS_dyn_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_noWt" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_noWt_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_noWt_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_noWt_MC16e.r1_tree.root"
    GRID_NAME="singletop_inclusive_noWt_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_fast_MC16a_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_fast_MC16d_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_fast_MC16e_fast.r10_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_hdamp_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_hdamp_fast_MC16a_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_hdamp_fast_MC16d_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_hdamp_fast_MC16e_fast.r10_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_hdamp_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_pThard_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_pThard_fast_MC16a_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_pThard_fast_MC16d_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_pThard_fast_MC16e_fast.r10_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_pThard_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_aMcAtNlo_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_aMcAtNlo_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_aMcAtNlo_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_aMcAtNlo_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_aMcAtNlo_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_Herwig71_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_Herwig71_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_Herwig71_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_Herwig71_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_Herwig71_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_Herwig72_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_Herwig72_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_Herwig72_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_Herwig72_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_Herwig72_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_noWt_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_noWt_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_noWt_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_noWt_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="singletop_inclusive_noWt_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_mtop169_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop169_fast_MC16a_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop169_fast_MC16d_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop169_fast_MC16e_fast.r10_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_mtop169_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_mtop172_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop172_fast_MC16a_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop172_fast_MC16d_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop172_fast_MC16e_fast.r10_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_mtop172_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_mtop173_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop173_fast_MC16a_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop173_fast_MC16d_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop173_fast_MC16e_fast.r10_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_mtop173_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_mtop176_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop176_fast_MC16a_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop176_fast_MC16d_fast.r10_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop176_fast_MC16e_fast.r10_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_mtop176_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_noWt_aMcAtNlo_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_noWt_aMcAtNlo_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_noWt_aMcAtNlo_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_noWt_aMcAtNlo_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="singletop_inclusive_noWt_aMcAtNlo_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_noWt_Herwig70_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_noWt_Herwig70_fast_MC16a_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_noWt_Herwig70_fast_MC16d_fast.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_noWt_Herwig70_fast_MC16e_fast.r1_tree.root"
    GRID_NAME="singletop_inclusive_noWt_Herwig70_fast_MC"
  elif [[ $INPUT_SAMPLE = "raretop" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.raretop_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.raretop_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.raretop_MC16e.r1_tree.root"
    GRID_NAME="raretop_MC"
  elif [[ $INPUT_SAMPLE = "diboson" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.diboson_Sherpa2211_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.diboson_Sherpa2211_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.diboson_Sherpa2211_MC16e.r1_tree.root"
    GRID_NAME="diboson_Sherpa2211_MC"
  elif [[ $INPUT_SAMPLE = "multiboson" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.multiboson_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.multiboson_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.multiboson_MC16e.r1_tree.root"
    GRID_NAME="multiboson_MC"
  elif [[ $INPUT_SAMPLE = "dijet" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbNominal.dijet_MC16a.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbNominal.dijet_MC16d.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbNominal.dijet_MC16e.r1_tree.root"
    GRID_NAME="dijet_MC"
  elif [[ $INPUT_SAMPLE = "data" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbNominal.Data_15.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbNominal.Data_16.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbNominal.Data_17.r1_tree.root,user.tadej.MultiLeptonAnalysis.v5.WbWbNominal.Data_18.r1_tree.root"
    GRID_NAME="data"
    INPUT_META_FIND="-iname data.root"
  fi

  export GRID_INPUT
  export GRID_INPUT_METADATA
  export GRID_NAME
  export INPUT_META_FIND

elif [[ "$ANALYSIS_PRODUCTION_VERSION" = "seesawR21.v1.seesawNominal" ]]; then
  GRID_INPUT_METADATA="user.jedebevc.seesawR21.v1.seesawNominal.metadata"
  if [[ $INPUT_SAMPLE = "Wjets" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.Wjets_Sherpa2211_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.Wjets_Sherpa2211_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.Wjets_Sherpa2211_MC16e.r1_tree.root"
    GRID_NAME="Wjets_Sherpa2211_MC"
  elif [[ $INPUT_SAMPLE = "Zjets_heavy" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.Zjets_Sherpa2211_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.Zjets_Sherpa2211_MC16d.r2_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.Zjets_Sherpa2211_MC16e.r1_tree.root"
    GRID_NAME="Zjets_Sherpa2211_MC"
  elif [[ $INPUT_SAMPLE = "Zjets_light" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.Zjets_light_Sherpa2211_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.Zjets_light_Sherpa2211_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.Zjets_light_Sherpa2211_MC16e.r1_tree.root"
    GRID_NAME="Zjets_light_Sherpa2211_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.ttbar_inclusive_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.ttbar_inclusive_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.ttbar_inclusive_MC16e.r1_tree.root"
    GRID_NAME="ttbar_inclusive_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_HT" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.ttbar_inclusive_sliced_HT_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.ttbar_inclusive_sliced_HT_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.ttbar_inclusive_sliced_HT_MC16e.r1_tree.root"
    GRID_NAME="ttbar_inclusive_sliced_HT_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_MET" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.ttbar_inclusive_sliced_MET_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.ttbar_inclusive_sliced_MET_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.ttbar_inclusive_sliced_MET_MC16e.r1_tree.root"
    GRID_NAME="ttbar_inclusive_sliced_MET_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_dilepton" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.ttbar_dilepton_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.ttbar_dilepton_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.ttbar_dilepton_MC16e.r1_tree.root"
    GRID_NAME="ttbar_dilepton_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.singletop_inclusive_Wt_DR_dyn_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.singletop_inclusive_Wt_DR_dyn_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.singletop_inclusive_Wt_DR_dyn_MC16e.r1_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DS_dyn" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.singletop_inclusive_Wt_DS_dyn_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.singletop_inclusive_Wt_DS_dyn_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.singletop_inclusive_Wt_DS_dyn_MC16e.r1_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DS_dyn_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_noWt" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.singletop_inclusive_noWt_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.singletop_inclusive_noWt_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.singletop_inclusive_noWt_MC16e.r1_tree.root"
    GRID_NAME="singletop_inclusive_noWt_MC"
  elif [[ $INPUT_SAMPLE = "singletop_dilepton_Wt_DR_dyn" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.singletop_dilepton_Wt_DR_dyn_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.singletop_dilepton_Wt_DR_dyn_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.singletop_dilepton_Wt_DR_dyn_MC16e.r1_tree.root"
    GRID_NAME="singletop_dilepton_Wt_DR_dyn_MC"
  elif [[ $INPUT_SAMPLE = "singletop_dilepton_Wt_DS_dyn" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.singletop_dilepton_Wt_DS_dyn_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.singletop_dilepton_Wt_DS_dyn_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.singletop_dilepton_Wt_DS_dyn_MC16e.r1_tree.root"
    GRID_NAME="singletop_dilepton_Wt_DS_dyn_MC"
  elif [[ $INPUT_SAMPLE = "raretop" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.raretop_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.raretop_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.raretop_MC16e.r1_tree.root"
    GRID_NAME="raretop_MC"
  elif [[ $INPUT_SAMPLE = "diboson" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.diboson_Sherpa2211_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.diboson_Sherpa2211_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.diboson_Sherpa2211_MC16e.r1_tree.root"
    GRID_NAME="diboson_Sherpa2211_MC"
  elif [[ $INPUT_SAMPLE = "multiboson" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.multiboson_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.multiboson_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.multiboson_MC16e.r1_tree.root"
    GRID_NAME="multiboson_MC"
  elif [[ $INPUT_SAMPLE = "dijet" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.dijet_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.dijet_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.dijet_MC16e.r1_tree.root"
    GRID_NAME="dijet_MC"
  elif [[ $INPUT_SAMPLE = "data" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawNominal.Data_15.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.Data_16.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.Data_17.r1_tree.root,user.jedebevc.seesawR21.v1.seesawNominal.Data_18.r1_tree.root"
    GRID_NAME="data"
    INPUT_META_FIND="-iname data.root"
  fi

  export GRID_INPUT
  export GRID_INPUT_METADATA
  export GRID_NAME
  export INPUT_META_FIND

elif [[ "$ANALYSIS_PRODUCTION_VERSION" = "seesawR21.v1.seesawFakes" ]]; then
  GRID_INPUT_METADATA="user.jedebevc.seesawR21.v1.seesawFakes.metadata"
  if [[ $INPUT_SAMPLE = "Wjets" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.Wjets_Sherpa2211_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.Wjets_Sherpa2211_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.Wjets_Sherpa2211_MC16e.r1_tree.root"
    GRID_NAME="Wjets_Sherpa2211_MC"
  elif [[ $INPUT_SAMPLE = "Zjets_heavy" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.Zjets_Sherpa2211_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.Zjets_Sherpa2211_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.Zjets_Sherpa2211_MC16e.r1_tree.root"
    GRID_NAME="Zjets_Sherpa2211_MC"
  elif [[ $INPUT_SAMPLE = "Zjets_light" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.Zjets_light_Sherpa2211_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.Zjets_light_Sherpa2211_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.Zjets_light_Sherpa2211_MC16e.r1_tree.root"
    GRID_NAME="Zjets_light_Sherpa2211_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.ttbar_inclusive_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.ttbar_inclusive_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.ttbar_inclusive_MC16e.r1_tree.root"
    GRID_NAME="ttbar_inclusive_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_HT" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.ttbar_inclusive_sliced_HT_MC16a.r2_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.ttbar_inclusive_sliced_HT_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.ttbar_inclusive_sliced_HT_MC16e.r1_tree.root"
    GRID_NAME="ttbar_inclusive_sliced_HT_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_MET" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.ttbar_inclusive_sliced_MET_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.ttbar_inclusive_sliced_MET_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.ttbar_inclusive_sliced_MET_MC16e.r1_tree.root"
    GRID_NAME="ttbar_inclusive_sliced_MET_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_dilepton" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.ttbar_dilepton_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.ttbar_dilepton_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.ttbar_dilepton_MC16e.r1_tree.root"
    GRID_NAME="ttbar_dilepton_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.singletop_inclusive_Wt_DR_dyn_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.singletop_inclusive_Wt_DR_dyn_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.singletop_inclusive_Wt_DR_dyn_MC16e.r1_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DS_dyn" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.singletop_inclusive_Wt_DS_dyn_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.singletop_inclusive_Wt_DS_dyn_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.singletop_inclusive_Wt_DS_dyn_MC16e.r1_tree.root"
    GRID_NAME="singletop_inclusive_Wt_DS_dyn_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_noWt" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.singletop_inclusive_noWt_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.singletop_inclusive_noWt_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.singletop_inclusive_noWt_MC16e.r1_tree.root"
    GRID_NAME="singletop_inclusive_noWt_MC"
  elif [[ $INPUT_SAMPLE = "singletop_dilepton_Wt_DR_dyn" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.singletop_dilepton_Wt_DR_dyn_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.singletop_dilepton_Wt_DR_dyn_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.singletop_dilepton_Wt_DR_dyn_MC16e.r1_tree.root"
    GRID_NAME="singletop_dilepton_Wt_DR_dyn_MC"
  elif [[ $INPUT_SAMPLE = "singletop_dilepton_Wt_DS_dyn" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.singletop_dilepton_Wt_DS_dyn_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.singletop_dilepton_Wt_DS_dyn_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.singletop_dilepton_Wt_DS_dyn_MC16e.r1_tree.root"
    GRID_NAME="singletop_dilepton_Wt_DS_dyn_MC"
  elif [[ $INPUT_SAMPLE = "raretop" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.raretop_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.raretop_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.raretop_MC16e.r1_tree.root"
    GRID_NAME="raretop_MC"
  elif [[ $INPUT_SAMPLE = "diboson" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.diboson_Sherpa2211_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.diboson_Sherpa2211_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.diboson_Sherpa2211_MC16e.r1_tree.root"
    GRID_NAME="diboson_Sherpa2211_MC"
  elif [[ $INPUT_SAMPLE = "multiboson" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.multiboson_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.multiboson_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.multiboson_MC16e.r1_tree.root"
    GRID_NAME="multiboson_MC"
  elif [[ $INPUT_SAMPLE = "dijet" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.dijet_MC16a.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.dijet_MC16d.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.dijet_MC16e.r1_tree.root"
    GRID_NAME="dijet_MC"
  elif [[ $INPUT_SAMPLE = "data" ]]; then
    GRID_INPUT="user.jedebevc.seesawR21.v1.seesawFakes.Data_15.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.Data_16.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.Data_17.r1_tree.root,user.jedebevc.seesawR21.v1.seesawFakes.Data_18.r1_tree.root"
    GRID_NAME="data"
    INPUT_META_FIND="-iname data.root"
  fi

  export GRID_INPUT
  export GRID_INPUT_METADATA
  export GRID_NAME
  export INPUT_META_FIND

elif [[ "$ANALYSIS_PRODUCTION_VERSION" = "SeeSawNominal.v1" ]]; then

  GRID_INPUT_METADATA="user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.metadata"

  if [[ $INPUT_SAMPLE = "Wjets" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.Wjets_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.Wjets_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.Wjets_MC20e.r1_tree"
    GRID_NAME="Wjets_MC"

  elif [[ $INPUT_SAMPLE = "Zjets_heavy" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.Zjets_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.Zjets_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.Zjets_MC20e.r1_tree"
    GRID_NAME="Zjets_MC"

  # elif [[ $INPUT_SAMPLE = "Zjets_light" ]]; then
  #   GRID_INPUT="user.jedebevc.SeeSawNominal.v1.Zjets_light_Sherpa2211_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.Zjets_light_Sherpa2211_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.Zjets_light_Sherpa2211_MC20e.r1_tree"
  #   GRID_NAME="Zjets_light_Sherpa2211_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_inclusive" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.ttbar_inclusive_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.ttbar_inclusive_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.ttbar_inclusive_MC20e.r1_tree"
    GRID_NAME="ttbar_inclusive_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_HT" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.ttbar_inclusive_sliced_HT_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.ttbar_inclusive_sliced_HT_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.ttbar_inclusive_sliced_HT_MC20e.r1_tree"
    GRID_NAME="ttbar_inclusive_sliced_HT_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_MET" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.ttbar_inclusive_sliced_MET_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.ttbar_inclusive_sliced_MET_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.ttbar_inclusive_sliced_MET_MC20e.r1_tree"
    GRID_NAME="ttbar_inclusive_sliced_MET_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_dilepton" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.ttbar_dilepton_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.ttbar_dilepton_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.ttbar_dilepton_MC20e.r1_tree"
    GRID_NAME="ttbar_dilepton_MC"

  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.singletop_inclusive_Wt_DR_dyn_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.singletop_inclusive_Wt_DR_dyn_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.singletop_inclusive_Wt_DR_dyn_MC20e.r1_tree"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_MC"

  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DS_dyn" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.singletop_inclusive_Wt_DS_dyn_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.singletop_inclusive_Wt_DS_dyn_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.singletop_inclusive_Wt_DS_dyn_MC20e.r1_tree"
    GRID_NAME="singletop_inclusive_Wt_DS_dyn_MC"

  elif [[ $INPUT_SAMPLE = "singletop_inclusive_noWt" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.singletop_inclusive_noWt_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.singletop_inclusive_noWt_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.singletop_inclusive_noWt_MC20e.r1_tree"
    GRID_NAME="singletop_inclusive_noWt_MC"

  elif [[ $INPUT_SAMPLE = "singletop_dilepton_Wt_DR_dyn" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.singletop_dilepton_Wt_DR_dyn_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.singletop_dilepton_Wt_DR_dyn_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.singletop_dilepton_Wt_DR_dyn_MC20e.r1_tree"
    GRID_NAME="singletop_dilepton_Wt_DR_dyn_MC"

  # elif [[ $INPUT_SAMPLE = "singletop_dilepton_Wt_DS_dyn" ]]; then
  #   GRID_INPUT="user.jedebevc.SeeSawNominal.v1.singletop_dilepton_Wt_DS_dyn_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.singletop_dilepton_Wt_DS_dyn_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.singletop_dilepton_Wt_DS_dyn_MC20e.r1_tree"
  #   GRID_NAME="singletop_dilepton_Wt_DS_dyn_MC"

  elif [[ $INPUT_SAMPLE = "raretop" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.raretop_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.raretop_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.raretop_MC20e.r1_tree"
    GRID_NAME="raretop_MC"

  elif [[ $INPUT_SAMPLE = "ttX" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.ttX_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.ttX_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.ttX_MC20e.r1_tree"
    GRID_NAME="ttX_MC"

  elif [[ $INPUT_SAMPLE = "ttH" || $INPUT_SAMPLE = "ttH_inclusive" ]]; then
    GRID_INPUT="user.janovak.SeeSawNominal.v1.ttH_MC20a.r2_tree,user.janovak.SeeSawNominal.v1.ttH_MC20d.r2_tree,user.janovak.SeeSawNominal.v1.ttH_MC20e.r2_tree"
    GRID_NAME="ttH_MC"

  elif [[ $INPUT_SAMPLE = "VH" || $INPUT_SAMPLE = "VH_inclusive" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.VH_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.VH_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.VH_MC20e.r1_tree"
    GRID_NAME="VH_MC"

  elif [[ $INPUT_SAMPLE = "diboson" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.diboson_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.diboson_MC20d.r2_tree,user.jedebevc.SeeSawNominal.v1.diboson_MC20e.r1_tree"
    GRID_NAME="diboson_MC"

  # elif [[ $INPUT_SAMPLE = "multiboson" ]]; then
  #   GRID_INPUT="user.jedebevc.SeeSawNominal.v1.multiboson_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.multiboson_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.multiboson_MC20e.r1_tree"
  #   GRID_NAME="multiboson_MC"

  elif [[ $INPUT_SAMPLE = "dijet" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.dijet_MC20a.r1_tree,user.jedebevc.SeeSawNominal.v1.dijet_MC20d.r1_tree,user.jedebevc.SeeSawNominal.v1.dijet_MC20e.r1_tree"
    GRID_NAME="dijet_MC"

  elif [[ $INPUT_SAMPLE = "data" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawNominal.v1.Data_15.r1_tree,user.jedebevc.SeeSawNominal.v1.Data_16.r1_tree,user.jedebevc.SeeSawNominal.v1.Data_17.r1_tree,user.jedebevc.SeeSawNominal.v1.Data_18.r1_tree"
    GRID_NAME="data"
    INPUT_META_FIND="-iname data.root"
  fi

  export GRID_INPUT
  export GRID_INPUT_METADATA
  export GRID_NAME
  export INPUT_META_FIND

elif [[ "$ANALYSIS_PRODUCTION_VERSION" = "SeeSawFakes.v1" ]]; then

  GRID_INPUT_METADATA="user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.metadata"

  if [[ $INPUT_SAMPLE = "Wjets" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.Wjets_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.Wjets_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.Wjets_MC20e.r1_tree"
    GRID_NAME="Wjets_MC"

  elif [[ $INPUT_SAMPLE = "Zjets_heavy" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.Zjets_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.Zjets_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.Zjets_MC20e.r1_tree"
    GRID_NAME="Zjets_MC"

  # elif [[ $INPUT_SAMPLE = "Zjets_light" ]]; then
  #   GRID_INPUT="user.jedebevc.SeeSawFakes.v1.Zjets_light_Sherpa2211_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.Zjets_light_Sherpa2211_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.Zjets_light_Sherpa2211_MC20e.r1_tree"
  #   GRID_NAME="Zjets_light_Sherpa2211_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_inclusive" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.ttbar_inclusive_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.ttbar_inclusive_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.ttbar_inclusive_MC20e.r1_tree"
    GRID_NAME="ttbar_inclusive_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_HT" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.ttbar_inclusive_sliced_HT_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.ttbar_inclusive_sliced_HT_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.ttbar_inclusive_sliced_HT_MC20e.r1_tree"
    GRID_NAME="ttbar_inclusive_sliced_HT_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_MET" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.ttbar_inclusive_sliced_MET_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.ttbar_inclusive_sliced_MET_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.ttbar_inclusive_sliced_MET_MC20e.r1_tree"
    GRID_NAME="ttbar_inclusive_sliced_MET_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_dilepton" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.ttbar_dilepton_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.ttbar_dilepton_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.ttbar_dilepton_MC20e.r1_tree"
    GRID_NAME="ttbar_dilepton_MC"

  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.singletop_inclusive_Wt_DR_dyn_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.singletop_inclusive_Wt_DR_dyn_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.singletop_inclusive_Wt_DR_dyn_MC20e.r1_tree"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_MC"

  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DS_dyn" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.singletop_inclusive_Wt_DS_dyn_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.singletop_inclusive_Wt_DS_dyn_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.singletop_inclusive_Wt_DS_dyn_MC20e.r1_tree"
    GRID_NAME="singletop_inclusive_Wt_DS_dyn_MC"

  elif [[ $INPUT_SAMPLE = "singletop_inclusive_noWt" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.singletop_inclusive_noWt_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.singletop_inclusive_noWt_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.singletop_inclusive_noWt_MC20e.r1_tree"
    GRID_NAME="singletop_inclusive_noWt_MC"

  elif [[ $INPUT_SAMPLE = "singletop_dilepton_Wt_DR_dyn" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.singletop_dilepton_Wt_DR_dyn_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.singletop_dilepton_Wt_DR_dyn_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.singletop_dilepton_Wt_DR_dyn_MC20e.r1_tree"
    GRID_NAME="singletop_dilepton_Wt_DR_dyn_MC"

  # elif [[ $INPUT_SAMPLE = "singletop_dilepton_Wt_DS_dyn" ]]; then
  #   GRID_INPUT="user.jedebevc.SeeSawFakes.v1.singletop_dilepton_Wt_DS_dyn_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.singletop_dilepton_Wt_DS_dyn_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.singletop_dilepton_Wt_DS_dyn_MC20e.r1_tree"
  #   GRID_NAME="singletop_dilepton_Wt_DS_dyn_MC"

  elif [[ $INPUT_SAMPLE = "raretop" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.raretop_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.raretop_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.raretop_MC20e.r1_tree"
    GRID_NAME="raretop_MC"

  elif [[ $INPUT_SAMPLE = "ttX" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.ttX_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.ttX_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.ttX_MC20e.r1_tree"
    GRID_NAME="ttX_MC"

  elif [[ $INPUT_SAMPLE = "ttH" || $INPUT_SAMPLE = "ttH_inclusive" ]]; then
    GRID_INPUT="user.tadej.SeeSawFakes.v1.ttH_MC20a.r3_tree,user.tadej.SeeSawFakes.v1.ttH_MC20d.r3_tree,user.tadej.SeeSawFakes.v1.ttH_MC20e.r3_tree"
    GRID_NAME="ttH_MC"

  elif [[ $INPUT_SAMPLE = "VH" || $INPUT_SAMPLE = "VH_inclusive" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.VH_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.VH_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.VH_MC20e.r1_tree"
    GRID_NAME="VH_MC"

  elif [[ $INPUT_SAMPLE = "diboson" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.diboson_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.diboson_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.diboson_MC20e.r1_tree"
    GRID_NAME="diboson_MC"

  # elif [[ $INPUT_SAMPLE = "multiboson" ]]; then
  #   GRID_INPUT="user.jedebevc.SeeSawFakes.v1.multiboson_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.multiboson_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.multiboson_MC20e.r1_tree"
  #   GRID_NAME="multiboson_MC"

  elif [[ $INPUT_SAMPLE = "dijet" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.dijet_MC20a.r1_tree,user.jedebevc.SeeSawFakes.v1.dijet_MC20d.r1_tree,user.jedebevc.SeeSawFakes.v1.dijet_MC20e.r1_tree"
    GRID_NAME="dijet_MC"

  elif [[ $INPUT_SAMPLE = "data" ]]; then
    GRID_INPUT="user.jedebevc.SeeSawFakes.v1.Data_15.r1_tree,user.jedebevc.SeeSawFakes.v1.Data_16.r1_tree,user.jedebevc.SeeSawFakes.v1.Data_17.r1_tree,user.jedebevc.SeeSawFakes.v1.Data_18.r1_tree"
    GRID_NAME="data"
    INPUT_META_FIND="-iname data.root"
  fi

  export GRID_INPUT
  export GRID_INPUT_METADATA
  export GRID_NAME
  export INPUT_META_FIND
fi
