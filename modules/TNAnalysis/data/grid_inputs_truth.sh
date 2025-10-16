GRID_INPUT=""
GRID_INPUT_METADATA=""
GRID_NAME=""

if [[ "$ANALYSIS_PRODUCTION_VERSION" = "WbWbSys.v5" ]]; then
  GRID_INPUT_METADATA="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.metadata"
  if [[ $INPUT_SAMPLE = "ttbar_inclusive" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_MC16a.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_MC16d.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_MC16e.r1_truth.root"
    GRID_NAME="ttbar_inclusive_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_HT" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_sliced_HT_MC16a.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_sliced_HT_MC16d.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_sliced_HT_MC16e.r1_truth.root"
    GRID_NAME="ttbar_inclusive_sliced_HT_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_MET" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_sliced_MET_MC16a.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_sliced_MET_MC16d.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.ttbar_inclusive_sliced_MET_MC16e.r1_truth.root"
    GRID_NAME="ttbar_inclusive_sliced_MET_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_fast" || $INPUT_SAMPLE = "ttbar_enhanced_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_fast_MC16a_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_fast_MC16d_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_fast_MC16e_fast.r1_truth.root"
    GRID_NAME="ttbar_inclusive_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_hdamp_fast" || $INPUT_SAMPLE = "ttbar_enhanced_hdamp_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_hdamp_fast_MC16a_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_hdamp_fast_MC16d_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_hdamp_fast_MC16e_fast.r1_truth.root"
    GRID_NAME="ttbar_inclusive_hdamp_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_pThard_fast" || $INPUT_SAMPLE = "ttbar_enhanced_pThard_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_pThard_fast_MC16a_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_pThard_fast_MC16d_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_pThard_fast_MC16e_fast.r10_truth.root"
    GRID_NAME="ttbar_inclusive_pThard_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_madspin_fast" || $INPUT_SAMPLE = "ttbar_enhanced_madspin_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_madspin_fast_MC16a_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_madspin_fast_MC16d_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_madspin_fast_MC16e_fast.r10_truth.root"
    GRID_NAME="ttbar_inclusive_madspin_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_Trec_fast" || $INPUT_SAMPLE = "ttbar_enhanced_Trec_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_Trec_fast_MC16a_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_Trec_fast_MC16d_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_Trec_fast_MC16e_fast.r1_truth.root"
    GRID_NAME="ttbar_inclusive_Trec_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_aMcAtNlo_fast" || $INPUT_SAMPLE = "ttbar_enhanced_aMcAtNlo_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_aMcAtNlo_fast_MC16a_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_aMcAtNlo_fast_MC16d_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_aMcAtNlo_fast_MC16e_fast.r1_truth.root"
    GRID_NAME="ttbar_inclusive_aMcAtNlo_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_Herwig71_fast" || $INPUT_SAMPLE = "ttbar_enhanced_Herwig71_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_Herwig71_fast_MC16a_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_Herwig71_fast_MC16d_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_Herwig71_fast_MC16e_fast.r1_truth.root"
    GRID_NAME="ttbar_inclusive_Herwig71_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_mtop169_fast" || $INPUT_SAMPLE = "ttbar_enhanced_mtop169_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop169_fast_MC16a_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop169_fast_MC16d_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop169_fast_MC16e_fast.r1_truth.root"
    GRID_NAME="ttbar_inclusive_mtop169_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_mtop172_fast" || $INPUT_SAMPLE = "ttbar_enhanced_mtop172_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop172_fast_MC16a_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop172_fast_MC16d_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop172_fast_MC16e_fast.r1_truth.root"
    GRID_NAME="ttbar_inclusive_mtop172_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_mtop173_fast" || $INPUT_SAMPLE = "ttbar_enhanced_mtop173_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop173_fast_MC16a_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop173_fast_MC16d_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop173_fast_MC16e_fast.r1_truth.root"
    GRID_NAME="ttbar_inclusive_mtop173_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_mtop176_fast" || $INPUT_SAMPLE = "ttbar_enhanced_mtop176_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop176_fast_MC16a_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop176_fast_MC16d_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_mtop176_fast_MC16e_fast.r1_truth.root"
    GRID_NAME="ttbar_inclusive_mtop176_fast_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_MiNNLO_stable" || $INPUT_SAMPLE = "ttbar_enhanced_MiNNLO_stable" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_MiNNLO_stable_MC16a.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_MiNNLO_stable_MC16d.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.ttbar_inclusive_MiNNLO_stable_MC16e.r1_truth.root"
    GRID_NAME="ttbar_inclusive_MiNNLO_stable_MC"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_MiNNLO_test" || $INPUT_SAMPLE = "ttbar_enhanced_MiNNLO_test" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheoryTruth.ttbar_inclusive_MiNNLO_TRUTH.r1_truth.root"
    GRID_NAME="ttbar_inclusive_MiNNLO_TRUTH"
  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_MiNNLO_test_alt" || $INPUT_SAMPLE = "ttbar_enhanced_MiNNLO_test_alt" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheoryTruth.ttbar_inclusive_MiNNLO_alt_TRUTH.r1_truth.root"
    GRID_NAME="ttbar_inclusive_MiNNLO_alt_TRUTH"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DR_MC16a.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DR_MC16d.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DR_MC16e.r1_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DR_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DR_dyn_MC16a.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DR_dyn_MC16d.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DR_dyn_MC16e.r10_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DS" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DS_MC16a.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DS_MC16d.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DS_MC16e.r1_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DS_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DS_dyn" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DS_dyn_MC16a.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DS_dyn_MC16d.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbSys.singletop_inclusive_Wt_DS_dyn_MC16e.r1_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DS_dyn_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_fast_MC16a_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_fast_MC16d_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_fast_MC16e_fast.r1_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DR_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_fast_MC16a_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_fast_MC16d_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_fast_MC16e_fast.r10_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_hdamp_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_hdamp_fast_MC16a_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_hdamp_fast_MC16d_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_hdamp_fast_MC16e_fast.r10_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_hdamp_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_pThard_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_pThard_fast_MC16a_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_pThard_fast_MC16d_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_pThard_fast_MC16e_fast.r10_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_pThard_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_aMcAtNlo_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_aMcAtNlo_fast_MC16a_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_aMcAtNlo_fast_MC16d_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_aMcAtNlo_fast_MC16e_fast.r1_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DR_aMcAtNlo_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_Herwig71_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_Herwig71_fast_MC16a_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_Herwig71_fast_MC16d_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_Herwig71_fast_MC16e_fast.r1_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DR_Herwig71_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_Herwig72_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_Herwig72_fast_MC16a_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_Herwig72_fast_MC16d_fast.r1_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_Herwig72_fast_MC16e_fast.r1_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_Herwig72_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_mtop169_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop169_fast_MC16a_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop169_fast_MC16d_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop169_fast_MC16e_fast.r10_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_mtop169_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_mtop172_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop172_fast_MC16a_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop172_fast_MC16d_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop172_fast_MC16e_fast.r10_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_mtop172_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_mtop173_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop173_fast_MC16a_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop173_fast_MC16d_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop173_fast_MC16e_fast.r10_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_mtop173_fast_MC"
  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn_mtop176_fast" ]]; then
    GRID_INPUT="user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop176_fast_MC16a_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop176_fast_MC16d_fast.r10_truth.root,user.tadej.MultiLeptonAnalysis.v5.WbWbTheory.singletop_inclusive_Wt_DR_dyn_mtop176_fast_MC16e_fast.r10_truth.root"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_mtop176_fast_MC"
  fi

  export GRID_INPUT
  export GRID_INPUT_METADATA
  export GRID_NAME
fi
