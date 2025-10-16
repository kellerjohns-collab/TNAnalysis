# Mandatory configuration
# No variables should end with a trailing slash ('/')!
export ANALYSIS_NAME="Example" # Name of the analysis configuration
export ANALYSIS_OUTPUT_DIR="OUTPUT FOLDER" # Working directory
export ANALYSIS_NTUPLES_DIR="NTUPLES LOCATION" # Ntuples location
export ANALYSIS_BUILD_DIR="BUILD DIR" # Folder of the build directory or installation
export ANALYSIS_SYSTEMATICS_METADATA="REPRESENTATIVE_METADATA" # Representative metadata for MC

# Optional configuration
# export ANALYSIS_ENVIRONMENT="lxplus_espresso" # Analysis environment to use ("lxplus" only for now) followed by "_jobflavour" for condor submission duration (https://batchdocs.web.cern.ch/local/submit.html)
# export ANALYSIS_TEST_SAMPLE="sample" # Test sample for quick testing
# export ANALYSIS_FIT_DIR="FIT FOLDER" # Folder for the fit results
# export ANALYSIS_CONTAINER="CONTAINER" # Container for running on the batch system
# export ANALYSIS_DIRECT_IO=1 # Enable direct I/O
# export ANALYSIS_DIRECT_IO_RUCIO=1 # Enable direct I/O with rucio
# export ANALYSIS_DEFAULT_PROCESSING_TYPE="condor" # Default processing type
# export ANALYSIS_PROCESSING_VENV="VENV DIR" # Folder of aCT virtual environment
# export ANALYSIS_PRODUCTION_VERSION="DileptonLight.v3" # Production version for running on the grid
# export ANALYSIS_DCACHE_PREFIX="DCACHE URL" # dcache prefix for code upload when using aCT
# export ANALYSIS_TRUTH_MODE=1 # Enable specific truth modes (1 = AllMC, 2 = FakeOnly)
# export ANALYSIS_TEMP_OUTPUT_DIR="OUTPUT DIR" # Temporary output dir for some processing systems
# export ANALYSIS_X509_USER_PROXY="x509up_uXXXXX" # Grid proxy name for file authentication (direct I/O only)

source $ANALYSIS_BUILD_DIR/*/setup.sh
