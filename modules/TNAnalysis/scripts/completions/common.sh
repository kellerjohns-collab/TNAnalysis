__TN_jobs() {
  setopt shwordsplit

  local GLOB_all_jobs GLOB_wildcard_jobs

  jobs=(all)

  eval "$("$TNANALYSIS_PYTHON" "$TNANALYSIS/scripts/python/shell_global.py" | tail -n +2)"
  for j in $GLOB_wildcard_jobs; do
    jobs+=("$j")
  done

  local f files job
  files=$(find "$TNANALYSIS/python/$ANALYSIS_NAME" -name '*.py')
  for f in $files; do
    if [[ -f ${f//\.cpp/\.sh} ]]; then
      job=${f[(ws:/:)-1]}
      job=${job//\.py/}

      if [[ "$job" == "__init__" ]] || [[ "$job" == "analysis" ]] || [[ "$job" == "common" ]] || [[ "$job" == "OS" ]] || [[ "$job" == "SS" ]]; then
        continue;
      fi

      jobs+=("$job")
    fi
  done
}

__TN_input() {
  setopt shwordsplit

  local job GLOB_all_jobs GLOB_wildcard_jobs SAMPLES_MC SAMPLES_MC_THEORY SAMPLES_MC_CROSSSECTION SAMPLES_MC_ID_OVERRIDE SAMPLES_THEORY SAMPLES_SIGNAL SAMPLES_UNFOLDING SAMPLES_UNFOLDING_MC JOB_events_per_job JOB_fakes JOB_no_data JOB_PDF4LHC JOB_fakes_model
  local INPUT_FAKEINFO INPUT_STRESS INPUT_TTBAR_HF INPUT_TTBAR_HF_FORCE

  job=${line[1]}

  eval "$("$TNANALYSIS_PYTHON" "$TNANALYSIS/scripts/python/shell_job.py" "$job" 1 | tail -n +2)"

  local m s t
  local input=(all data mc signal)
  for m in $SAMPLES_MC; do
    input+=("$m")
  done
  for t in $SAMPLES_THEORY; do
    input+=("$t")
  done
  for s in $SAMPLES_SIGNAL; do
    input+=("$s")
  done

  unsetopt shwordsplit
}

__TN_systematics() {
  systematics=(
    "Nominal: run without any systematics applied"
    "JESCalibration: jet energy scale calibration systematics"
    "JERCalibration: jet energy resolution calibration systematics"
    "JetEfficiency: jet MC efficiency scale factors systematics"
    "FTagEfficiency: flavour tagging scale factors systematics"
    "EgammaCalibration: e/gamma calibration systematics"
    "ElectronEfficiency: electron MC efficiency scale factors systematics"
    "MuonCalibration: muon calibration systematics"
    "MuonEfficiency: muon MC efficiency scale factors systematics"
    "MET: missing transverse energy systematics"
    "PileUp: pile-up reweighting systematics"
    "FakeFactors: fake factors systematics"
    "Theory: theory systematics"
    "HeavyFlavour: heavy flavour systematics"
    "WMassVar: W mass variation systematics"
    "StressTest: Unfolding stress tests variations"
  )
}
