#
# Environment configuration file setting up the installed project.
#

# Set up the ROOT installation:
export PYTHONPATH=/usr/local/lib

# Set up the TNAnalysis installation:
source /opt/TNAnalysis/setup.sh

if [[ $TNANALYSIS_SETUP_ERROR -eq 0 ]]; then
  echo "Configured TNAnalysis from: $TNANALYSIS"

  # Set up the prompt:
  export PS1='\[\033[01;35m\][bash]\[\033[01;31m\][\u TNAnalysis-$TNANALYSIS_VERSION]\[\033[01;34m\]:\W >\[\033[00m\] ';
fi
