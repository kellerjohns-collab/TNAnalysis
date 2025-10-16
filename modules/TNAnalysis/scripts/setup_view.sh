# Check for OS
if [[ ! -f "/etc/redhat-release" ]]; then
    echo "This operating system is not supported"
    return
fi

function _rhel_release() {
    local version
    version="$(grep -o -e "[0-9]" /etc/redhat-release | head -n 1)"
    echo "$version"
}

_release=$(_rhel_release)
echo "EL Release: ${_release}"

# Setup the recommended view
lsetup "views LCG_108 x86_64-el9-gcc15-opt"

# Unset include paths
unset C_INCLUDE_PATH
unset CPLUS_INCLUDE_PATH

# Unset helpers
unset _release
unset -f _rhel_release
