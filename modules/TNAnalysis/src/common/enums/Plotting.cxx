#include "common/enums/Plotting.h"

#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"

#include <string>

namespace TNAnalysis::Publication
{

std::string label(Type type)
{
    switch (type) {
    case Internal:
        return "Internal";
    case WorkInProgress:
        return "Work in Progress";
    case Preliminary:
        return "Preliminary";
    case Public:
        return "";
    case SimulationInternal:
        return "Simulation Internal";
    case SimulationWorkInProgress:
        return "Simulation Work in Progress";
    case SimulationPreliminary:
        return "Simulation Preliminary";
    case SimulationPublic:
        return "Simulation";
    case NoLabel:
        return "";
    }

    throw RuntimeError("unknown plot type", ConfigError::GenericConfigurationError);
}

bool isLongLabel(Type type)
{
    return type == WorkInProgress || type == SimulationWorkInProgress
           || type == SimulationInternal || type == SimulationPreliminary;
}

} // namespace TNAnalysis::Publication
