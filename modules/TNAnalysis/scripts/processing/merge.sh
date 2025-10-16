function merge_outputs()
{
  generate_sys_list

  # make temp folder
  if [[ ! -d "$TNANALYSIS_TMPDIR" ]]; then
    mkdir "$TNANALYSIS_TMPDIR"
  fi

  local j
  for j in $VAR_processing_jobs; do
    job_info "$j"
    job_config "$j"

    for sys in $VAR_sys_list; do
      validate_output "$sys"
    done

    if [[ $failed ]]; then
      log_failure "Missing files summary"
      for f in "${failed[@]}"; do
        echo "$f" 1>&2
      done
      exit 5
    fi

    generate_full_inputs_list

    prll merge_output $VAR_full_inputs_list

    # TODO: dump yields
  done
}

function validate_output()
{
  local folder="$OUTPUT_JOBS/definitions"

  local f d all_f all_d
  if [[ "$OPT_processing_type" = "condor" ]]; then
    all_f=$(find "$folder" -mindepth 1 -maxdepth 1 -iname "TN_${ANALYSIS_NAME}_*" | sort)
  else
    all_f=$(find "$folder" -mindepth 1 -maxdepth 1 -iname "TN_${ANALYSIS_NAME}_*" -iname "*$1*" | sort)
  fi

  for f in $all_f; do
    f=${f//$folder\//}
    f=${f//\.xrsl/}
    f=${f//\.sbatch/}
    f=${f//\_All\.submit/}

    # echo "    $f"

    if [[ "$OPT_processing_type" = "condor" ]]; then
      all_d=$(find "$OUTPUT_JOBS_DOWNLOAD" -mindepth 1 -maxdepth 1 -type d -iname "${f}_${1}_*" | sort)
    elif [[ "$OPT_processing_type" = "act" ]]; then
      all_d="$OUTPUT_JOBS_DOWNLOAD/$f"
      if [[ ! -d "$all_d" ]]; then
        log_warning "$f has no output"
        failed+=("$f")
        continue
      fi
    else
      all_d=$(find "$OUTPUT_JOBS_DOWNLOAD" -mindepth 1 -maxdepth 1 -type d -iname "${f}" | sort)
    fi

    if [[ ! $all_d ]]; then
      log_warning "$f has no output"
      failed+=("$f")
      continue
    fi

    for d in $all_d; do
      local job_folder="$d"
      local job_id="${d//${OUTPUT_JOBS_DOWNLOAD}\//}"

      if [[ -d "$job_folder" ]]; then
        if [[ ! -f "$job_folder/hist.root" ]] || [[ ! -s "$job_folder/hist.root" ]]; then
          log_warning "$job_id has no output"
          failed+=("$job_id")
        fi
      else
        log_warning "$job_id has no output ('$job_folder' does not exist)"
        failed+=("$job_id")
      fi
    done
  done
}

function merge_output()
{
  local old=$IFS
  IFS='.'
  local arguments=($1)
  IFS=$old

  local input=${arguments[0]}
  local sys=${arguments[1]}
  echo "${arguments[2]}"
  if [[ ${#arguments[@]} -eq 3 ]]; then
    sys="${sys}.${arguments[2]}"
  fi
  if [[ "$sys" == "FakeFactors" ]] || [[ "$sys" == "Theory" ]] || [[ "$sys" == "HeavyFlavour" ]] || [[ "$sys" == "WMassVar" ]]; then
    sys="Nominal"
  fi
  local running_sys=${arguments[1]}
  if [[ ${#arguments[@]} -eq 3 ]]; then
    running_sys="${running_sys}.${arguments[2]}"
  fi
  local output_sys=$running_sys
  if [[ "$running_sys" == "Theory" ]]; then
    output_sys="TempTheory"
  fi

  local INPUT_FIND INPUT_META_FIND output_jobs
  load_inputs "$input"

  # Check if we have any output
  output_jobs=$(find "$OUTPUT_JOBS_DOWNLOAD" -mindepth 1 -maxdepth 1 \( -iname "TN_${ANALYSIS_NAME}_*${running_sys}_${input}_job_*" \) | sort)
  if [[ "$output_jobs" = "" ]]; then
    return
  fi

  # Merge
  local samples="$samples $OUTPUT_JOBS_DOWNLOAD/TN_${ANALYSIS_NAME}_*${running_sys}_${input}_job_*/hist.root"
  local out_file="$OUTPUT_HIST/$input.$output_sys.root"
  local nproc
  nproc=$(nproc)
  nproc=$(( nproc > 64 ? 64 : nproc ))
  hadd -j $nproc -d "$TNANALYSIS_TMPDIR" -f "$out_file" $samples

  tn_fix_cutflow "$OUTPUT_BASE/config.json" "$out_file"
}

function postprocess_theory_for_sample()
{
  local job=$1
  local input=$2
  local alternative=$3
  local crossSection=$4

  local samples_unfolding samples_theory samples_theory_alt samples_cross_section test_input
  read -ra samples_unfolding <<< "$SAMPLES_UNFOLDING"
  read -ra samples_theory <<< "$SAMPLES_MC_THEORY"
  read -ra samples_theory_alt <<< "$SAMPLES_THEORY"
  samples_theory+=("${samples_theory_alt[@]}")
  read -ra samples_cross_section <<< "$SAMPLES_MC_CROSSSECTION"
  test_input="\<$input\>"

  if [[ $TASK_INPUT_REQUIRED -eq 0 ]]; then
    local INPUT_FIND INPUT_META_FIND
    load_inputs "$input"
  fi

  local metadata m
  metadata=$(find "$INPUT_PATH/metadata" \( -iname '*.root*' -a \( $INPUT_META_FIND \) \) | sort)
  for m in $metadata; do
    metadata=$m
    if [[ $ANALYSIS_DIRECT_IO -eq 1 ]]; then
      metadata=$(cat "$metadata")
    fi
    break
  done

  local extra=""
  if [[ $OPT_input_truth -eq 1 ]]; then
    extra="$extra --truth"
  fi
  if [[ "${samples_unfolding[*]}" =~ $test_input ]]; then
    extra="$extra --unfolding-signal"
    log_info "Is unfolding signal"
  fi

  local in_path="$OUTPUT_HIST"
  local out_file="$OUTPUT_HIST/${input}.Theory.root"
  local out_cross_section="$OUTPUT_HIST/${input}.CrossSection.root"

  if [[ -f "$out_cross_section" ]]; then
    rm "$out_cross_section"
  fi

  if [[ "${samples_cross_section[*]}" =~ $test_input ]] && [[ -f "$OUTPUT_HIST/${input}.Nominal.root" ]]; then
    echo
    log_info "Postprocessing for cross-section systematics..."

    if ! tn_postprocess_cross_section "$OUTPUT_BASE/config.json" "$OUTPUT_BASE/xsec.json" "$input" "$metadata" "$in_path" "$out_cross_section" $extra; then
      return 10
    fi
  fi

  if [[ $crossSection -eq 1 ]]; then
    return
  fi

  if [[ ! -f "$OUTPUT_HIST/${input}.TempTheory.root" ]]; then
    return
  fi

  if [[ ! "${samples_theory[*]}" =~ $test_input ]]; then
    return
  fi

  echo
  log_info "Postprocessing for theory systematics..."

  if [[ -f "$out_file" ]]; then
    rm "$out_file"
  fi

  if [[ $alternative -eq 1 ]]; then
    extra="$extra --alternative"
  fi

  if ! tn_postprocess_theory "$OUTPUT_BASE/config.json" "$OUTPUT_BASE/xsec.json" Theory "$input" "$metadata" "$in_path" "$out_file" $extra; then
    return 10
  fi

  if [[ $JOB_PDF4LHC -eq 1 ]]; then
    extra="$extra --PDF4LHC"
  fi
  if ! "$TNANALYSIS_PYTHON" "$SCRIPTS_DIR/python/postprocess_lhapdf.py" "$job" "$input" "$out_file" $extra; then
    return 10
  fi
}
