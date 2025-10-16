declare -A REMOTE_FILE_MAP
declare -A REMOTE_FILE_MAP_RUCIO

if [[ -f "$INPUT_PATH/REMOTE_FILE_MAP.sh" ]]; then
  source "$INPUT_PATH/REMOTE_FILE_MAP.sh"
fi
if [[ -f "$INPUT_PATH/REMOTE_FILE_MAP_RUCIO.sh" ]]; then
  source "$INPUT_PATH/REMOTE_FILE_MAP_RUCIO.sh"
fi

function prepare_tar() {
  pushd "$TNANALYSIS" > /dev/null || exit
  tar \
    --exclude='.[^/]*' \
    --exclude='*.dbg' \
    --exclude='*.pyc' \
    --exclude='*.a' \
    -chzf "$1" \
    bin/tn_fill lib data
  popd > /dev/null || exit
}

function prepare_jobs_all() {
  local processing=""

  for j in $VAR_jobs; do
    job_info "$j"
    job_config "$j"

    log_info "Preparing config and code for '$j'"
    generate_config "$j" "$OUTPUT_BASE/config.json"
    generate_xsections "$OUTPUT_BASE/xsec.json"

    processing="$processing $j"

    if [[ $OPT_dry_run -eq 1 ]]; then
      echo "This is a dry run!"
      echo
    fi

    if [[ $(find "$OUTPUT_JOBS/definitions" -mindepth 1 -maxdepth 1 | wc -l) -eq 0 ]]; then
      if [[ -n ${ANALYSIS_TEMP_OUTPUT_DIR+x} ]] && [[ "${OPT_processing_type}" != "act" ]]; then
        prepare_tar "$ANALYSIS_TEMP_OUTPUT_DIR/$j/TNAnalysis.tar.gz"
      else
        prepare_tar "$OUTPUT_BASE/TNAnalysis.tar.gz"
      fi

      # Upload to dcache if requested
      if [[ ! $OPT_dry_run -eq 1 ]] && [[ "${OPT_processing_type}" != "local" ]] && [[ -n ${ANALYSIS_DCACHE_PREFIX+x} ]] && [[ -n ${ANALYSIS_PRODUCTION_VERSION+x} ]]; then
        if ! command -v arccp > /dev/null; then
          log_error "arccp command is not available"
          exit 10
        fi

        if [[ -n ${ANALYSIS_TEMP_OUTPUT_DIR+x} ]] && [[ "${OPT_processing_type}" != "act" ]]; then
          env -i arccp -f "$ANALYSIS_TEMP_OUTPUT_DIR/$j/TNAnalysis.tar.gz" "${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/TNAnalysis.tar.gz"
        else
          env -i arccp -f "$OUTPUT_BASE/TNAnalysis.tar.gz" "${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/TNAnalysis.tar.gz"
        fi

        env -i arccp -f "$OUTPUT_BASE/config.json" "${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/config.json"
        env -i arccp -f "$OUTPUT_BASE/xsec.json" "${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/xsec.json"

        env -i arccp -f "$TNANALYSIS/scripts/submission/arc_run" "${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/cluster_run"

        # Move ML models to dcache
        if [[ -n ${ANALYSIS_MODELS_DIR+x} ]]; then
          if ! env -i arcls "${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/models/" > /dev/null 2>&1; then
            env -i arcmkdir "${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/models/"
          fi

          local model_file
          for file in "$ANALYSIS_MODELS_DIR"/*; do
            model_file=$(basename "$file")
            if env -i arcls "${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/models/$model_file" &>/dev/null; then
              continue
            fi
            env -i arccp -f "$file" "${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/models/"
          done
        fi
      fi

      generate_sys_list
      generate_inputs_list

      local input sys sys_trees sys_count events_per_job
      for sys in $VAR_sys_list; do
        read -ra sys_trees <<< "$(get_systematics_trees "$sys")"
        sys_count=${#sys_trees[@]}
        events_per_job=$((JOB_events_per_job/sys_count/OPT_event_scale))
        log_info "Events per job: $events_per_job"

        for input in $VAR_inputs_list; do
          log_info "Processing dataset '$input' and syst. '$sys'..."

          if [[ "$input" == "data" ]] && [[ "$sys" != "Nominal" ]] && [[ "$sys" != "FakeFactors" ]]; then
            log_warning "Data should only be run with 'Nominal' and 'FakeFactors' systematics. Skipping '$sys'..."
            continue
          fi

          prepare_jobs "$j" "$input" "$sys" "$events_per_job"

          echo
        done
      done

      log_success "Done successfully"
    else
      log_success "Job configurations already present. Continuing..."
    fi

    echo

    if [[ -n ${ANALYSIS_TEMP_OUTPUT_DIR+x} ]] && [[ "${OPT_processing_type}" != "act" ]] && [[ "$ANALYSIS_ENVIRONMENT" != "lxplus"* ]]; then
      if [[ ! -d "$ANALYSIS_TEMP_OUTPUT_DIR/$j/code" ]]; then
        # Extract tar
        mkdir -p "$ANALYSIS_TEMP_OUTPUT_DIR/$j/code"
        tar -xzf "$ANALYSIS_TEMP_OUTPUT_DIR/$j/TNAnalysis.tar.gz" -C "$ANALYSIS_TEMP_OUTPUT_DIR/$j/code"
      fi
    fi
  done

  export VAR_processing_jobs=$processing
}

function prepare_jobs() {
  local job=$1
  local input=$2
  local sys=$3
  local events_per_job=$4

  local INPUT_FIND INPUT_META_FIND
  load_inputs "$input"

  if [[ $OPT_task_ttbar_reweighting -eq 1 ]]; then
    if [[ "$input" == *"MiNNLO"* ]]; then
      log_info "TTbar reweighting enabled. Skipping '$input'..."
      return
    fi
  fi

  local extra=""
  if [[ -n ${ANALYSIS_TTBAR_REWEIGHTING_PATH+x} ]] && [[ -d "$ANALYSIS_TTBAR_REWEIGHTING_PATH" ]]; then
    extra="$extra --ttbar-reweighting $ANALYSIS_TTBAR_REWEIGHTING_PATH"
    if [[ $OPT_task_ttbar_reweighting -eq 1 ]]; then
      extra="$extra --ttbar-reweighting-force"
    fi
  fi
  if [[ "$SAMPLES_UNFOLDING" = *"$input"* ]]; then
    extra="$extra --unfolding-signal"
  fi

  local i=0
  local k m f files_metadata files_trees cmd
  local files_list=()
  local size=0

  files_metadata=$(find "$INPUT_PATH/metadata" -mindepth 1 -maxdepth 1 \( -iname '*.root*' -a \( $INPUT_META_FIND \) \) | sort)
  files_trees=$(find "$INPUT_PATH" -mindepth 1 -maxdepth 1 \( -iname '*.root*' -a \( $INPUT_FIND \) -a \( -iname '*.All.*' -o -iname '*.Nominal.*' -o -iname '*.Theory.*' \) \) | sort)
  for m in $files_metadata; do
    for f in $files_trees; do
      local f_file m_file sample
      m_file=${m//_MC/}
      m_file=${m_file//.root/}
      m_file=${m_file//${INPUT_PATH}\/metadata\//}
      f_file=${f//${INPUT_PATH}\//}
      f_file=${f_file//\.All.*/}
      f_file=${f_file//\.Nominal.*/}
      f_file=${f_file//\.Theory.*/}
      f_file=${f_file//_MC/}

      if [[ "${f_file}" != "${m_file}" ]]; then
        continue
      fi

      sample=${f//${INPUT_PATH}\//}
      sample=${sample//\.root/}
      local sample_id=$sample
      if [[ "$input" == "data" ]]; then
        sample_id="data"
      fi
      if [[ "$SAMPLES_MC_ID_OVERRIDE" == *"$input"* ]]; then
        sample_id="$input"
      fi

      local N events
      events=$(get_event_count "$sample")
      if [[ $events -eq 0 ]]; then
        log_warning "No events in the file '$sample'. No jobs created."
        continue
      fi

      N=$(get_job_count "$sample" "$events_per_job")
      if [[ $N -gt 1 ]]; then
        if [[ $size -gt 0 ]]; then
          # flush the current job
          ((i+=1))
          k=0
          prepare_job_helper
          size=0
          files_list=()
        fi

        for k in $(seq 1 "$N"); do
          ((i+=1))
          files_list=("$f")
          prepare_job_helper
          files_list=()
        done
      else
        if [[ $((events+size)) -gt $events_per_job ]]; then
          # flush the current job as size is too large already
          ((i+=1))
          k=0
          prepare_job_helper
          size=0
          files_list=()
        fi

        ((size+=events))
        files_list+=("$f")
      fi
    done

    # flush the final job for this metadata
    if [[ $size -gt 0 ]]; then
      ((i+=1))
      k=0
      prepare_job_helper
      size=0
      files_list=()
    fi
  done
}

function prepare_job_helper() {
  local name_long="TN_${ANALYSIS_NAME}_${job}_${sys}_${input}_job"
  local name_group="TN_${ANALYSIS_NAME}_${job}_${sys}"
  local name_group_all="TN_${ANALYSIS_NAME}_${job}_All"

  local fakes_extra=""
  if [[ -f "$INPUT_FAKEINFO" ]]; then
    fakes_extra=" --fakes \"$INPUT_FAKEINFO\""
  fi
  if [[ -n ${INPUT_FAKEINFO+x} ]] && [[ "$sys" != "Nominal" ]] && [[ "$sys" != "FakeFactors" ]]; then
    # log_info "Running '$sys' which does not need fake-factor computation. Disabling..."
    fakes_extra=""
  fi

  if [[ $OPT_input_truth -eq 1 ]]; then
    # log_info "Running in truth mode which does not need fake-factor computation. Disabling..."
    fakes_extra=""
  fi

  local stress_extra=""
  if [[ -f "$INPUT_STRESS" ]]; then
    stress_extra=" --reweighting \"$INPUT_STRESS\""
  fi
  if [[ -n ${INPUT_STRESS+x} ]] && [[ "$sys" != "StressTest" ]]; then
    stress_extra=""
  fi

  local ttbarhf_extra=""
  if [[ -f "$INPUT_TTBAR_HF" ]]; then
    ttbarhf_extra=" --ttbar-hf \"$INPUT_TTBAR_HF\""
  fi
  if [[ -n ${INPUT_TTBAR_HF+x} ]] && [[ "$sys" != "HeavyFlavour" ]] && [[ ! $INPUT_TTBAR_HF_FORCE -eq 1 ]]; then
    ttbarhf_extra=""
  fi

  echo "Job #$i for '$input' and syst. '$sys'"
  cmd="tn_fill config.json xsec.json \"$sample_id\" \"$m\" \"$( IFS=$','; echo "${files_list[*]}" )\" \"hist.root\" \"$input\" $k --systematics \"$sys\"$extra$fakes_extra$stress_extra$ttbarhf_extra"
  prepare_job "${name_long}_$i" "$name_group" "$name_group_all" "$input" "$cmd"
}

function prepare_job() {
  # shellcheck disable=SC2154
  if [[ "${OPT_processing_type}" == "act" ]]; then
    define_job_arc "$1" "$5"
  elif [[ "${OPT_processing_type}" == "condor" ]]; then
    define_job_condor "$1" "$5" "$3"
  elif [[ "${OPT_processing_type}" == "slurm" ]]; then
    define_job_slurm "$1" "$5" "${2}_${4}"
  elif [[ "${OPT_processing_type}" == "local" ]]; then
    define_job_local "$1" "$5"
  fi
}

function prepare_jobs_grid() {
  local processing=""

  generate_sys_list

  local j
  for j in $VAR_jobs; do
    job_info "$j"
    job_config "$j"

    log_info "Preparing config and code for '$j'"
    generate_config "$j" "$OUTPUT_BASE/config.json"
    generate_xsections "$OUTPUT_BASE/xsec.json"

    if [[ -z ${OPT_grid_revision+x} ]]; then
      OPT_grid_revision=1
    fi

    processing="$processing $j"

    if [[ ! $(find "$OUTPUT_JOBS/definitions" -mindepth 1 -maxdepth 1 | wc -l) -eq 0 ]]; then
      log_success "Job configurations already present."
      VAR_processing_jobs="$j"
      prepare_cleanup
      echo
    fi

    prepare_tar "$OUTPUT_BASE/TNAnalysis.tar.gz"

    generate_inputs_list

    local input
    for input in $VAR_inputs_list; do
      log_info "Processing dataset '$input'..."

      local INPUT_FIND INPUT_META_FIND GRID_INPUT GRID_INPUT_METADATA GRID_NAME
      load_inputs "$input"

      local sys_list=()
      if [[ $input = "data" ]]; then
        sys_list+=("Nominal")
      else
        local sys
        for sys in $VAR_sys_list; do
          sys_list+=("$sys")
        done
      fi

      local files_metadata
      files_metadata=$(find "$INPUT_PATH/metadata" -mindepth 1 -maxdepth 1 \( -iname '*.root*' -a \( $INPUT_META_FIND \) \) | sort)
      if [[ "$files_metadata" = "" ]] || [[ "$GRID_INPUT" = "" ]] || [[ "$GRID_NAME" = "" ]]; then
        log_warning "Inputs are not available. Skiping '$input'..."
        continue
      fi

      local task_name
      if [[ $OPT_test -eq 1 ]]; then
        task_name=user.$USER.TNAnalysis.Test.$j.$input.r${OPT_grid_revision}
      else
        task_name=user.$USER.TNAnalysis.$ANALYSIS_PRODUCTION_VERSION.$j.$input.r${OPT_grid_revision}
      fi

      echo "Creating task with name '$task_name'"

      define_job_grid "$task_name" "$GRID_NAME" "$GRID_INPUT" "$files_metadata" "${sys_list[@]}"

      echo
    done

    log_success "Done successfully"

    echo
  done

  export VAR_processing_jobs=$processing
}

function prepare_cleanup() {
  echo "Cleaning..."

  for j in $VAR_processing_jobs; do
    job_info "$j"
    job_cleanup "$j"
  done
}

function define_job_arc() {
  local name=$1
  local command=$2

  local output="$OUTPUT_JOBS_DOWNLOAD/$name"
  local tarball config_file xsec_file cluster_run

  if [[ -n ${ANALYSIS_DCACHE_PREFIX+x} ]] && [[ -n ${ANALYSIS_PRODUCTION_VERSION+x} ]]; then
    tarball="${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/TNAnalysis.tar.gz\" \"cache=check"
  else
    tarball="$OUTPUT_BASE/TNAnalysis.tar.gz"
  fi

  if [[ -n ${ANALYSIS_DCACHE_PREFIX+x} ]] && [[ -n ${ANALYSIS_PRODUCTION_VERSION+x} ]]; then
    config_file="${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/config.json\" \"cache=check"
    xsec_file="${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/xsec.json\" \"cache=check"
    cluster_run="${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/cluster_run\" \"cache=check"
  else
    config_file="$OUTPUT_BASE/config.json"
    xsec_file="$OUTPUT_BASE/xsec.json"
    cluster_run="$TNANALYSIS/scripts/submission/arc_run"
  fi

  local spec="$OUTPUT_JOBS/definitions/$name.xrsl"

  # figure out extra inputs
  local i f extra_inputs_list extra_inputs command_array command_line file_list file_list_new file_name IFSORIG
  if [[ $ANALYSIS_DIRECT_IO_RUCIO -eq 1 ]]; then
    IFSORIG="$IFS"
    extra_inputs_list=()
    read -ra command_array <<< "$command"
    for i in "${!command_array[@]}"; do
      command_line="${command_array[i]}"
      if [[ "$command_line" =~ "$INPUT_PATH"* ]]; then
        if [[ "$command_line" = *","* ]]; then
          command_line="${command_line//\"/}"
          IFS="," read -ra file_list <<< "$command_line"
          IFS="$IFSORIG"
          file_list_new=()
          for f in "${file_list[@]}"; do
            file_name="${f//$INPUT_PATH\//}"
            if [[ "${REMOTE_FILE_MAP_RUCIO[$file_name]}" != "" ]]; then
              extra_inputs_list+=("(\"$file_name\" \"${REMOTE_FILE_MAP_RUCIO[$file_name]}\" \"cache=invariant\")")
            elif [[ -f "$INPUT_PATH/rucio/$file_name" ]]; then
              REMOTE_FILE_MAP_RUCIO[$file_name]=$(cat "$INPUT_PATH/rucio/$file_name")
              extra_inputs_list+=("(\"$file_name\" \"${REMOTE_FILE_MAP_RUCIO[$file_name]}\" \"cache=invariant\")")
            else
              extra_inputs_list+=("(\"$file_name\" \"$f\")")
            fi
            file_list_new+=("$file_name")
          done
          IFS="," command_array[i]="\"${file_list_new[*]}\""
          IFS="$IFSORIG"
        else
          file_name="${command_array[i]//$INPUT_PATH\//}"
          file_name="${file_name//\"/}"
          if [[ "${REMOTE_FILE_MAP_RUCIO[$file_name]}" != "" ]]; then
            if [[ "$file_name" =~ "metadata/"* ]]; then
              extra_inputs_list+=("(\"metadata.root\" \"${REMOTE_FILE_MAP_RUCIO[$file_name]}\" \"cache=invariant\")")
              file_name="metadata.root"
            else
              extra_inputs_list+=("(\"$file_name\" \"${REMOTE_FILE_MAP_RUCIO[$file_name]}\" \"cache=invariant\")")
            fi
          elif [[ -f "$INPUT_PATH/rucio/$file_name" ]]; then
            if [[ "$file_name" =~ "metadata/"* ]]; then
              REMOTE_FILE_MAP_RUCIO[$file_name]=$(cat "$INPUT_PATH/rucio/$file_name")
              extra_inputs_list+=("(\"metadata.root\" \"${REMOTE_FILE_MAP_RUCIO[$file_name]}\" \"cache=invariant\")")
              file_name="metadata.root"
            else
              REMOTE_FILE_MAP_RUCIO[$file_name]=$(cat "$INPUT_PATH/rucio/$file_name")
              extra_inputs_list+=("(\"$file_name\" \"${REMOTE_FILE_MAP_RUCIO[$file_name]}\" \"cache=invariant\")")
            fi
          elif [[ "$file_name" =~ "metadata/"* ]]; then
            file_name="metadata.root"
            extra_inputs_list+=("(\"$file_name\" ${command_array[i]})")
          elif [[ "$file_name" = "fake_factors.root" ]] && [[ -n ${ANALYSIS_DCACHE_PREFIX+x} ]] && [[ -n ${ANALYSIS_PRODUCTION_VERSION+x} ]]; then
            extra_inputs_list+=("(\"$file_name\" \"${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/fake_factors.root\" \"cache=check\")")
          else
            extra_inputs_list+=("(\"$file_name\" ${command_array[i]})")
          fi
          command_array[i]="\"$file_name\""
        fi
      fi
    done

    IFS="" extra_inputs="${extra_inputs_list[*]}"
    IFS="$IFSORIG"
    command="${command_array[*]}"
  fi

  # Append ML models to extra inputs
  if [[ -n ${ANALYSIS_MODELS_DIR+x} ]]; then
    local model_file arc_model_file
    for file in "$ANALYSIS_MODELS_DIR"/*; do
      model_file=$(basename "$file")
      arc_model_file="${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}/$j/models/$model_file"
      extra_inputs+="(\"$model_file\" \"$arc_model_file\" \"cache=invariant\")"
    done
  fi

  {
    echo "&"
    echo "(executable=\"cluster_run\")"
    if [[ -n ${ANALYSIS_TEMP_OUTPUT_DIR+x} ]]; then
      echo "(arguments=$TNANALYSIS_LCG_VERSION $TNANALYSIS_LCG_PLATFORM '$command' '$OUTPUT_JOBS_DOWNLOAD/$name')"
    else
      echo "(arguments=$TNANALYSIS_LCG_VERSION $TNANALYSIS_LCG_PLATFORM '$command')"
      echo "(outputFiles=(\"hist.root\" \"\"))"
    fi
    echo "(inputFiles=(\"cluster_run\" \"$cluster_run\")(\"config.json\" \"$config_file\")(\"xsec.json\" \"$xsec_file\")(\"TNAnalysis.tar.gz\" \"$tarball\")$extra_inputs)"
    echo "(jobName=\"$name\")"
    echo "(memory=1024)"
    echo "(join=yes)"
    echo "(stdout=\"run.out\")"
    echo "(gmlog=\"arc\")"
  } > "$spec"

  if [[ "$sys" != "Nominal" ]]; then
    {
      echo "(cpuTime=\"300\")"
      echo "(wallTime=\"300\")"
    } >> "$spec"
  else
    {
      echo "(cpuTime=\"30\")"
      echo "(wallTime=\"30\")"
    } >> "$spec"
  fi

  if [[ -n ${ANALYSIS_CONTAINER+x} ]] && [[ "$ANALYSIS_CONTAINER" != "" ]]; then
    echo "(runtimeenvironment=\"ENV/SINGULARITY\" \"$ANALYSIS_CONTAINER\")" >> "$spec"
  else
    echo "(runtimeenvironment=APPS/HEP/ATLAS-SITE)" >> "$spec"
  fi
}

function define_job_condor() {
  local name=$1
  local name_group=$3
  local output="$OUTPUT_JOBS_DOWNLOAD/$name"
  local output_special=""
  local command
  if [[ "$ANALYSIS_ENVIRONMENT" == "lxplus"* ]]; then
    command="${2}"
  else
    command="${2//hist\.root/${output}/hist.root}"
  fi

  # figure out extra inputs
  local i f command_array command_line file_list file_list_new file_name IFSORIG
  if [[ $ANALYSIS_DIRECT_IO -eq 1 ]]; then
    IFSORIG="$IFS"
    read -ra command_array <<< "$command"
    for i in "${!command_array[@]}"; do
      command_line="${command_array[i]}"

      if [[ "$command_line" = *"fake"* ]] || [[ "$command_line" = *"hf_info"* ]]; then
        break
      fi

      if [[ ! "$command_line" =~ "$INPUT_PATH"* ]]; then
        continue
      fi

      if [[ "$command_line" = *","* ]]; then
        command_line="${command_line//\"/}"
        IFS="," read -ra file_list <<< "$command_line"
        IFS="$IFSORIG"
        file_list_new=()
        for f in "${file_list[@]}"; do
          file_name="${f//$INPUT_PATH\//}"
          if [[ "${REMOTE_FILE_MAP[$file_name]}" == "" ]]; then
            REMOTE_FILE_MAP[$file_name]=$(cat "$f")
          fi
          file_list_new+=("${REMOTE_FILE_MAP[$file_name]}")
        done
        IFS="," command_array[i]="\"${file_list_new[*]}\""
        IFS="$IFSORIG"
      else
        f="${command_array[i]//\"/}"
        file_name="${f//$INPUT_PATH\//}"
        if [[ "${REMOTE_FILE_MAP[$file_name]}" == "" ]]; then
          REMOTE_FILE_MAP[$file_name]=$(cat "$f")
        fi
        command_array[i]="\"${REMOTE_FILE_MAP[$file_name]}\""
      fi
    done

    command="${command_array[*]}"
  fi

  # escape quotes
  command=${command//\"/\"\"}

  if [[ "$ANALYSIS_ENVIRONMENT" == "lxplus"* ]]; then
    output_special="$ANALYSIS_TEMP_OUTPUT_DIR/$j/$name"
    mkdir -p "$output_special"
  fi

  local spec="$OUTPUT_JOBS/definitions/$name_group.submit"
  local spec_tmp="$OUTPUT_JOBS/definitions/$name_group.submit_tmp"
  if [[ ! -f "$spec" ]]; then
    {
    echo "# The main cluster description"
    echo "JobBatchName          = $name_group"
    echo "Executable            = \$(FullName)/cluster_run"
    echo "Initialdir            = \$(FullName)"
    echo "Log                   = job.\$(Cluster).\$(Process).log"
    echo "Output                = output.\$(Cluster).\$(Process).log"
    echo "Error                 = error.\$(Cluster).\$(Process).log"
    if [[ "$ANALYSIS_ENVIRONMENT" == "lxplus_"* ]]; then
        echo "+JobFlavour           = \"${ANALYSIS_ENVIRONMENT#*_}\""
    fi
    echo "on_exit_remove        = (ExitBySignal == False) && (ExitCode == 0)"
    echo "max_retries           = 3"
    echo "periodic_hold         = (JobStatus == 2) && ((time() - EnteredCurrentStatus) > 10700)"
    echo "periodic_hold_reason  = \"Job ran for more than 10700 seconds\""
    echo "periodic_hold_subcode = 42"
    echo "periodic_release      = (HoldReasonSubCode == 42)"
    echo "max_idle              = 100"
    } > "$spec"

    if [[ "$ANALYSIS_ENVIRONMENT" == "lxplus"* ]]; then
      cp "$OUTPUT_BASE/config.json" "$ANALYSIS_TEMP_OUTPUT_DIR/$j"
      cp "$OUTPUT_BASE/xsec.json" "$ANALYSIS_TEMP_OUTPUT_DIR/$j"

      {
      echo "Should_transfer_files = YES"
      echo "transfer_input_files = $ANALYSIS_TEMP_OUTPUT_DIR/$j/config.json, $ANALYSIS_TEMP_OUTPUT_DIR/$j/xsec.json, $ANALYSIS_TEMP_OUTPUT_DIR/$j/TNAnalysis.tar.gz"
      echo "transfer_output_files = dummy.txt"
      } >> "$spec"
    else
      echo "Should_transfer_files = NO" >> "$spec"
    fi

    if [[ "$sys" == "HeavyFlavour" ]] || [[ $INPUT_TTBAR_HF_FORCE -eq 1 ]]; then
      echo "RequestMemory         = 48000" >> "$spec"
    fi

    if [[ -n ${ANALYSIS_CONTAINER+x} ]] && [[ "$ANALYSIS_CONTAINER" != "" ]]; then
      {
        echo "+MySingularityImage   = \"$ANALYSIS_CONTAINER\""
      } >> "$spec"
    fi

    if [[ $ANALYSIS_DIRECT_IO -eq 1 ]] && [[ -n ${ANALYSIS_X509_USER_PROXY+x} && "$ANALYSIS_X509_USER_PROXY" != "" ]]; then
      {
        echo "Environment           = \"X509_CERT_DIR=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase/etc/grid-security-emi/certificates X509_USER_PROXY=$OUTPUT_JOBS_DOWNLOAD/$ANALYSIS_X509_USER_PROXY\""
      } >> "$spec"

      if [[ ! -f "$OUTPUT_JOBS_DOWNLOAD/$ANALYSIS_X509_USER_PROXY" ]]; then
        cp "/tmp/$ANALYSIS_X509_USER_PROXY" "$OUTPUT_JOBS_DOWNLOAD/$ANALYSIS_X509_USER_PROXY"
      fi
    fi

    {
      echo ""
      echo "queue FullName, Arguments from ("
    } >> "$spec"
  else
    head -n -1 "$spec" > "$spec_tmp" ; mv "$spec_tmp" "$spec"
  fi

  if [[ "$ANALYSIS_ENVIRONMENT" == "lxplus"* ]]; then
    {
      echo "  ${name}, \"'$TNANALYSIS_LCG_VERSION' '$TNANALYSIS_LCG_PLATFORM' '$command' '$output' '$ANALYSIS_ENVIRONMENT'\""
      echo ")"
    } >> "$spec"
  else
    {
      echo "  ${name}, \"'$TNANALYSIS_LCG_VERSION' '$TNANALYSIS_LCG_PLATFORM' '$command' '$OUTPUT_JOBS_DOWNLOAD'\""
      echo ")"
    } >> "$spec"
  fi

  # Prepare job dir
  mkdir -p "$output"
  cp "$spec" "$OUTPUT_JOBS_DOWNLOAD"
  if [[ -n ${ANALYSIS_TEMP_OUTPUT_DIR+x} ]] && [[ "$ANALYSIS_ENVIRONMENT" == "lxplus"* ]]; then
    cp "$spec" "$ANALYSIS_TEMP_OUTPUT_DIR/$j"

    cp "$TNANALYSIS/scripts/submission/condor_run" "$output_special/cluster_run"
    chmod +x "$output_special/cluster_run"
  else
    cp "$TNANALYSIS/scripts/submission/condor_run" "$output/cluster_run"
    chmod +x "$output/cluster_run"
    cp "$OUTPUT_BASE/config.json" "$output"
    cp "$OUTPUT_BASE/xsec.json" "$output"
  fi
}

function define_job_slurm() {
  local name=$1
  local name_group=$3
  local output="$OUTPUT_JOBS_DOWNLOAD/$name"
  local command="${2//hist\.root/${output}/hist.root}"

  # figure out extra inputs
  local i f command_array command_line file_list file_list_new file_name IFSORIG
  if [[ $ANALYSIS_DIRECT_IO -eq 1 ]]; then
    IFSORIG="$IFS"
    read -ra command_array <<< "$command"
    for i in "${!command_array[@]}"; do
      command_line="${command_array[i]}"

      if [[ "$command_line" = *"fake"* ]]; then
        break
      fi

      if [[ ! "$command_line" =~ "$INPUT_PATH"* ]]; then
        continue
      fi

      if [[ "$command_line" = *","* ]]; then
        command_line="${command_line//\"/}"
        IFS="," read -ra file_list <<< "$command_line"
        IFS="$IFSORIG"
        file_list_new=()
        for f in "${file_list[@]}"; do
          file_name="${f//$INPUT_PATH\//}"
          if [[ "${REMOTE_FILE_MAP[$file_name]}" == "" ]]; then
            REMOTE_FILE_MAP[$file_name]=$(cat "$f")
          fi
          file_list_new+=("${REMOTE_FILE_MAP[$file_name]}")
        done
        IFS="," command_array[i]="\"${file_list_new[*]}\""
        IFS="$IFSORIG"
      else
        f="${command_array[i]//\"/}"
        file_name="${f//$INPUT_PATH\//}"
        if [[ "${REMOTE_FILE_MAP[$file_name]}" == "" ]]; then
          REMOTE_FILE_MAP[$file_name]=$(cat "$f")
        fi
        command_array[i]="\"${REMOTE_FILE_MAP[$file_name]}\""
      fi
    done

    command="${command_array[*]}"
  fi

  local spec="$OUTPUT_JOBS/definitions/$name_group.sbatch"
  if [[ ! -f "$spec" ]]; then
    {
      echo "#!/bin/sh"
      echo "#SBATCH --job-name=${name_group}"
      echo "#SBATCH --nodes=1                      # Use one node"
      echo "#SBATCH --ntasks=1                     # Run a single task"
      echo "#SBATCH --time=03:00:00                # Time limit hrs:min:sec"
      echo "#SBATCH --output=${OUTPUT_JOBS_DOWNLOAD}/${name_group}_job_%a/output.log  # Standard output and error log"
      echo ""

      echo "JOB_ID=\"${name_group}_job_\$SLURM_ARRAY_TASK_ID\""
      echo "echo \"Array ID: \$SLURM_ARRAY_TASK_ID\""
      echo "echo \"Job ID: \$JOB_ID\""
      echo ""

      echo "cd \"$OUTPUT_JOBS_DOWNLOAD/\$JOB_ID\""
      echo ""

      if [[ $ANALYSIS_DIRECT_IO -eq 1 ]] && [[ -n ${ANALYSIS_X509_USER_PROXY+x} && "$ANALYSIS_X509_USER_PROXY" != "" ]]; then
        echo "export X509_CERT_DIR=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase/etc/grid-security-emi/certificates"
        echo "export X509_USER_PROXY=$OUTPUT_JOBS_DOWNLOAD/$ANALYSIS_X509_USER_PROXY"
        echo ""

        if [[ ! -f "$OUTPUT_JOBS_DOWNLOAD/$ANALYSIS_X509_USER_PROXY" ]]; then
          cp "/tmp/$ANALYSIS_X509_USER_PROXY" "$OUTPUT_JOBS_DOWNLOAD/$ANALYSIS_X509_USER_PROXY"
        fi
      fi

      echo "./cluster_run \"$TNANALYSIS_LCG_VERSION\" \"$TNANALYSIS_LCG_PLATFORM\" \"$OUTPUT_JOBS_DOWNLOAD\""
      echo "exit \$?"
    } > "$spec"
  fi

  # Prepare job dir
  mkdir -p "$output"
  cp "$TNANALYSIS/scripts/submission/slurm_run_header" "$output/cluster_run"
  echo "$command" >> "$output/cluster_run"
  cat "$TNANALYSIS/scripts/submission/slurm_run_footer" >> "$output/cluster_run"
  chmod +x "$output/cluster_run"
  cp "$OUTPUT_BASE/config.json" "$output"
  cp "$OUTPUT_BASE/xsec.json" "$output"
}

function define_job_local() {
  local name=$1
  local command=$2

  local folder="$OUTPUT_JOBS/definitions/$name"
  local spec="$folder/run.sh"

  if [[ ! -d "$folder" ]]; then
    mkdir -p "$folder"
  fi

  command=${command//code\/bin\//}
  command=${command//config\.json/\"$OUTPUT_BASE\/config.json\"}
  command=${command//xsec\.json/\"$OUTPUT_BASE\/xsec.json\"}

  # figure out extra inputs
  local i f command_array command_line file_list file_list_new file_name IFSORIG
  if [[ $ANALYSIS_DIRECT_IO -eq 1 ]]; then
    IFSORIG="$IFS"
    read -ra command_array <<< "$command"
    for i in "${!command_array[@]}"; do
      command_line="${command_array[i]}"

      if [[ "$command_line" = *"fake"* ]]; then
        break
      fi

      if [[ ! "$command_line" =~ "$INPUT_PATH"* ]]; then
        continue
      fi

      if [[ "$command_line" = *","* ]]; then
        command_line="${command_line//\"/}"
        IFS="," read -ra file_list <<< "$command_line"
        IFS="$IFSORIG"
        file_list_new=()
        for f in "${file_list[@]}"; do
          file_name="${f//$INPUT_PATH\//}"
          if [[ "${REMOTE_FILE_MAP[$file_name]}" == "" ]]; then
            REMOTE_FILE_MAP[$file_name]=$(cat "$f")
          fi
          file_list_new+=("${REMOTE_FILE_MAP[$file_name]}")
        done
        IFS="," command_array[i]="\"${file_list_new[*]}\""
        IFS="$IFSORIG"
      else
        f="${command_array[i]//\"/}"
        file_name="${f//$INPUT_PATH\//}"
        if [[ "${REMOTE_FILE_MAP[$file_name]}" == "" ]]; then
          REMOTE_FILE_MAP[$file_name]=$(cat "$f")
        fi
        command_array[i]="\"${REMOTE_FILE_MAP[$file_name]}\""
      fi
    done

    command="${command_array[*]}"
  fi

  {
    echo "$command"
    echo "code=\$?"
    echo "# Check for return code"
    echo "if [[ ! \$code -eq 0 ]]; then"
    echo "  if [[ -f \"hist.root\" ]]; then"
    echo "    rm \"hist.root\""
    echo "  fi"
    echo "  exit \$code"
    echo "fi"
  } > "$spec"

  chmod +x "$spec"
}

function define_job_grid() {
  local name=$1
  local input=$2
  local grid_input=$3
  local metadata=$4
  shift 4
  local sys_list_local=("$@")
  local grid_extra=""

  if [[ $OPT_dry_run -eq 1 ]]; then
    grid_extra="--noSubmit"
  fi

  if [[ "$OPT_grid_destination" != "" ]]; then
    if [[ "$OPT_grid_destination" != "" ]]; then
      grid_extra="$grid_extra --destSE $OPT_grid_destination"
    else
      grid_extra="--destSE $OPT_grid_destination"
    fi
  fi

  local folder="$OUTPUT_JOBS/definitions/$name"

  if [[ ! -d "$folder" ]]; then
    mkdir -p "$folder"
  fi

  cp "$OUTPUT_BASE/config.json" "$folder"
  cp "$OUTPUT_BASE/xsec.json" "$folder"

  cp "$metadata" "$folder"
  if [[ -n ${INPUT_FAKEINFO+x} ]]; then
    cp "$INPUT_FAKEINFO" "$folder"
  fi
  if [[ -n ${INPUT_STRESS+x} ]]; then
    cp "$INPUT_STRESS" "$folder"
  fi

  cp "$OUTPUT_BASE/TNAnalysis.tar.gz" "$folder"
  pushd "$folder" > /dev/null || exit
  mkdir code
  pushd code > /dev/null || exit
  tar xf ../TNAnalysis.tar.gz
  popd > /dev/null || exit
  rm TNAnalysis.tar.gz
  popd > /dev/null || exit

  local sys_output
  sys_output="$(join_by .root, "${sys_list_local[@]}").root"

  echo $sys_output

  sed -e "s@TNANALYSIS_ROOT_VERSION_GRID@${TNANALYSIS_ROOT_VERSION_GRID}@g" \
    -e "s/TNANALYSIS_LCG_PLATFORM/${TNANALYSIS_LCG_PLATFORM}/g" \
    -e "s/JOB_NAME/${name}/g" \
    -e "s/JOB_SAMPLE/${input}/g" \
    -e "s/JOB_INPUT/${grid_input}/g" \
    -e "s/JOB_SYS_OUTPUT/${sys_output}/g" \
    -e "s/JOB_SYS/${sys_list[*]}/g" \
    -e "s/JOB_EXTRA/${grid_extra}/g" \
    "$TNANALYSIS/scripts/submission/grid_submit" > "$folder/grid_submit"
  chmod +x "$folder/grid_submit"

  # TODO: stress tests
  if [[ -z ${INPUT_FAKEINFO+x} ]]; then
    sed -e "s/GRID_LCG_VIEW/${TNANALYSIS_LCG_VERSION} ${TNANALYSIS_LCG_PLATFORM}/g" \
      -e "s/ --fakes fake_factors.root//g" \
      "$TNANALYSIS/scripts/submission/grid_run" > "$folder/grid_run"
  else
    sed -e "s/GRID_LCG_VIEW/${TNANALYSIS_LCG_VERSION} ${TNANALYSIS_LCG_PLATFORM}/g" \
      "$TNANALYSIS/scripts/submission/grid_run" > "$folder/grid_run"
  fi
  chmod +x "$folder/grid_run"

  sed -e "s/GRID_LCG_VIEW/${TNANALYSIS_LCG_VERSION} ${TNANALYSIS_LCG_PLATFORM}/g" \
    "$TNANALYSIS/scripts/submission/grid_wrapper" > "$folder/grid_wrapper"
  chmod +x "$folder/grid_wrapper"

  sed -e "s/GRID_LCG_VIEW/${TNANALYSIS_LCG_VERSION} ${TNANALYSIS_LCG_PLATFORM}/g" \
    "$TNANALYSIS/scripts/submission/grid_merge" > "$folder/grid_merge"
  chmod +x "$folder/grid_merge"
}
