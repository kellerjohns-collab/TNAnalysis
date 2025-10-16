GRID_INPUT=""
GRID_INPUT_METADATA=""
GRID_NAME=""

if [[ "$ANALYSIS_PRODUCTION_VERSION" = "SeeSawNominal.v1" ]]; then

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
    GRID_INPUT="user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttbar_inclusive_MC20a.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttbar_inclusive_MC20d.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttbar_inclusive_MC20e.r3_tree"
    GRID_NAME="ttbar_inclusive_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_HT" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttbar_inclusive_sliced_HT_MC20a.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttbar_inclusive_sliced_HT_MC20d.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttbar_inclusive_sliced_HT_MC20e.r3_tree"
    GRID_NAME="ttbar_inclusive_sliced_HT_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_MET" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttbar_inclusive_sliced_MET_MC20a.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttbar_inclusive_sliced_MET_MC20d.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttbar_inclusive_sliced_MET_MC20e.r3_tree"
    GRID_NAME="ttbar_inclusive_sliced_MET_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_dilepton" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttbar_dilepton_MC20a.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttbar_dilepton_MC20d.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttbar_dilepton_MC20e.r3_tree"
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
    GRID_INPUT="user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttX_MC20a.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttX_MC20d.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttX_MC20e.r3_tree"
    GRID_NAME="ttX_MC"

  elif [[ $INPUT_SAMPLE = "ttH" || $INPUT_SAMPLE = "ttH_inclusive" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttH_MC20a.r5_tree,user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttH_MC20d.r5_tree,user.tadej.EnhancedCPToolkit.SeeSawNominal.v1.ttH_MC20e.r5_tree"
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
    GRID_INPUT="user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttbar_inclusive_MC20a.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttbar_inclusive_MC20d.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttbar_inclusive_MC20e.r3_tree"
    GRID_NAME="ttbar_inclusive_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_HT" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttbar_inclusive_sliced_HT_MC20a.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttbar_inclusive_sliced_HT_MC20d.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttbar_inclusive_sliced_HT_MC20e.r3_tree"
    GRID_NAME="ttbar_inclusive_sliced_HT_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_inclusive_sliced_MET" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttbar_inclusive_sliced_MET_MC20a.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttbar_inclusive_sliced_MET_MC20d.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttbar_inclusive_sliced_MET_MC20e.r3_tree"
    GRID_NAME="ttbar_inclusive_sliced_MET_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_dilepton" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttbar_dilepton_MC20a.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttbar_dilepton_MC20d.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttbar_dilepton_MC20e.r3_tree"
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
    GRID_INPUT="user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttX_MC20a.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttX_MC20d.r3_tree,user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttX_MC20e.r3_tree"
    GRID_NAME="ttX_MC"

  elif [[ $INPUT_SAMPLE = "ttH" || $INPUT_SAMPLE = "ttH_inclusive" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttH_MC20a.r5_tree,user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttH_MC20d.r5_tree,user.tadej.EnhancedCPToolkit.SeeSawFakes.v1.ttH_MC20e.r5_tree"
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
elif [[ "$ANALYSIS_PRODUCTION_VERSION" = "Multijet.v1" ]]; then

  GRID_INPUT_METADATA="user.tadej.EnhancedCPToolkit.Multijet.v1.metadata"

  if [[ $INPUT_SAMPLE = "Wjets_allhad" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.Wjets_allhad_MC20a.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.Wjets_allhad_MC20d.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.Wjets_allhad_MC20e.r1_tree"
    GRID_NAME="Wjets_allhad_MC"

  elif [[ $INPUT_SAMPLE = "Zjets_allhad" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.Zjets_allhad_MC20a.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.Zjets_allhad_MC20d.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.Zjets_allhad_MC20e.r1_tree"
    GRID_NAME="Zjets_allhad_MC"

  elif [[ $INPUT_SAMPLE = "Zjets_bb" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.Zjets_bb_MC20a.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.Zjets_bb_MC20d.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.Zjets_bb_MC20e.r1_tree"
    GRID_NAME="Zjets_bb_MC"

  elif [[ $INPUT_SAMPLE = "ttbar_inclusive" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.ttbar_inclusive_MC20a.r3_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.ttbar_inclusive_MC20d.r3_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.ttbar_inclusive_MC20e.r3_tree"
    GRID_NAME="ttbar_inclusive_MC"

  elif [[ $INPUT_SAMPLE = "singletop_inclusive_Wt_DR_dyn" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.singletop_inclusive_Wt_DR_dyn_MC20a.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.singletop_inclusive_Wt_DR_dyn_MC20d.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.singletop_inclusive_Wt_DR_dyn_MC20e.r1_tree"
    GRID_NAME="singletop_inclusive_Wt_DR_dyn_MC"

  elif [[ $INPUT_SAMPLE = "singletop_inclusive_noWt" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.singletop_inclusive_noWt_MC20a.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.singletop_inclusive_noWt_MC20d.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.singletop_inclusive_noWt_MC20e.r1_tree"
    GRID_NAME="singletop_inclusive_noWt_MC"

  elif [[ $INPUT_SAMPLE = "raretop" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.raretop_MC20a.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.raretop_MC20d.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.raretop_MC20e.r1_tree"
    GRID_NAME="raretop_MC"

  elif [[ $INPUT_SAMPLE = "ttX" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.ttX_MC20a.r3_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.ttX_MC20d.r3_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.ttX_MC20e.r3_tree"
    GRID_NAME="ttX_MC"

  elif [[ $INPUT_SAMPLE = "ttH" || $INPUT_SAMPLE = "ttH_inclusive" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.ttH_MC20a.r5_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.ttH_MC20d.r5_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.ttH_MC20e.r5_tree"
    GRID_NAME="ttH_MC"

  elif [[ $INPUT_SAMPLE = "VH" || $INPUT_SAMPLE = "VH_inclusive" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.VH_MC20a.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.VH_MC20d.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.VH_MC20e.r1_tree"
    GRID_NAME="VH_MC"

  elif [[ $INPUT_SAMPLE = "diboson" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.diboson_MC20a.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.diboson_MC20d.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.diboson_MC20e.r1_tree"
    GRID_NAME="diboson_MC"

  elif [[ $INPUT_SAMPLE = "dijet" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.dijet_MC20a.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.dijet_MC20d.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.dijet_MC20e.r1_tree"
    GRID_NAME="dijet_MC"

  elif [[ $INPUT_SAMPLE = "dijet_bb" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.dijet_bb_MC20a.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.dijet_bb_MC20d.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.dijet_bb_MC20e.r1_tree"
    GRID_NAME="dijet_bb_MC"

  elif [[ $INPUT_SAMPLE = "data" ]]; then
    GRID_INPUT="user.tadej.EnhancedCPToolkit.Multijet.v1.Data_15.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.Data_16.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.Data_17.r1_tree,user.tadej.EnhancedCPToolkit.Multijet.v1.Data_18.r1_tree"
    GRID_NAME="data"
    INPUT_META_FIND="-iname data.root"
  fi
fi
