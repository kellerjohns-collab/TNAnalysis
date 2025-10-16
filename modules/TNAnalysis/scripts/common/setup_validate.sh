#
# Validate setup
#

TNANALYSIS_SETUP_ERROR=0

if [[ -z ${ANALYSIS_NAME+x} ]]; then
  log_error "Analysis name (ANALYSIS_NAME) is not defined"
  TNANALYSIS_SETUP_ERROR=1
fi

if [[ -z ${ANALYSIS_OUTPUT_DIR+x} ]]; then
  log_error "Analysis workspace (ANALYSIS_OUTPUT_DIR) is not defined"
  TNANALYSIS_SETUP_ERROR=1
elif [[ "${ANALYSIS_OUTPUT_DIR: -1}" == "/" ]]; then
  log_error "Analysis workspace (ANALYSIS_OUTPUT_DIR) should not end with a trailing slash '/'"
  TNANALYSIS_SETUP_ERROR=1
fi

if [[ -n ${ANALYSIS_FIT_DIR+x} ]] && [[ "${ANALYSIS_FIT_DIR: -1}" == "/" ]]; then
  log_error "Analysis fit workspace (ANALYSIS_FIT_DIR) should not end with a trailing slash '/'"
  TNANALYSIS_SETUP_ERROR=1
fi

if [[ -z ${ANALYSIS_NTUPLES_DIR+x} ]]; then
  log_error "Ntuples directory (ANALYSIS_NTUPLES_DIR) is not defined"
  TNANALYSIS_SETUP_ERROR=1
elif [[ ! -d "$ANALYSIS_NTUPLES_DIR" ]] && [[ ! "$ANALYSIS_NTUPLES_DIR" =~ "root://" ]]; then
  log_error "Ntuples directory (ANALYSIS_NTUPLES_DIR) does not exist"
  TNANALYSIS_SETUP_ERROR=1
elif [[ "${ANALYSIS_NTUPLES_DIR: -1}" == "/" ]]; then
  log_error "Ntuples directory (ANALYSIS_NTUPLES_DIR) should not end with a trailing slash '/'"
  TNANALYSIS_SETUP_ERROR=1
fi

if [[ -z ${ANALYSIS_SYSTEMATICS_METADATA+x} ]]; then
  log_error "Representative MC metatada (ANALYSIS_SYSTEMATICS_METADATA) is not defined"
  TNANALYSIS_SETUP_ERROR=1
fi

if [[ -n ${ANALYSIS_DEFAULT_PROCESSING_TYPE+x} ]] && [[ "${ANALYSIS_DEFAULT_PROCESSING_TYPE}" != "local" ]] && [[ "${ANALYSIS_DEFAULT_PROCESSING_TYPE}" != "act" ]] && [[ "${ANALYSIS_DEFAULT_PROCESSING_TYPE}" != "condor" ]] && [[ "${ANALYSIS_DEFAULT_PROCESSING_TYPE}" != "slurm" ]]; then
  log_error "Default processing type (ANALYSIS_DEFAULT_PROCESSING_TYPE) is not recognised. Use 'act', 'condor', 'slurm' or 'local'."
  TNANALYSIS_SETUP_ERROR=1
fi

export TNANALYSIS_SETUP_ERROR
