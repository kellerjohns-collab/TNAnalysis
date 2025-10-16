#ifndef TN_TCHAINSTATETRACKER_
#define TN_TCHAINSTATETRACKER_

#include <RtypesCore.h>
#include <TObject.h>

class TChainStateTracker : public ::TObject
{

public:
    TChainStateTracker() = default;

    /// Function called when the TChain opens a new input file
    ::Bool_t Notify() override;

    /// Check whether there was an internal state change without us knowing
    [[nodiscard]] ::Bool_t internalStateChanged() const;
    /// Reset the object
    void reset();

private:
    /// Flag showing when an internal state change is detected
    ::Bool_t _stateChanged{kFALSE};
};

#endif
