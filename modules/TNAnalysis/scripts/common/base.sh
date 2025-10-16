#
# Common base
#

CMD_SCRIPT=$(basename "$0")
SCRIPTS_DIR="$TNANALYSIS/scripts"

# shellcheck source=scripts/common/functions.sh
source "$SCRIPTS_DIR/common/functions.sh"
# shellcheck source=scripts/common/logging.sh
source "$SCRIPTS_DIR/common/logging.sh"
