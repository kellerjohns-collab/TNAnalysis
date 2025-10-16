#ifndef TN_PLOTSPECIAL_
#define TN_PLOTSPECIAL_

#include "common/Quantity.h"

#include <THStack.h>

namespace TNAnalysis
{
bool leptonClassificationPlot(Quantity::Type quantity,
                              THStack *stack);
bool jetTruthClassificationPlot(Quantity::Type quantity,
                                THStack *stack);
bool jetFlavourClassificationPlot(Quantity::Type quantity,
                                  THStack *stack);
bool WWClassificationPlot(Quantity::Type quantity,
                          THStack *stack);
}; // namespace TNAnalysis

#endif // TN_PLOTSPECIAL_
