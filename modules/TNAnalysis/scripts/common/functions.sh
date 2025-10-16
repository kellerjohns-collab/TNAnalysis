#
# Common functions
#

function get_global_config() {
  eval "$("$TNANALYSIS_PYTHON" "$SCRIPTS_DIR/python/shell_global.py" | tail -n +2)"
}

function generate_config() {
  "$TNANALYSIS_PYTHON" "$SCRIPTS_DIR/python/generate_config.py" "$1" -o "$2" --scale "$OPT_event_scale"
}

function generate_xsections() {
  local input_xsec="$TNANALYSIS/data/xsec.json"

  # shellcheck disable=SC2154
  if [[ -n ${OPT_custom_xsec+x} ]]; then
    input_xsec="$OPT_custom_xsec"
  fi

  if [[ -f $TNANALYSIS/python/$ANALYSIS_NAME/xsec.json ]]; then
    if ! "$TNANALYSIS_PYTHON" "$SCRIPTS_DIR/python/merge_xsec.py" "$input_xsec" "$TNANALYSIS/python/$ANALYSIS_NAME/xsec.json" -o "$1"; then
      log_error "analysis/$ANALYSIS_NAME/xsec.json is not in the right format. It must include 'dsid' and 'xsec' key for each sample or just a plain number."
      exit 1
    fi
  else
    cat "$input_xsec" > "$1"
  fi
}

function load_inputs() {
  local INPUT_SAMPLE=$1

  # shellcheck source=data/inputs.sh
  source "$TNANALYSIS/data/inputs.sh"

  if [[ "$CMD_SCRIPT" == "process_grid" || "$CMD_SCRIPT" == "setup_direct_io" || "$CMD_SCRIPT" == "setup_direct_io_metadata" ]]; then
    if [[ $OPT_input_truth -eq 1 ]]; then
      # shellcheck source=data/grid_inputs_truth.sh
      source "$TNANALYSIS/data/grid_inputs_truth.sh"
    else
      # shellcheck source=data/grid_inputs.sh
      source "$TNANALYSIS/data/grid_inputs.sh"
    fi
  fi
}

function join_by() {
  local d=$1; shift; local f=$1; shift; printf %s "$f" "${@/#/$d}";
}
