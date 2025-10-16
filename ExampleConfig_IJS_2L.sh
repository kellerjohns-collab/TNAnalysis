# Mandatory configuration
# No variables should end with a trailing slash ('/')!
export ANALYSIS_NAME="ttHcc" # Name of the analysis configuration
export ANALYSIS_OUTPUT_DIR="/data0/tadej/analysis/ttHcc/results_v1" # Working directory
export ANALYSIS_NTUPLES_DIR="/ceph/grid/home/atlas/tadej/ntuples/EnhancedCPToolkit/v1/FullNominal" # Ntuples location
export ANALYSIS_BUILD_DIR="/data0/tadej/analysis/ttHcc/build" # Folder of the build directory or installation
export ANALYSIS_SYSTEMATICS_METADATA="/ceph/grid/home/atlas/tadej/ntuples/EnhancedCPToolkit/v1/FullNominal/metadata/ttbar_inclusive_MC.root" # Representative metadata for MC

# Optional configuration
export ANALYSIS_TEST_SAMPLE="ttH_MC"
export ANALYSIS_CONTAINER="/cvmfs/atlas.cern.ch/repo/containers/fs/singularity/x86_64-almalinux9" # Container for running on the batch system
export ANALYSIS_DIRECT_IO=1 # Enable direct I/O
export ANALYSIS_DIRECT_IO_RUCIO=1 # Enable direct I/O with rucio
export ANALYSIS_DEFAULT_PROCESSING_TYPE="act" # Default processing type
export ANALYSIS_PRODUCTION_VERSION="SeeSawNominal.v1" # Production version for running on the grid
export ANALYSIS_DCACHE_PREFIX="davs://dcache.sling.si:2880/atlas/tadej" # dcache prefix for code upload when using aCT
export ANALYSIS_TRUTH_MODE=1 # Enable specific truth modes (1 = AllMC, 2 = FakeOnly)
export ANALYSIS_X509_USER_PROXY="x509up_u3407" # Grid proxy name for file authentication (direct I/O only)

source $ANALYSIS_BUILD_DIR/*/setup.sh
