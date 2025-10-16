#include "common/ToolHelpers.h"

#include "Config.h"

#include <docopt/docopt.h>
#include <docopt/docopt_value.h>
#include <gsl/span>

#include <map>
#include <string>

namespace TNAnalysis
{

std::string version()
{
    std::string v;
    v.append(Version::number);
    if (!Version::VCS.empty() && Version::VCS != "none") {
        v.append("+").append(Version::VCS);
    }

    return v;
}

std::string versionInfo()
{
    return "TNAnalysis " + version();
}

std::map<std::string, docopt::value>
parseArgv(const char *usage,
          int argc,
          char **argv)
{
    const auto sargv = gsl::span<char *>(argv, argc);
    return docopt::docopt(usage,
                          {sargv.begin() + 1, sargv.end()},
                          true,
                          versionInfo());
}

} // namespace TNAnalysis
