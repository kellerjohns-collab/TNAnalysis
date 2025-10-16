#include "fill/TChainStateTracker.h"

#include <RtypesCore.h>

::Bool_t TChainStateTracker::Notify()
{
    // Update our tracking variable:
    _stateChanged = kTRUE;
    // Return gracefully:
    return kTRUE;
}

::Bool_t TChainStateTracker::internalStateChanged() const
{
    return _stateChanged;
}

void TChainStateTracker::reset()
{
    _stateChanged = kFALSE;
}
