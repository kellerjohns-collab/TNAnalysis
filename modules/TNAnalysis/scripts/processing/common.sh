declare -A EVENT_COUNT_MAP

if [[ -f "$INPUT_PATH/EVENT_COUNT_MAP.sh" ]]; then
  source "$INPUT_PATH/EVENT_COUNT_MAP.sh"
fi

function get_event_count() {
  local input="${INPUT_PATH}/$1.root"
  local inputInfo="${INPUT_PATH}/counts/$1"

  if [[ "${EVENT_COUNT_MAP[$1]}" != "" ]]; then
    echo "${EVENT_COUNT_MAP[$1]}"
  elif [[ -f "$inputInfo" ]]; then
    EVENT_COUNT_MAP[$1]=$(head -n 1 "$inputInfo")
    echo "${EVENT_COUNT_MAP[$1]}"
  else
    if [[ $ANALYSIS_DIRECT_IO -eq 1 ]] || [[ $ANALYSIS_DIRECT_IO_RUCIO -eq 1 ]]; then
      input=$(cat "$input")
    fi
    tn_jobs "$input" "0" "$inputInfo" > /dev/null
    EVENT_COUNT_MAP[$1]=$(head -n 1 "$inputInfo")
    echo "${EVENT_COUNT_MAP[$1]}"
  fi
}

function get_job_count() {
  local event_count job_count N
  job_count=$JOB_events_per_job
  if [[ -n ${2+x} ]]; then
    job_count=$2
  fi
  event_count=$(get_event_count "$1")

  ((N=(event_count+job_count-1)/job_count))

  echo "$N"
}

function get_systematics_trees() {
  local tree trees trees_out VAR_representative_metadata
  if [[ "$1" = "Theory" ]] || [[ "$1" = "HeavyFlavour" ]] || [[ "$1" = "WMassVar" ]] || [[ "$1" = "StressTest" ]] || [[ "$1" = "GEN_"* ]]; then
    echo "$1"
  else
    config="$OUTPUT_BASE/config.json"
    if [[ -n ${2+x} ]]; then
      config="$2/config.json"
    fi
    job_representative_metadata
    trees=$(tn_dump_systematics "$config" "$VAR_representative_metadata" "default" "$1")
    for tree in $trees; do
      trees_out="$trees_out $1.$tree"
    done
    echo "$trees_out"
  fi
}
