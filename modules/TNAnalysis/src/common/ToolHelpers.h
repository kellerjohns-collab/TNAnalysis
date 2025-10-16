#ifndef TN_TOOLHELPERS_
#define TN_TOOLHELPERS_

#include <docopt/docopt.h>
#include <docopt/docopt_value.h>

#include <map>
#include <string>

namespace TNAnalysis
{

std::string version();
std::string versionInfo();

std::map<std::string, docopt::value> parseArgv(const char *usage,
                                               int argc,
                                               char **argv);

} // namespace TNAnalysis

#endif // TN_TOOLHELPERS_
