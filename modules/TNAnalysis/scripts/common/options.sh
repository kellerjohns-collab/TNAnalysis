#
# Parse command line options
#

getopt --test > /dev/null
if [[ $? -ne 4 ]]; then
  log_error "$(getopt --test) failed in this environment."
  exit 1
fi

# general options
OPT_disable_signal=0
OPT_enable_fit=0
OPT_enable_scaling=0
OPT_enable_significance=0
OPT_enable_archive=0
OPT_event_scale=1
OPT_input_sample=all
OPT_input_truth=0
OPT_resubmit=0
OPT_dry_run=0
OPT_task_mode=Nominal
OPT_task_ttbar_reweighting=0
OPT_plotting_nopub=0
OPT_plotting_signal_overlay=0
OPT_plotting_unfolded=0
OPT_recast=0
OPT_systematics=Nominal
OPT_grid_destination=""
OPT_grid_location=""
OPT_run_cmake=0
OPT_test=0

opt_short=h
opt_long=help
if [[ $TASK_INPUT_REQUIRED -eq 1 ]]; then
  opt_short=$opt_short,i:
  opt_long=$opt_long,input:
fi
if [[ $TASK_SYSTEMATICS_REQUIRED -eq 1 ]]; then
  opt_short=$opt_short,s:
  opt_long=$opt_long,systematics:
fi

if [[ "$CMD_SCRIPT" == "process" ]]; then
  opt_short=$opt_short,t:,x:
  opt_long=$opt_long,type:,xsec:,scale:,truth,ttbar-rew,dry-run,resubmit
  EXTRA_HELP=$'  -t, --type TYPE       processing type, \'act\', \'arcrunner\', \'batch\' or \'local\'\n  -x, --xsec FILE       custom x-sections file\n      --scale NUMBER    divide job size by number\n      --truth           truth tree mode\n      --ttbar-rew       do ttbar reweighting\n      --dry-run         dry run\n      --resubmit        resubmit failed jobs'
elif [[ "$CMD_SCRIPT" == "process_grid" ]]; then
  opt_short=$opt_short,r:,x:,d:
  opt_long=$opt_long,revision:,xsec:,destination:,dry-run,test
  EXTRA_HELP=$'  -r, --revision REV    task revision\n  -x, --xsec FILE       custom x-sections file\n  -d, --destination     grid destination\n      --dry-run         dry run\n      --test            run as a test'
elif [[ "$CMD_SCRIPT" == "setup_direct_io" ]] || [[ "$CMD_SCRIPT" == "setup_direct_io_metadata" ]]; then
  opt_short=$opt_short,l:
  opt_long=$opt_long,location:,truth
  EXTRA_HELP=$'  -l, --location RSE    dataset location\n      --truth           truth tree mode'
elif [[ "$CMD_SCRIPT" == "rucio_download" ]] || [[ "$CMD_SCRIPT" == "rucio_upload" ]]; then
  opt_short=$opt_short,l:,r:
  opt_long=$opt_long,location:,revision:
  EXTRA_HELP=$'  -l, --location RSE    dataset location\n  -r, --revision REV    revision'
elif [[ "$CMD_SCRIPT" == "check_xsections" ]]; then
  opt_short=$opt_short,x:
  opt_long=$opt_long,xsec:
  EXTRA_HELP=$'  -x, --xsec FILE       custom x-sections file'
elif [[ "$CMD_SCRIPT" == "export_histfitter" ]]; then
  opt_long=$opt_long,recast,no-signal
  EXTRA_HELP=$'  --no-signal           do not export signal\n  --recast              run in recast mode\n'
elif [[ "$CMD_SCRIPT" == "export_json" ]]; then
  opt_long=$opt_long,no-signal
  EXTRA_HELP=$'  --no-signal           do not export signal\n'
elif [[ "$CMD_SCRIPT" == "export_staterr" ]]; then
  opt_long=$opt_long,no-signal
  EXTRA_HELP=$'  --no-signal           do not export signal\n'
elif [[ "$CMD_SCRIPT" == "plot" ]]; then
  opt_short=$opt_short,m:,o,f,a
  opt_long=$opt_long,mode:,overlay,fit,significance,scale,no-pub,archive,truth
  EXTRA_HELP=$'  -m, --mode MODE       plot mode, \'nominal/nom\' or \'systematics/syst\'\n  -o, --overlay         overlay signal\n  -f, --fit             enable fit\n      --scale           enable scaling\n      --significance    plot signal significance\n      --no-pub          do not add publication label\n  -a, --archive         generate metadata and more formats\n      --truth           truth tree mode'
elif [[ "$CMD_SCRIPT" == "plot_fit" ]] || [[ "$CMD_SCRIPT" == "calculate_fakes" ]]; then
  opt_long=$opt_long,no-pub
  EXTRA_HELP=$'      --no-pub          do not add publication label'
elif [[ "$CMD_SCRIPT" == "calculate_migration_matrix" ]]; then
  opt_short=$opt_short,f
  opt_long=$opt_long,fit,no-pub
  EXTRA_HELP=$'  -f, --fit             enable fit\n      --no-pub          do not add publication label'
elif [[ "$CMD_SCRIPT" == "plot_predictions" ]]; then
  opt_short=$opt_short,a,m:
  opt_long=$opt_long,archive,no-pub,mode:,ttbar-rew
  EXTRA_HELP=$'  -m, --mode MODE       custom plotting mode\n  -a, --archive         generate metadata and more formats\n      --no-pub          do not add publication label\n      --ttbar-rew       do ttbar reweighting'
elif [[ "$CMD_SCRIPT" == "plot_sys" ]]; then
  opt_short=$opt_short,u,a,m:
  opt_long=$opt_long,unfolded,archive,no-pub,mode:
  EXTRA_HELP=$'  -u, --unfolded        use unfolded distributions\n  -m, --mode MODE       unfolding mode\n      --no-pub          do not add publication label'
elif [[ "$CMD_SCRIPT" == "plot_unfolding" ]]; then
  opt_short=$opt_short,a,m:
  opt_long=$opt_long,archive,no-pub,mode:
  EXTRA_HELP=$'  -m, --mode MODE       custom plotting mode\n  -a, --archive         generate metadata and more formats\n      --no-pub          do not add publication label'
elif [[ "$CMD_SCRIPT" == "list_samples" ]]; then
  opt_long=$opt_long,truth
  EXTRA_HELP=$'      --truth           truth tree mode'
elif [[ "$CMD_SCRIPT" == "postprocess_theory" ]]; then
  opt_short=$opt_short,c
  opt_long=$opt_long,truth,ttbar-rew,alternative,cross-section
  EXTRA_HELP=$'      --truth           truth tree mode\n      --ttbar-rew       do ttbar reweighting\n  -c, --cross-section   only run cross-section uncertainties\n      --alternative     alternative sample - only PDF and scale variations will be done'
elif [[ "$CMD_SCRIPT" == "preprocess_inputs" ]]; then
  opt_long=$opt_long,truth
  EXTRA_HELP=$'      --truth           truth tree mode'
elif [[ "$CMD_SCRIPT" == "unfolding" ]]; then
  opt_short=$opt_short,m:
  opt_long=$opt_long,mode:,test
  EXTRA_HELP=$'  -m, --mode MODE       unfolding mode\n      --test            run as a test'
elif [[ "$CMD_SCRIPT" == "compile" ]]; then
  opt_short=$opt_short,c
  opt_long=$opt_long,cmake,test
  EXTRA_HELP=$'  -c, --cmake           run cmake before compiling\n      --test            run tests after compiling'
elif [[ "$CMD_SCRIPT" == "test_run" ]]; then
  opt_short=$opt_short,m:
  opt_long=$opt_long,truth,ttbar-rew,mode:
  EXTRA_HELP=$'      --truth           truth tree mode\n      --ttbar-rew       do ttbar reweighting\n  -m, --mode MODE       testing mode'
fi

# -temporarily store output to be able to check for errors
# -activate advanced mode getopt quoting e.g. via “--options”
# -pass arguments only via   -- "$@"   to separate them correctly
if ! opt_parsed=$(getopt --options $opt_short --longoptions $opt_long --name "$0" -- "$@"); then
  echo "see '$CMD_SCRIPT --help' for more information" 1>&2
  exit 2
fi
# use eval with "$opt_parsed" to properly handle the quoting
eval set -- "$opt_parsed"

# now enjoy the options in order and nicely split until we see --
while true; do
  case "$1" in
    -h|--help)
      args="<jobName> ..."
      # shellcheck disable=SC2154
      echo "${color_blue}TNAnalysis${color_reset_all} $CMD_SCRIPT"
      echo "Usage: $CMD_SCRIPT [options] $args"
      echo
      echo "Options:"
      echo "  -h, --help            show this help message and exit"
      if [[ $TASK_INPUT_REQUIRED -eq 1 ]]; then
        echo "  -i, --input INPUT     set a specific input sample type"
      fi
      if [[ $TASK_SYSTEMATICS_REQUIRED -eq 1 ]]; then
        echo "  -s, --systematics SYS set a specific systematics type"
      fi
      if [[ -n ${EXTRA_HELP+x} ]]; then
        echo "$EXTRA_HELP"
      fi
      exit 0
      ;;
    -i|--input)
      OPT_input_sample=$2
      shift 2
      ;;
    --truth)
      OPT_input_truth=1
      shift 1
      ;;
    -s|--systematics)
      if [[ $TASK_SYSTEMATICS_REQUIRED -eq 1 ]]; then
        OPT_systematics=$2
        shift 2
      fi
      ;;
    --significance)
      OPT_enable_significance=1
      shift
      ;;
    -t|--type)
      OPT_processing_type=$2
      shift 2
      ;;
    -m|--mode)
      OPT_task_mode=$2
      shift 2
      ;;
    -o|--overlay)
      OPT_plotting_signal_overlay=1
      shift
      ;;
    --ttbar-rew)
      OPT_task_ttbar_reweighting=1
      shift
      ;;
    --alternative)
      OPT_task_mode="alternative"
      shift
      ;;
    -c|--cross-section|--cmake)
      if [[ "$CMD_SCRIPT" == "compile" ]]; then
        OPT_run_cmake=1
        shift
      else
        OPT_task_mode="cross-section"
        shift
      fi
      ;;
    -u|--unfolded)
      OPT_plotting_unfolded=1
      shift
      ;;
    -f|--fit)
      OPT_enable_fit=1
      shift
      ;;
    --scale)
      if [[ "$CMD_SCRIPT" == "process" ]]; then
        OPT_event_scale=$2
        shift 2
      else
        OPT_enable_scaling=1
        shift
      fi
      ;;
    -x|--xsec)
      OPT_custom_xsec=$2
      shift 2
      ;;
    -r|--revision)
      OPT_grid_revision=$2
      shift 2
      ;;
    --recast)
      OPT_recast=1
      shift
      ;;
    --no-pub)
      OPT_plotting_nopub=1
      shift
      ;;
    --no-signal)
      OPT_disable_signal=1
      shift
      ;;
    --resubmit)
      OPT_resubmit=1
      shift
      ;;
    --dry-run)
      OPT_dry_run=1
      shift
      ;;
    -d|--destination)
      OPT_grid_destination=$2
      shift 2
      ;;
    -l|--location)
      OPT_grid_location=$2
      shift 2
      ;;
    -a|--archive)
      OPT_enable_archive=1
      shift
      ;;
    --test)
      OPT_test=1
      shift
      ;;
    --)
      shift
      break
      ;;
    *)
      log_error "Programming error"
      exit 3
      ;;
  esac
done

if [[ -z ${OPT_processing_type+x} ]]; then
  OPT_processing_type="${ANALYSIS_DEFAULT_PROCESSING_TYPE}"
fi

# export options
export OPT_custom_xsec
export OPT_disable_signal
export OPT_enable_fit
export OPT_enable_scaling
export OPT_enable_significance
export OPT_enable_archive
export OPT_event_scale
export OPT_grid_revision
export OPT_input_sample
export OPT_input_truth
export OPT_resubmit
export OPT_dry_run
export OPT_task_mode
export OPT_task_ttbar_reweighting
export OPT_plotting_nopub
export OPT_plotting_signal_overlay
export OPT_plotting_unfolded
export OPT_processing_type
export OPT_recast
export OPT_systematics
export OPT_grid_destination
export OPT_grid_location
export OPT_run_cmake
export OPT_test
