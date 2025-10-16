# ttHccAnalysis

Please use [TNAnalysis README](https://gitlab.cern.ch/tadej/TNAnalysis/-/blob/main/README.md?ref_type=heads)
but replace the repository with ttHccAnalysis one.

Note that ROOT 6.36.02 and LCG 108 are used in the analysis.

## Quick setup

This repository uses [Git submodules](https://git-scm.com/book/en/v2/Git-Tools-Submodules).
To clone, use

```shell
git clone ssh://git@gitlab.cern.ch:7999/atlas-physics/higp/bcquarks/ttHcc/histogramming/ttHccAnalysis.git --recursive
```

To update the repository an additional command is needed besides the usual pull

```shell
git pull --rebase
git submodule update --recursive
```

CMake, Python 3 and ROOT (6.36.02) are required.
You should **always** make an out-of-source build!

On RedHat Enterprise Linux 9, AlmaLinux 9 or similar run

```shell
lsetup "views LCG_108 x86_64-el9-gcc15-opt"
```

After the environment is setup, you can build the code with

```shell
mkdir build && cd build
cmake ../<repository_clone>
make -j$(ncore)
```

Copy the `ExampleConfig.sh` file setting the analysis name, build directory,
ntuples directory and output directory.
Note that the analysis name will be added to the output directory so
multiple analyses can be run with the same output directory.

The working environment always need to be setup

```shell
source MyConfig.sh
```

## Direct I/O setup

Direct I/O setup is useful to prevent redundant ntuples downloading if you have
grid storage together with your local cluster.

**It is very important to replicate the ntuples to your local storage
and not read them from some "random" location where they are already available.**

The list of ntuples is available [here](data/).

### Setting up file access

For metadata files, run

```shell
lsetup rucio
setup_direct_io_metadata --location <RSE> SelectTwoLeptons
```

where `SelectTwoLeptons` is one of the preselection jobs.
This will set up fake ROOT files containing direct links to the metadata ROOT
files under `$ANALYSIS_NTUPLES_DIR/metadata`. These links can be inspected
by simply doing `cat <fileName>.root`.

Setting up remote access for ntuples is very similar to the metadata setup.

```shell
setup_direct_io --location <RSE> SelectTwoLeptons
```

This will set up fake ROOT files containing direct links to the ntuples under
`$ANALYSIS_NTUPLES_DIR`.

### Preprocessing input

The last step is to preprocess the input files and cache file sizes for more
efficient processing. This is done by running

```shell
preprocess_inputs SelectTwoLeptons
```

where `SelectTwoLeptons` is again a job configured to run on all samples.
The command will create new files in `$ANALYSIS_NTUPLES_DIR/counts` containing
the number of events in the respective ROOT files with the same name.
This information is later used during submission to make jobs of similar sizes.
Three more files are then created in `$ANALYSIS_NTUPLES_DIR`:
`EVENT_COUNT_MAP.sh`, `REMOTE_FILE_MAP.sh` and `REMOTE_FILE_MAP_RUCIO.sh`.
These files combine the contents of all files created so far into single bash
scripts for faster loading directly via sourcing.

## Quick aCT documentation

ARC Control Tower (aCT) is a system for submitting and managing payloads on ARC
(and other) Computing Elements. It is used to submit jobs on sites in Slovenia.

### aCT config

Common aCT config is provided in
[`config/act-client/config.yaml`](config/act-client/config.yaml).
To use it, copy the file to `~/.config/act-client/config.yaml`.

aCT is deeply integrated into TNAnalysis but it has to be used with at least
`ANALYSIS_DIRECT_IO_RUCIO` enabled as otherwise the inputs will not be
available to the jobs.

### aCT setup

TNAnalysis now handles its own Python virtual environment and aCT client installation.
It should be set up automatically when you first setup the analysis environment

Note that you should always enter the analysis environment **after** you setup
the LCG environment.

### aCT commands

The main submission is done fully by TNAnalysis but if something goes wrong
it is useful to inspect the jobs directly.

The command `act` is available in `PATH` as the virtual environment is activated.
If set in config, it is activated automatically.

Grid proxy is required for all commands. You propagate it to the system using
`act proxy`. Note that it is recommended to be in `/atlas/si` group and make
the proxy with it active using
`voms-proxy-init --valid 96:0 --voms atlas:/atlas/si` (in a separate terminal).

Most commands accept either job ID using `-i <ID>` or a full list is toggled
using `-a` and can be filtered by job name using `-n <NAME>` (partial match is
also available). Please consult the help for each command.

The following commands are useful:

- `act stat` - list all jobs and their statuses
   A less verbose column list is `act stat -a --client id,jobname --arc State,arcstate`
- `act cat` - show job log (works also while job is running)
- `act kill` - kill selected jobs
- `act clean` - clean selected jobs, mainly used after killing
- `act resub` - resubmit selected jobs if failed due to a glitch
- `act get --noclean` - get the output of selected jobs without cleaning the job
