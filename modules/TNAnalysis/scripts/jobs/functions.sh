#
# Common jobs functions
#

function job_welcome()
{
  # shellcheck disable=SC2154
  echo "${color_blue}TNAnalysis${color_reset_all}"

  if [[ -n ${TASK_DESCRIPTION+x} ]]; then
    log_info "$TASK_DESCRIPTION for analysis '$ANALYSIS_NAME'"
  else
    log_info "Running $CMD_SCRIPT for analysis '$ANALYSIS_NAME'"
  fi
  echo
}

function job_start_message()
{
  log_info "Running for job configuration '$1'"
}

function job_start_input_message()
{
  log_info "Processing input '$1'"
}

function job_config() {
  local truth=1
  if [[ $OPT_input_truth -eq 0 ]] && [[ "$CMD_SCRIPT" == "postprocess_theory" ]]; then
    truth="0"
  fi

  eval "$("$TNANALYSIS_PYTHON" "$SCRIPTS_DIR/python/shell_job.py" "$1" "$truth" | tail -n +2)"
}

function job_list() {
  local jobs="$*"
  if [[ "$jobs" == "all" ]]; then
    # shellcheck disable=SC2154
    jobs=$GLOB_all_jobs
  fi

  local list=""
  local j
  for j in $jobs; do
    # shellcheck disable=SC2076,SC2154
    if [[ " $GLOB_wildcard_jobs " =~ " $j " ]]; then
      local wildcard w
      wildcard=$(find "$TNANALYSIS/python/$ANALYSIS_NAME" -path "$TNANALYSIS/python/$ANALYSIS_NAME/todo" -prune -o -name "${j}_*.py" -print | sort)
      for w in $wildcard; do
        w=${w##*/}
        w="${w%.*}"
        list="$list $w"
      done
    else
      list="$list $j"
    fi
  done
  jobs=$list

  for j in $jobs; do
    if [[ ! -f $(find "$TNANALYSIS/python/$ANALYSIS_NAME" -name "$j.py") ]]; then
      log_error "Job '$j' does not exist for the analysis '$ANALYSIS_NAME'"
      exit 5
    fi
  done

  export VAR_jobs=$jobs
}

function job_info()
{
  # TODO
  local full out

  full=$(find "$TNANALYSIS/python/$ANALYSIS_NAME" -name "$1.py")
  full=${full//$TNANALYSIS\/python\//}
  full=${full//\.py/}
  out=${full//$ANALYSIS_NAME\//}

  if [[ ! -f "$TNANALYSIS/python/$full.py" ]]; then
    log_error "Job '$1' does not exist for the analysis '$ANALYSIS_NAME'"
    exit 5
  fi

  INPUT_BASE="$ANALYSIS_NTUPLES_DIR"
  if [[ $OPT_input_truth -eq 1 ]]; then
    INPUT_PATH="$INPUT_BASE/truth"
  else
    INPUT_PATH="$INPUT_BASE"
  fi

  OUTPUT_BASE="$ANALYSIS_CURRENT_DIR/$out"
  if [[ $OPT_input_truth -eq 1 ]]; then
    if [[ $OPT_task_ttbar_reweighting -eq 1 ]]; then
      OUTPUT_HIST="$OUTPUT_BASE/truth_ttbar_rew"
      OUTPUT_TRUTH="$OUTPUT_BASE/truth_ttbar_rew"
    else
      OUTPUT_HIST="$OUTPUT_BASE/truth"
      OUTPUT_TRUTH="$OUTPUT_BASE/truth"
    fi
  else
    OUTPUT_HIST="$OUTPUT_BASE/hist"
    if [[ $OPT_task_ttbar_reweighting -eq 1 ]]; then
      OUTPUT_TRUTH="$OUTPUT_BASE/truth_ttbar_rew"
    else
      OUTPUT_TRUTH="$OUTPUT_BASE/truth"
    fi
  fi
  OUTPUT_JOBS="$OUTPUT_BASE/jobs"
  OUTPUT_PLOTS="$OUTPUT_BASE/plots"
  OUTPUT_UNFOLDING="$OUTPUT_BASE/plots/unfolding"
  OUTPUT_SYSTEMATICS="$OUTPUT_BASE/plots/systematics"
  OUTPUT_LATEX="$OUTPUT_BASE/latex"
  OUTPUT_TEST="$OUTPUT_BASE/test"

  if [[ -n ${ANALYSIS_TEMP_OUTPUT_DIR+x} ]]; then
    if [[ ! -d "$ANALYSIS_TEMP_OUTPUT_DIR/$1" ]]; then
      mkdir -p "$ANALYSIS_TEMP_OUTPUT_DIR/$1"
    fi
    if [[ "$ANALYSIS_ENVIRONMENT" != "lxplus"* ]]; then
      OUTPUT_JOBS_DOWNLOAD="$ANALYSIS_TEMP_OUTPUT_DIR/$1"
    else
      OUTPUT_JOBS_DOWNLOAD="$OUTPUT_JOBS/download"
    fi
  else
    OUTPUT_JOBS_DOWNLOAD="$OUTPUT_JOBS/download"
  fi
}

function job_validate()
{
  if [[ ! $JOB_fakes -eq 1 ]]; then
    JOB_fakes=0
  fi

  if [[ ! $TASK_INPUT_REQUIRED -eq 0 ]]; then
    if [[ -z ${SAMPLES_MC+x} ]]; then
      log_error "MC input types (MC) are not defined"
      exit 11
    fi

    local all="$SAMPLES_MC $SAMPLES_THEORY $SAMPLES_SIGNAL data mc theory signal recast100 all full"

    # shellcheck disable=SC2154
    if [[ ! " ${all[*]} " =~ ${OPT_input_sample} ]]; then
      log_error "Specified input sample type '$OPT_input_sample' is not defined"
      exit 12
    fi

    if [[ $OPT_systematics = "StressTest" ]]; then
      if [[ -n ${INPUT_STRESS+x} && "$INPUT_STRESS" != "" && ! -f "$INPUT_STRESS" ]]; then
        log_error "Stress test info (INPUT_STRESS) does not exist"
        exit 13
      fi
    fi

    if [[ $OPT_systematics = "HeavyFlavour" ]]; then
      if [[ -n ${INPUT_TTBAR_HF+x} && "$INPUT_TTBAR_HF" != "" && ! -f "$INPUT_TTBAR_HF" ]]; then
        log_error "Heavy flavour info (INPUT_TTBAR_HF) does not exist"
        exit 13
      fi
    fi

    if [[ $JOB_fakes -eq 1 ]] && [[ ! $OPT_input_truth -eq 1 ]]; then
      if [[ -n ${INPUT_FAKEINFO+x} && "$INPUT_FAKEINFO" != "" && ! -f "$INPUT_FAKEINFO" ]]; then
        log_error "Fake factor info (INPUT_FAKEINFO) does not exist"
        exit 14
      fi
    fi

    if [[ $TASK_SYSTEMATICS_REQUIRED -eq 1 ]]; then
      job_validate_sys
    fi
  fi
}

function job_validate_sys()
{
  if [[ "$OPT_systematics" == "" ]] || [[ "$OPT_systematics" == "nominal" ]] || [[ "$OPT_systematics" == "Nominal" ]]; then
    OPT_systematics="Nominal"
  elif [[ "$OPT_systematics" == "detector" ]] || [[ "$OPT_systematics" == "Detector" ]]; then
    OPT_systematics="detector"
  elif [[ "$OPT_systematics" == "detector_JESJER" ]] || [[ "$OPT_systematics" == "Detector_JESJER" ]]; then
    OPT_systematics="detector_JESJER"
  elif [[ "$OPT_systematics" == "detector_noJESJER" ]] || [[ "$OPT_systematics" == "Detector_noJESJER" ]]; then
    OPT_systematics="detector_noJESJER"
  elif [[ "$OPT_systematics" == "jescalib" ]] || [[ "$OPT_systematics" == "jescalibration" ]] || [[ "$OPT_systematics" == "JESCalibration" ]]; then
    OPT_systematics="JESCalibration"
  elif [[ "$OPT_systematics" == "jercalib" ]] || [[ "$OPT_systematics" == "jercalibration" ]] || [[ "$OPT_systematics" == "JERCalibration" ]]; then
    OPT_systematics="JERCalibration"
  elif [[ "$OPT_systematics" == "jeteff" ]] || [[ "$OPT_systematics" == "jetefficiency" ]] || [[ "$OPT_systematics" == "JetEfficiency" ]]; then
    OPT_systematics="JetEfficiency"
  elif [[ "$OPT_systematics" == "ftageff" ]] || [[ "$OPT_systematics" == "ftagefficiency" ]] || [[ "$OPT_systematics" == "FTagEfficiency" ]]; then
    OPT_systematics="FTagEfficiency"
  elif [[ "$OPT_systematics" == "egcalib" ]] || [[ "$OPT_systematics" == "egammacalibration" ]] || [[ "$OPT_systematics" == "EgammaCalibration" ]]; then
    OPT_systematics="EgammaCalibration"
  elif [[ "$OPT_systematics" == "eleff" ]] || [[ "$OPT_systematics" == "electronefficiency" ]] || [[ "$OPT_systematics" == "ElectronEfficiency" ]]; then
    OPT_systematics="ElectronEfficiency"
  elif [[ "$OPT_systematics" == "mucalib" ]] || [[ "$OPT_systematics" == "muoncalibration" ]] || [[ "$OPT_systematics" == "MuonCalibration" ]]; then
    OPT_systematics="MuonCalibration"
  elif [[ "$OPT_systematics" == "mueff" ]] || [[ "$OPT_systematics" == "muonefficiency" ]] || [[ "$OPT_systematics" == "MuonEfficiency" ]]; then
    OPT_systematics="MuonEfficiency"
  elif [[ "$OPT_systematics" == "met" ]] || [[ "$OPT_systematics" == "MET" ]]; then
    OPT_systematics="MET"
  elif [[ "$OPT_systematics" == "pileup" ]] || [[ "$OPT_systematics" == "PileUp" ]] || [[ "$OPT_systematics" == "prw" ]] || [[ "$OPT_systematics" == "PRW" ]]; then
    OPT_systematics="PileUp"
  elif [[ "$OPT_systematics" == "fakes" ]] || [[ "$OPT_systematics" == "fakefactors" ]] || [[ "$OPT_systematics" == "FakeFactors" ]]; then
    OPT_systematics="FakeFactors"
  elif [[ "$OPT_systematics" == "theory" ]] || [[ "$OPT_systematics" == "Theory" ]]; then
    OPT_systematics="Theory"
  elif [[ "$OPT_systematics" == "hf" ]] || [[ "$OPT_systematics" == "HeavyFlavour" ]]; then
    OPT_systematics="HeavyFlavour"
  elif [[ "$OPT_systematics" == "wmass" ]] || [[ "$OPT_systematics" == "wmassvar" ]] || [[ "$OPT_systematics" == "WmassVar" ]] || [[ "$OPT_systematics" == "WMassVar" ]]; then
    OPT_systematics="WMassVar"
  elif [[ "$OPT_systematics" == "stress" ]] || [[ "$OPT_systematics" == "StressTest" ]]; then
    OPT_systematics="StressTest"
  else
    log_error "Systematics type '$OPT_systematics' does not exist"
    exit 18
  fi
}

function job_prepare()
{
  if [[ ! -d "$INPUT_PATH/counts" ]]; then
    mkdir -p "$INPUT_PATH/counts"
  fi

  if [[ ! -d "$OUTPUT_HIST" ]]; then
    mkdir -p "$OUTPUT_HIST"
  fi

  if [[ ! -d "$OUTPUT_TRUTH" ]]; then
    mkdir -p "$OUTPUT_TRUTH"
  fi

  if [[ ! -d "$OUTPUT_JOBS/definitions" ]]; then
    mkdir -p "$OUTPUT_JOBS/definitions"
  fi

  if [[ ! -d "$OUTPUT_JOBS/download" ]]; then
    mkdir -p "$OUTPUT_JOBS/download"
  fi

  if [[ ! -d "$OUTPUT_PLOTS" ]]; then
    mkdir -p "$OUTPUT_PLOTS"
  fi

  if [[ ! -d "$OUTPUT_LATEX" ]]; then
    mkdir -p "$OUTPUT_LATEX"
  fi

  if [[ ! -d "$OUTPUT_TEST" ]]; then
    mkdir -p "$OUTPUT_TEST"
  fi
}

function job_cleanup() {
  if [[ ! $(find "$OUTPUT_JOBS/definitions/" -mindepth 1 -maxdepth 1 | wc -l) -eq 0 ]]; then
    for d in "$OUTPUT_JOBS/definitions"/*; do
      rm -r "$d"
    done
  fi
  if [[ ! -d "$OUTPUT_JOBS_DOWNLOAD" ]]; then
    return
  fi

  if [[ $(find "$OUTPUT_JOBS_DOWNLOAD/" -mindepth 1 -maxdepth 1 | wc -l) -gt 0 ]]; then
    for d in "$OUTPUT_JOBS_DOWNLOAD/TN_${ANALYSIS_NAME}_${1}"*; do
      if [[ -d "$d" ]]; then
        rm -rf "$d"
      fi
      if [[ -f "$d" ]]; then
        rm -f "$d"
      fi
    done
  fi
  if [[ -f "$OUTPUT_JOBS_DOWNLOAD/TNAnalysis.tar.gz" ]]; then
    rm "$OUTPUT_JOBS_DOWNLOAD/TNAnalysis.tar.gz"
  fi
  if [[ -d "$OUTPUT_JOBS_DOWNLOAD/code" ]]; then
    rm -r "$OUTPUT_JOBS_DOWNLOAD/code"
  fi

  if [[ -f "$OUTPUT_JOBS_DOWNLOAD/$ANALYSIS_X509_USER_PROXY" ]]; then
    rm "$OUTPUT_JOBS_DOWNLOAD/$ANALYSIS_X509_USER_PROXY"
  fi

  if [[ -n ${ANALYSIS_TEMP_OUTPUT_DIR+x} ]]; then
    if [[ -d "$ANALYSIS_TEMP_OUTPUT_DIR/${1}" ]]; then
      rm -r "$ANALYSIS_TEMP_OUTPUT_DIR/${1:?}"
    fi
  fi
}

function job_execute_all()
{
  local failed=""

  local j
  for j in "$@"; do
    job_start_message "$j"

    job_info "$j"
    job_config "$j"

    if [[ ! $TASK_INPUT_REQUIRED -eq 0 ]]; then
      generate_inputs_list

      local input
      for input in $VAR_inputs_list; do
        job_start_input_message "$input"

        load_inputs "$input"

        if ! task_command "$j"; then
          failed="$failed $j+$input"
        fi

        echo
      done
    else
      if ! task_command "$j"; then
        failed="$failed $j"
      fi

      echo
    fi
  done

  if [[ ${failed} = "" ]]; then
    log_success "All jobs done successfully"
    exit 0
  else
    log_failure "Failed:" "$failed"
    exit 20
  fi
}

function job_representative_metadata()
{
  local file_path file_type
  file_path="$ANALYSIS_SYSTEMATICS_METADATA"
  if [[ $ANALYSIS_DIRECT_IO -eq 1 ]]; then
    file_type=$(file "$file_path" | cut -d' ' -f2)
    if [[ "$file_type" == "ASCII" ]]; then
      file_path=$(cat "$file_path")
    fi
  fi
  VAR_representative_metadata="$file_path"
}

function generate_sys_list()
{
  if [[ "$OPT_systematics" == "detector" ]]; then
    VAR_sys_list="JESCalibration JERCalibration JetEfficiency FTagEfficiency EgammaCalibration ElectronEfficiency MuonCalibration MuonEfficiency MET PileUp"
  elif [[ "$OPT_systematics" == "detector_JESJER" ]]; then
    VAR_sys_list="JESCalibration JERCalibration"
  elif [[ "$OPT_systematics" == "detector_noJESJER" ]]; then
    VAR_sys_list="JetEfficiency FTagEfficiency EgammaCalibration ElectronEfficiency MuonCalibration MuonEfficiency MET PileUp"
  else
    VAR_sys_list="$OPT_systematics"
  fi
}

function generate_inputs_list()
{
  local input=$OPT_input_sample
  if [[ $OPT_input_sample = "all" ]] || [[ $OPT_input_sample = "full" ]] || [[ $OPT_input_sample = "mc" ]] || [[ $OPT_input_sample = "theory" ]] || [[ $OPT_input_sample = "signal" ]]; then
    if [[ $OPT_input_sample = "all" ]]; then
      # shellcheck disable=SC2154
      if [[ "$OPT_systematics" == "Theory" ]]; then
        VAR_inputs_list="$SAMPLES_MC_THEORY"
      elif [[ "$OPT_systematics" == "StressTest" || "$OPT_systematics" == "HeavyFlavour" ]]; then
        VAR_inputs_list="$SAMPLES_UNFOLDING_MC"
      elif [[ $TASK_NO_DATA -eq 1 ]] || [[ $JOB_no_data -eq 1 ]]; then
        VAR_inputs_list="$SAMPLES_MC $SAMPLES_SIGNAL"
      else
        VAR_inputs_list="$SAMPLES_MC data $SAMPLES_SIGNAL"
      fi
    elif [[ $OPT_input_sample = "mc" ]]; then
      VAR_inputs_list="$SAMPLES_MC"
    elif [[ $OPT_input_sample = "theory" ]]; then
      VAR_inputs_list="$SAMPLES_THEORY"
    elif [[ $OPT_input_sample = "signal" ]]; then
      VAR_inputs_list="$SAMPLES_SIGNAL"
    elif [[ $OPT_input_sample = "full" ]]; then
      VAR_inputs_list="$SAMPLES_MC $SAMPLES_THEORY $SAMPLES_SIGNAL data"
    fi
  else
    VAR_inputs_list="$OPT_input_sample"
  fi

  # make sure the list has no duplicates
  local input_list
  read -r -a input_list <<< "$VAR_inputs_list"
  VAR_inputs_list="$(printf "%s\n" "${input_list[@]}" | sort -u | xargs)"
}

function generate_full_inputs_list()
{
  generate_sys_list
  generate_inputs_list

  VAR_full_inputs_list=""

  local input sys
  for sys in $VAR_sys_list; do
    for input in $VAR_inputs_list; do
      if [[ "$input" = "data" ]] && [[ "$sys" != "Nominal" ]] && [[ "$sys" != "FakeFactors" ]]; then
        continue
      fi
      # shellcheck disable=SC2154
      if [[ $JOB_signal_systematics -eq 0 ]] && [[ "$input" == "sig"* ]] && [[ "$sys" != "Nominal" ]]; then
        continue
      fi

      VAR_full_inputs_list="$VAR_full_inputs_list ${input}.${sys}"
    done
  done
}
