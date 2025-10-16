# TNAnalysis

[![pipeline status](https://gitlab.cern.ch/tadej/TNAnalysis/badges/master/pipeline.svg)](https://gitlab.cern.ch/tadej/TNAnalysis/commits/master)
[![coverage report](https://gitlab.cern.ch/tadej/TNAnalysis/badges/master/coverage.svg)](https://gitlab.cern.ch/tadej/TNAnalysis/commits/master)

A collection of ntuple-level analysis scripts.

## How to clone and update?

This repository uses [Git submodules](https://git-scm.com/book/en/v2/Git-Tools-Submodules).
To clone, use

```shell
git clone ssh://git@gitlab.cern.ch:7999/tadej/TNAnalysis.git --recursive
```

You should usually replace `TNAnalysis` with your analysis-specific repository.

To update the repository an additional command is needed besides the usual pull

```shell
git pull --rebase
git submodule update --recursive
```

In order to start working on the code you should fork `TNAnalysis`.
Then set your fork as `origin` and `TNAnalysis` as `upstream`.
Create a new branch and start coding. Once you are done open a merge request.

## Building & Running

CMake (3.11+) and ROOT (6.36.02) are required. Python3 is required.
Only RedHat Enterprise Linux 9, AlmaLinux OS 9 or similar are supported.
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

Copy the `ExampleConfig.sh` file setting the analysis name, build directory, ntuples directory
and output directory.
Note that the analysis name will be added to the output directory so
multiple analyses can be run with the same output directory.

The working environment always need to be setup

```shell
source MyConfig.sh
```

## Command Reference

_Note:_ TNAnalysis is migrating to a python-based command line interface.
It is currently experimental and only recommended for advanced users.
The command line interface is available in the `tnanalysis` command.
See `tnanalysis --help` for more information.

All of the commands accept one or multiple job names. For some, you can also additionally specify
specific sample names or systematics. Every command has a `-h`/`--help` switch to give you more
information. The full list of commands is available in the `help` command or below:

- `ntuples_merge <downloadPath> <searchTerm>` - merge ntuples
- `ntuples_merge_meta <downloadPath> <searchTerm>` - merge ntuples metadata
- `ntuples_merge_lite <downloadPath> <searchTerm>` - merge lite ntuples
- `setup_direct_io <job> -l <RSE>` - setup direct I/O from a RSE
- `setup_direct_io_metadata <job> -l <RSE>` - setup direct I/O for metadata from a RSE
- `list_samples <job>...` - lists all samples
- `list_systematics <job>...` - lists all systematics for a sample
- `preprocess_inputs <job>...` - preprocess inputs for faster first processing
- `process <job>...` - process inputs of chosen jobs; optional flags:
  - `-t`/`--type` - select processing type ('local', 'act', 'condor' or 'slurm')
  - `-i`/`--inputs` - select inputs to process
  - `-s`/`--systematics` - select systematics to run
- `process_grid <job>...` - process on the grid (experimental)
- `postprocess_theory <job>...` - postprocess theory histograms
- `cleanup <job>...` - cleanup job working directories (needed if `process` is interrupted)
- `plot <job>...` - plot actual histograms
- `plot_compare <job>...` - do samples comparison plots
- `plot_sys <job>...` - plot systematics
- `plot_predictions <job>...` - plot unfolded data and compare to predictions
- `plot_unfolding <job>...` - plot unfolding systematics and diagnostics plots
- `plot_fit* <job>...` - fit plotting
  - `plot_fit <job>...` - plot post-fit distributions
  - `plot_fit_allregions` - plot all regions yield summary
  - `plot_fit_sys` - plot systematics summary
  - `plot_fit_limits` - plot limits
- `calculate_fakes <job>...` - calculate fake factors
- `merge_fakes <job1> <job2> <job3>` - merge fake factors of `job1` and `job2` into `job3`
- `calculate_migration_matrix <job>...` - calculate migration matrix
- `unfolding <job>...` - run unfolding
- `export_histfitter <job>...` - export histograms for HistFitter
- `export_json <job>...` - export histograms as JSON
- `export_latex <job>...` - export latex tables
- `export_staterr <job>...` - export statistical uncertainties
- `compile` - run `make`/`ninja` from any location
- `test_run <job>...` - run a local test job

## The usual workflow

1. Make sure that all samples and corresponding cross-sections are available.
2. Process the inputs. Systematics you are interested in need to be ran all at once.
   Some examples:

- `process Signal ZJets`
- `process FakesElectron -i data`
- `process WJets_el -s FakeFactors`

3. Do additional calculations if needed (e.g. charge-flip, fake factors calculation).
4. Plot the results.
5. Export to HistFitter or latex if needed.

## Systematics workflow for unfolding

This documentation will assume the analysis region called `Signal`.

1. Ensure that local tests work well:

```shell
test_run Signal
test_run Signal -s EgammaCalibration
test_run Signal -s theory
```

2. Start processing the samples

If you process them for the first time, you should run

```shell
preprocess_inputs Signal
preprocess_inputs Signal --truth
```

This will create a new folder called `counts` in your ntuple directory for detector and truth level, respectively.
You have to do this once every time you add new samples.
It will create a text file with the number of events of a corresponding root file.

Now process all the systematics on the batch system, including the truth tree:

```shell
process Signal
process Signal -s detector
process Signal -s fakes
process Signal -s theory --scale 100
process Signal -s theory -i theory --scale 100

process Signal --truth
process Signal --truth -i theory
process Signal --truth -s theory --scale 100
process Signal --truth -s theory -i theory --scale 100
```

3. Postprocess modelling/theory systematics (do this each time the binning changes or you add new uncertainties):

```shell
postprocess_theory Signal
postprocess_theory Signal --truth
postprocess_theory Signal --truth -i theory --alternative
```

4. Do your favourite plot/export:

After completing all the steps above produce a set of plots.
Choose the plotting script from the command list above.
Some examples are

```shell
plot Signal -s all
plot_sys Signal -s theory
calculate_migration_matrix Signal -s EgammaCalibration
```

If you want to produce the final cross section plots run

```shell
calculate_migration_matrix Signal -s all
unfolding Signal -s all

plot_unfolding Signal -s all  # diagnostic plots
plot_predictions Signal # plot cross sections, including predictions
```

To obtain normalized cross sections set `unfoldingNormalized = True` in `analysis.py`.

## aCT setup

TNAnalysis now handles its own Python virtual environment and aCT client installation.
It should be set up automatically when you first setup the analysis environment

Note that you should always enter the analysis environment **after** you setup
the LCG environment.

## pre-commit setup

To help maintain consistent code style, you can install the pre-commit hook:

```shell
pipx install pre-commit
pre-commit install
```

Note that this has to run outside of the LCG environment due to environment conflicts.

## Copyright

Copyright 2023 Tadej Novak and TNAnalysis contributors

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

  <http://www.apache.org/licenses/LICENSE-2.0>

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
