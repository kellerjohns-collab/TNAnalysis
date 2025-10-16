#
# Setup the working environment
#

# Bash location
SETUP_LOCATION=${BASH_SOURCE[0]}
# Zsh fallback
if [[ -z ${BASH_SOURCE[0]+x} ]]; then
  SETUP_LOCATION=${(%):-%N}
  ZSH_COMPLETIONS=1
fi

TNANALYSIS=$(cd "$(dirname "${SETUP_LOCATION}")" && pwd)
TNANALYSIS_VERSION=$(cat "$TNANALYSIS/VERSION")

# shellcheck disable=1091
source "$TNANALYSIS/installation.sh"
# shellcheck disable=1091
source "$TNANALYSIS/platform.sh"
# shellcheck disable=1091
source "$TNANALYSIS/python.sh"
# shellcheck source=scripts/common/logging.sh
source "$TNANALYSIS/scripts/common/logging.sh"
# shellcheck source=scripts/common/setup_validate.sh
source "$TNANALYSIS/scripts/common/setup_validate.sh"

# do the setup only if valid
if [[ $TNANALYSIS_SETUP_ERROR -eq 0 ]]; then

export ANALYSIS_CURRENT_DIR="$ANALYSIS_OUTPUT_DIR/$ANALYSIS_NAME"
if [[ ${ANALYSIS_TRUTH_MODE} -eq 2 ]]; then
  export ANALYSIS_CURRENT_DIR="${ANALYSIS_CURRENT_DIR}_composition"
fi
if [[ -z ${ANALYSIS_DEFAULT_PROCESSING_TYPE+x} ]]; then
  export ANALYSIS_DEFAULT_PROCESSING_TYPE="local"
fi

echo "${color_blue}TNAnalysis ${TNANALYSIS_VERSION}${color_reset_all}"
log_info "Setting up analysis '$ANALYSIS_NAME'"
echo
if [[ -n ${ANALYSIS_ENVIRONMENT+x} ]]; then
  echo "Using environment: $ANALYSIS_ENVIRONMENT"
fi
echo "Using TNAnalysis from: $TNANALYSIS"
echo "Using TNAnalysis source directory: $TNANALYSIS_SOURCE_DIR"
echo "Using platform: $TNANALYSIS_LCG_PLATFORM / $TNANALYSIS_LCG_VERSION / ROOT $TNANALYSIS_ROOT_VERSION_GRID"
if [[ -n ${ANALYSIS_CONTAINER+x} ]]; then
  echo "Using container: $ANALYSIS_CONTAINER"
fi
echo "Using working directory: $ANALYSIS_OUTPUT_DIR"
if [[ -n ${ANALYSIS_FIT_DIR+x} ]]; then
  echo "Using fit working directory: $ANALYSIS_FIT_DIR"
fi
echo "Using output directory: $ANALYSIS_CURRENT_DIR"
if [[ -n ${TMPDIR+x} ]]; then
  echo "Using temporary directory: $TMPDIR"
  export TNANALYSIS_TMPDIR="${TMPDIR}"
else
  export TNANALYSIS_TMPDIR="/tmp/$USER/TNAnalysis"
fi
echo "Using ntuples from: $ANALYSIS_NTUPLES_DIR"
echo "Using representative metadata from: $ANALYSIS_SYSTEMATICS_METADATA"
if [[ -n ${ANALYSIS_DCACHE_PREFIX+x} ]] && [[ -n ${ANALYSIS_PRODUCTION_VERSION+x} ]]; then
  echo "Using dcache prefix: ${ANALYSIS_DCACHE_PREFIX}/${ANALYSIS_PRODUCTION_VERSION}"
fi
if [[ -n ${ANALYSIS_DIRECT_IO+x} ]] && [[ ${ANALYSIS_DIRECT_IO} -eq 1 ]]; then
  echo "Using direct I/O: ${ANALYSIS_DIRECT_IO}"
fi
if [[ -n ${ANALYSIS_DIRECT_IO_RUCIO+x} ]] && [[ ${ANALYSIS_DIRECT_IO_RUCIO} -eq 1 ]]; then
  echo "Using direct I/O with Rucio: ${ANALYSIS_DIRECT_IO_RUCIO}"
fi
echo "Using default processing type: $ANALYSIS_DEFAULT_PROCESSING_TYPE"
if [[ "$ANALYSIS_ENVIRONMENT" == "lxplus"* ]]; then
  if [[ -z ${ANALYSIS_TEMP_OUTPUT_DIR+x} ]]; then
    log_error "Please set ANALYSIS_TEMP_OUTPUT_DIR on lxplus that points to AFS"
    return
  fi

  if [[ "$ANALYSIS_ENVIRONMENT" == *"_"* ]]; then
    echo "Using HTCondor JobFlavour = ${ANALYSIS_ENVIRONMENT#*_}"
  else
    echo "No Analysis JobFlavour detected, using default JobFlavour = \"espresso\""
  fi
fi
if [[ -n ${ANALYSIS_TRUTH_MODE+x} ]] && [[ ${ANALYSIS_TRUTH_MODE} -eq 1 || ${ANALYSIS_TRUTH_MODE} -eq 2 ]]; then
  echo "Using truth mode: ${ANALYSIS_TRUTH_MODE}"
fi
if [[ -n ${ANALYSIS_TEST_SAMPLE+x} ]]; then
  echo "Using test sample: $ANALYSIS_TEST_SAMPLE"
fi
echo

if [[ ":$PATH:" != *":$TNANALYSIS/bin:"* ]];
then
  export PATH="$TNANALYSIS/bin:$PATH"
  echo "Added '\$TNANALYSIS/bin' to \$PATH"
fi

if [[ ":$LD_LIBRARY_PATH:" != *":$TNANALYSIS/lib:"* ]];
then
  export LD_LIBRARY_PATH="$TNANALYSIS/lib:$LD_LIBRARY_PATH"
  echo "Added '\$TNANALYSIS/lib' to \$LD_LIBRARY_PATH"
fi

if [[ ":$PYTHONPATH:" != *":$TNANALYSIS/python:"* ]];
then
  export PYTHONPATH="$TNANALYSIS/python:$PYTHONPATH"
  echo "Added '\$TNANALYSIS/python' to \$PYTHONPATH"
fi

if [[ ":$ROOT_INCLUDE_PATH:" != *":$TNANALYSIS/include:"* ]];
then
  export ROOT_INCLUDE_PATH="$TNANALYSIS/include:$ROOT_INCLUDE_PATH"
  echo "Added '\$TNANALYSIS/include' to \$ROOT_INCLUDE_PATH"
fi

if [[ $ZSH_COMPLETIONS -eq 1 ]] && [[ ! ${fpath[(i)$TNANALYSIS/scripts/completions]} -le ${#fpath} ]]; then
  fpath+=("$TNANALYSIS/scripts/completions")
  compinit -u
  echo "Added '\$TNANALYSIS/scripts/completions' to \$fpath"
fi

# Virtual environment
export TNANALYSIS_VENV="$TNANALYSIS_SOURCE_DIR/.venv"
if [[ ! -d "$TNANALYSIS_VENV" ]]; then
  uv venv --python "$TNANALYSIS_PYTHON" "$TNANALYSIS_VENV" --quiet
  echo "Created virtual environment at $TNANALYSIS_VENV"
fi
if [[ -z ${VIRTUAL_ENV+x} ]]; then
  echo "Entering virtual environment at $TNANALYSIS_VENV"
  # shellcheck disable=1091
  source "$TNANALYSIS_VENV/bin/activate"
fi
if [[ "${VIRTUAL_ENV}" != "$TNANALYSIS_VENV" ]]; then
  log_error "Virtual environment at $TNANALYSIS_VENV is not activated as another one is already active."
  log_error "Please start in a clean shell or deactivate the other virtual environment."
  return
fi
TNANALYSIS_PYPROJECT="$TNANALYSIS_SOURCE_DIR/pyproject.toml"
if [[ ! -f "$TNANALYSIS_PYPROJECT" ]]; then
  TNANALYSIS_PYPROJECT="$TNANALYSIS_SOURCE_DIR/modules/TNAnalysis/pyproject.toml"
fi
uv sync --active --frozen --project "$TNANALYSIS_PYPROJECT"

# lhapdf
if [[ ! -d "/usr/local/share/LHAPDF" ]]; then
  LHAPDF_PATH=$(command -v lhapdf)
  LHAPDF_PATH=${LHAPDF_PATH//\/bin\/lhapdf/}
  export LHAPDF_DATA_PATH=/cvmfs/sft.cern.ch/lcg/external/lhapdfsets/current/:$LHAPDF_PATH/share/LHAPDF
fi

# macOS specifics
if [[ -d "/usr/local/opt/gnu-getopt/bin" && ":$PATH:" != *":/usr/local/opt/gnu-getopt/bin:"* ]];
then
  export PATH="/usr/local/opt/gnu-getopt/bin:$PATH"
  echo "Added '/usr/local/opt/gnu-getopt/bin' to \$PATH"
fi

# xrootd
if [[ -z ${X509_CERT_DIR+x} ]]; then
  export X509_CERT_DIR="/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase/etc/grid-security-emi/certificates"
fi

# prll
export PRLL_HELPER_PATH="$TNANALYSIS/bin"
export PRLL_SOURCE="$TNANALYSIS/scripts/setup/prll.sh"

# export the variables
export TNANALYSIS
export TNANALYSIS_VERSION

fi
# end of setup check

unset TNANALYSIS_SETUP_ERROR
