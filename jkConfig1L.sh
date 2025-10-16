# Mandatory configuration
# No variables should end with a trailing slash ('/')!
export ANALYSIS_NAME="ttHcc" # Name of the analysis configuration
export ANALYSIS_OUTPUT_DIR="/eos/user/j/jkeller/TNoutput/v3" # Working directory
export ANALYSIS_NTUPLES_DIR="/eos/atlas/atlascerngroupdisk/phys-higp/BCQ/Run3/ttHcc/ntuples/v1/SingleLepton" # Ntuples location
export ANALYSIS_BUILD_DIR="/afs/cern.ch/user/j/jkeller/THC/code/build" # Folder of the build directory or installation
export ANALYSIS_SYSTEMATICS_METADATA="/eos/atlas/atlascerngroupdisk/phys-higp/BCQ/Run3/ttHcc/ntuples/v1/SingleLepton/metadata/ttbar_inclusive_MC.root" # Representative metadata for MC

# Optional configuration
export ANALYSIS_TEMP_OUTPUT_DIR="/afs/cern.ch/user/j/jkeller/THC/code/run"
export ANALYSIS_ENVIRONMENT="lxplus_longlunch" # Analysis environment to use
export ANALYSIS_TEST_SAMPLE="ttH_MC" # Test sample for quick testing
export ANALYSIS_DIRECT_IO=1 # Enable direct I/O
export ANALYSIS_DEFAULT_PROCESSING_TYPE="condor" # Default processing type
export ANALYSIS_PRODUCTION_VERSION="SeeSawNominal.v1" # Production version for running on the grid
export ANALYSIS_TRUTH_MODE=1 # Enable specific truth modes (1 = AllMC, 2 = FakeOnly)

source $ANALYSIS_BUILD_DIR/*/setup.sh
