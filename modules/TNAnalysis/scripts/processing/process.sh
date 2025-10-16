function process_act()
{
  log_info "Processing datasets using ACT"

  local all=0
  local j
  for j in $VAR_processing_jobs; do
    local current_all=var_${j}_all

    job_info "$j"

    declare "$current_all"=0 > /dev/null
    local argf=()
    local definitions
    definitions=$(find "$OUTPUT_JOBS/definitions" -type f -name 'TN_*.xrsl')
    for d in $definitions; do
      argf+=("$d")
      declare "$current_all"=$((${!current_all}+1)) > /dev/null
      all=$((all+1))
    done

    echo "Job count for '$j': ${!current_all}"

    local count_curr downloaded_curr
    count_curr=$(act stat -a -n "_${ANALYSIS_NAME}_${j}_" | tail -n+3 | wc -l)
    if [[ -d "$OUTPUT_JOBS_DOWNLOAD" ]]; then
      downloaded_curr=$(find "$OUTPUT_JOBS_DOWNLOAD" -mindepth 1 -maxdepth 1 -iname "*_${ANALYSIS_NAME}_${j}_*" | wc -l)
    else
      downloaded_curr=0
    fi
    count_curr=$((count_curr+downloaded_curr))
    if [[ $count_curr -eq 0 ]]; then
      echo "Submitting..."
      echo "${argf[@]}" | xargs act sub
    elif [[ $OPT_resubmit -eq 1 ]]; then
      echo "Resubmitting failed jobs..."
      generate_sys_list
      for sys in $VAR_sys_list; do
        validate_output "$sys"
      done
      if [[ ! $failed ]]; then
        log_failure "No files need to be resubmitted"
        exit 21
      fi

      local f
      for f in "${failed[@]}"; do
        if [[ -d "$OUTPUT_JOBS_DOWNLOAD/$f" ]]; then
          echo "Removing $OUTPUT_JOBS_DOWNLOAD/$f"
          rm -rf "${OUTPUT_JOBS_DOWNLOAD:?}/$f"
        fi
      done

      failed=("${failed[@]/%/.xrsl}")
      failed=("${failed[@]/#/$OUTPUT_JOBS\/definitions\/}")
      echo "${failed[@]}" | xargs act sub
      unset failed
    else
      echo "Already submitted"
    fi
  done

  echo "Total submitted jobs: $all"
  echo

  local all_act=0
  local preparing=0
  local accepted=0
  local queuing=0
  local running=0
  local finished=0
  local downloaded=0
  local failed_c=0
  until [[ $downloaded -eq $all ]] && [[ $all_act -eq 0 ]] && [[ $running -eq 0 ]] && [[ $finished -eq 0 ]] && [[ $accepted -eq 0 ]] && [[ $preparing -eq 0 ]] && [[ $queuing -eq 0 ]] && [[ $failed_c -eq 0 ]] ; do
    all_act=0
    preparing=0
    accepted=0
    queuing=0
    running=0
    finished=0
    downloaded=0
    failed_c=0

    echo "Time: $(date '+%T')"

    for j in $VAR_processing_jobs; do
      local current_all=var_${j}_all

      job_info "$j"

      local accepted_curr preparing_curr queuing_curr running_curr running_submitted_curr done_curr finished_curr downloaded_curr failed_curr all_act_curr
      all_act_curr=$(act stat -a -n "_${ANALYSIS_NAME}_${j}_" | tail -n+3 | wc -l)
      accepted_curr=$(act stat -a -n "_${ANALYSIS_NAME}_${j}_" -s "submitted" | grep -c "Accepted")
      preparing_curr=$(act stat -a -n "_${ANALYSIS_NAME}_${j}_" -s "submitted" | grep -c "Preparing")
      queuing_curr=$(act stat -a -n "_${ANALYSIS_NAME}_${j}_" -s "submitted" | grep -c "Queuing")
      running_submitted_curr=$(act stat -a -n "_${ANALYSIS_NAME}_${j}_" -s "submitted" | grep -c "Running")
      running_curr=$(act stat -a -n "_${ANALYSIS_NAME}_${j}_" -s "running" | tail -n+3 | wc -l)
      running_curr=$((running_curr+running_submitted_curr))
      done_curr=$(act stat -a -n "_${ANALYSIS_NAME}_${j}_" -s "done" | tail -n+3 | wc -l)
      if [[ ! $done_curr -eq 0 ]]; then
        if [[ -n ${ANALYSIS_TEMP_OUTPUT_DIR+x} ]]; then
          act clean -a -n "_${ANALYSIS_NAME}_${j}_" -s "done"
        else
          pushd "$OUTPUT_JOBS_DOWNLOAD" > /dev/null || exit
          act get -a -n "_${ANALYSIS_NAME}_${j}_" -s "done" --use-jobname
          popd > /dev/null || exit
        fi
      fi
      finished_curr=$(act stat -a -n "_${ANALYSIS_NAME}_${j}_" -s "finished" | tail -n+3 | wc -l)
      if [[ -d "$OUTPUT_JOBS_DOWNLOAD" ]]; then
        downloaded_curr=$(find "$OUTPUT_JOBS_DOWNLOAD" -mindepth 1 -maxdepth 1 -iname "*_${ANALYSIS_NAME}_${j}_*" | wc -l)
      else
        downloaded_curr=0
      fi
      failed_curr=$(act stat -a -n "_${ANALYSIS_NAME}_${j}_" -s "failed" | tail -n+3 | wc -l)

      echo "$j: $downloaded_curr/$running_curr/$queuing_curr/$preparing_curr/$accepted_curr/${!current_all}/$failed_curr"

      all_act=$((all_act+all_act_curr))
      accepted=$((accepted+accepted_curr))
      preparing=$((preparing+preparing_curr))
      queuing=$((queuing+queuing_curr))
      running=$((running+running_curr))
      finished=$((finished+finished_curr))
      downloaded=$((downloaded+downloaded_curr))
      failed_c=$((failed_c+failed_curr))
    done

    echo "Total progress: $downloaded/$((running+finished))/$queuing/$preparing/$accepted/$all/$failed_c"
    echo

    if [[ ! $downloaded -eq $all ]] || [[ ! $all_act -eq 0 ]] || [[ ! $running -eq 0 ]] || [[ ! $finished -eq 0 ]] || [[ ! $failed_c -eq 0 ]] || [[ ! $accepted -eq 0 ]] || [[ ! $preparing -eq 0 ]] || [[ ! $queuing -eq 0 ]]; then
      sleep 15
    fi
  done

  log_success "All jobs done."
  echo
}

function process_condor()
{
  log_info "Processing datasets using HTCondor"

  local all=0
  local j
  local condor_state
  condor_state=$(condor_q)
  for j in $VAR_processing_jobs; do
    local current_all=var_${j}_all

    job_info "$j"

    declare "$current_all"=0 > /dev/null
    local definition
    definition=$(find "$OUTPUT_JOBS_DOWNLOAD" -type f -name 'TN_*.submit')
    declare "$current_all"="$(grep -c "tn_fill" "$definition")" > /dev/null
    all=$((all+${!current_all}))

    echo "Job count for '$j': ${!current_all}"

    local submission_path
    if [[ "$ANALYSIS_ENVIRONMENT" == "lxplus"* ]]; then
      submission_path="$ANALYSIS_TEMP_OUTPUT_DIR/$j"
    else
      submission_path="$OUTPUT_JOBS_DOWNLOAD"
    fi
    local count_curr downloaded_curr
    count_curr=$(echo "${condor_state}" | grep -c "_${ANALYSIS_NAME}_${j}_")
    downloaded_curr=$(find "$OUTPUT_JOBS_DOWNLOAD" -path "*_${ANALYSIS_NAME}_${j}_*/SUCCESS" | wc -l)
    count_curr=$((count_curr+downloaded_curr))
    if [[ $count_curr -eq 0 ]]; then
      pushd "$submission_path" > /dev/null || exit
      condor_submit "$definition"
      popd > /dev/null || exit
    elif [[ $OPT_resubmit -eq 1 ]]; then
      echo "Resubmitting jobs..."
      generate_sys_list
      for sys in $VAR_sys_list; do
        validate_output "$sys"
      done
      if [[ ! $failed ]]; then
        log_failure "No files need to be resubmitted"
        exit 21
      fi
      unset failed

      pushd "$submission_path" > /dev/null || exit
      condor_submit "$definition"
      popd > /dev/null || exit
    else
      echo "Already submitted"
    fi
  done

  echo "Total submitted jobs: $all"
  echo
  echo "done/running/idle/all/failed"
  echo

  local idle=0
  local running=0
  local downloaded=0
  local failed_c=0
  until [[ $downloaded -eq $all ]] && [[ $idle -eq 0 ]] && [[ $running -eq 0 ]] && [[ $failed_c -eq 0 ]] ; do
    idle=0
    running=0
    downloaded=0
    failed_c=0

    echo "Time: $(date '+%T')"

    condor_state=$(condor_q)

    for j in $VAR_processing_jobs; do
      local current_all=var_${j}_all
      local cluster_status
      cluster_status=$(echo "$condor_state" | grep "_${ANALYSIS_NAME}_${j}_")

      job_info "$j"

      local idle_curr running_curr done_curr downloaded_curr failed_curr
      idle_curr=$(echo "$cluster_status" | awk '{print $7}')
      if [[ $idle_curr = "" ]] || [[ $idle_curr = "_" ]]; then idle_curr=0; fi
      running_curr=$(echo "$cluster_status" | awk '{print $6}')
      if [[ $running_curr = "" ]] || [[ $running_curr = "_" ]]; then running_curr=0; fi
      done_curr=$(echo "$cluster_status" | awk '{print $5}')
      if [[ $done_curr = "" ]] || [[ $done_curr = "_" ]]; then done_curr=0; fi
      downloaded_curr=$(find "$OUTPUT_JOBS_DOWNLOAD" -path "*_${ANALYSIS_NAME}_${j}_*/SUCCESS" | wc -l)
      failed_curr=$(find "$OUTPUT_JOBS_DOWNLOAD" -path "*_${ANALYSIS_NAME}_${j}_*/FAILED" | wc -l)

      echo "$j: $downloaded_curr/$running_curr/$idle_curr/${!current_all}/$failed_curr"

      idle=$((idle+idle_curr))
      running=$((running+running_curr))
      downloaded=$((downloaded+downloaded_curr))
      failed_c=$((failed_c+failed_curr))
    done

    echo "Total progress: $downloaded/$running/$idle/$all/$failed_c"
    echo

    if [[ ! $downloaded -eq $all ]] || [[ ! $idle -eq 0 ]] || [[ ! $running -eq 0 ]] || [[ ! $failed_c -eq 0 ]]; then
      sleep 15
    fi
  done

  log_success "All jobs done."
  echo
}

function process_slurm()
{
  log_info "Processing datasets using Slurm"

  local all=0
  local j
  local slurm_state
  slurm_state=$(squeue --me --array --format="%.18i %.96j %.8T")

  for j in $VAR_processing_jobs; do
    job_info "$j"

    local definition definitions defname
    definitions=$(find "$OUTPUT_JOBS/definitions" -type f)
    for definition in $definitions; do
      defname="${definition//$OUTPUT_JOBS\/definitions\//}"
      defname="${defname//\.sbatch/}"

      local current_all=var_${defname}_all
      declare "$current_all"="$(find "$OUTPUT_JOBS_DOWNLOAD" -mindepth 1 -maxdepth 1 -type d -name "${defname}_job_*" | wc -l)" > /dev/null
      all=$((all+${!current_all}))

      echo "Job count for '$defname': ${!current_all}"

      local count_curr downloaded_curr
      count_curr=$(echo "${slurm_state}" | grep -c "${defname}")
      downloaded_curr=$(find "$OUTPUT_JOBS_DOWNLOAD" -path "*${defname}_job_[0-9]*/SUCCESS" | wc -l)
      count_curr=$((count_curr+downloaded_curr))
      if [[ $count_curr -eq 0 ]]; then
        pushd "$OUTPUT_JOBS_DOWNLOAD" > /dev/null || exit
        sbatch --array="1-${!current_all}" "$definition"
        popd > /dev/null || exit
      else
        echo "Already submitted"
      fi
    done
  done

  echo "Total submitted jobs: $all"
  echo

  local idle=0
  local running=0
  local downloaded=0
  local failed_c=0
  until [[ $downloaded -eq $all ]] && [[ $idle -eq 0 ]] && [[ $running -eq 0 ]] && [[ $failed_c -eq 0 ]] ; do
    idle=0
    running=0
    downloaded=0
    failed_c=0

    echo "Time: $(date '+%T')"

    slurm_state=$(squeue --me --array --format="%.18i %.96j %.8T")

    for j in $VAR_processing_jobs; do
      job_info "$j"

      for definition in $definitions; do
        defname="${definition//$OUTPUT_JOBS\/definitions\//}"
        defname="${defname//\.sbatch/}"

        local current_all=var_${defname}_all
        local cluster_status
        cluster_status=$(echo "$slurm_state" | grep -w "${defname}")

        local idle_curr running_curr downloaded_curr failed_curr
        idle_curr=$(echo "$cluster_status" | grep -c "PENDING")
        running_curr=$(echo "$cluster_status" | grep -c "RUNNING")
        downloaded_curr=$(find "$OUTPUT_JOBS_DOWNLOAD" -path "*${defname}_job_[0-9]*/SUCCESS" | wc -l)
        failed_curr=$(find "$OUTPUT_JOBS_DOWNLOAD" -path "*${defname}_job_[0-9]*/FAILED" | wc -l)

        echo "$defname: $downloaded_curr/$running_curr/$idle_curr/${!current_all}/$failed_curr"

        idle=$((idle+idle_curr))
        running=$((running+running_curr))
        downloaded=$((downloaded+downloaded_curr))
        failed_c=$((failed_c+failed_curr))
      done
    done

    echo "Total progress: $downloaded/$running/$idle/$all/$failed_c"
    echo

    if [[ ! $downloaded -eq $all ]] || [[ ! $idle -eq 0 ]] || [[ ! $running -eq 0 ]] || [[ ! $failed_c -eq 0 ]]; then
      sleep 15
    fi
  done

  log_success "All jobs done."
  echo
}

function run_local()
{
  log_info "Executing ${1//$OUTPUT_JOBS\/definitions\//}"

  pushd "$1" > /dev/null || exit

  if [[ -f hist.root ]]; then
    echo "  Already done."
  else
    ./run.sh
  fi

  popd > /dev/null || exit
}

function process_local() {
  log_info "Processing datasets locally"

  local list=""
  local j
  for j in $VAR_processing_jobs; do
    job_info "$j"

    list="$list $(find "$OUTPUT_JOBS/definitions" -mindepth 1 -maxdepth 1 -type d -iname "TN_${ANALYSIS_NAME}*")"
  done

  # shellcheck disable=SC1090
  source "$PRLL_SOURCE"
  prll run_local $list

  for j in $VAR_processing_jobs; do
    job_info "$j"

    local download
    download=$(find "$OUTPUT_JOBS/definitions" -mindepth 1 -maxdepth 1 -type d -iname "TN_${ANALYSIS_NAME}*")

    for d in $download; do
      local out="$OUTPUT_JOBS_DOWNLOAD/${d/$OUTPUT_JOBS\/definitions\//}"

      mkdir -p "$out"
      cp "$d/hist.root" "$out"
    done
  done

  log_success "All jobs done."
}
