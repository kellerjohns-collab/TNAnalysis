#include "fill/readers/METReader.h"

#include "common/LorentzChargeVector.h"
#include "common/Units.h"
#include "common/enums/Config.h"
#include "common/enums/Systematics.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"

#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

namespace TNAnalysis
{

bool METReader::process()
{
    if (isLegacy()) {
        _vector = createVector(t_legacy_met->size() - 1);
    } else {
        _vector = createVector(0);
    }

    return true;
}

LorentzChargeVector METReader::createVector(size_t index) const
{
    if (isLegacy()) {
        return {t_legacy_met->at(index) * Units::GeV,
                0,
                t_legacy_metPhi->at(index),
                0,
                0,
                index};
    }

    return {t_met * Units::GeV,
            0,
            t_metPhi,
            0,
            0,
            index};
}

std::string METReader::selectionSuffix()
{
    switch (config()->globalConfig()->ORSelection()) {
    case ORSelection::NoTaus:
        return "";
    case ORSelection::Taus:
        return "_taus";
    case ORSelection::BaselineTaus:
        return "_taus_anti";
    }

    throw RuntimeError("", InternalError::UndefinedBehaviour);
}

void METReader::setBranches(TChain *chain,
                            std::vector<TBranch *> *branches)
{
    if (isLegacy()) {
        if (config()->globalConfig()->enableFJVT()) {
            setBranch(chain, branches, sys()->branchName("met_fJVT", Systematics::METQuantity, sampleInfo()->isLite()), &t_legacy_met);
            setBranch(chain, branches, sys()->branchName("met_fJVT_phi", Systematics::METQuantity, sampleInfo()->isLite()), &t_legacy_metPhi);
            setBranch(chain, branches, sys()->branchName("met_fJVT_significance", Systematics::METQuantity, sampleInfo()->isLite()), &t_legacy_metSignificance);
        } else {
            setBranch(chain, branches, sys()->branchName("met", Systematics::METQuantity, sampleInfo()->isLite()), &t_legacy_met);
            setBranch(chain, branches, sys()->branchName("met_phi", Systematics::METQuantity, sampleInfo()->isLite()), &t_legacy_metPhi);
            setBranch(chain, branches, sys()->branchName("met_significance", Systematics::METQuantity, sampleInfo()->isLite()), &t_legacy_metSignificance);
        }
    } else {
        if (config()->globalConfig()->enableFJVT()) {
            setBranch(chain, branches, sys()->branchName("met_fJVT" + selectionSuffix(), Systematics::METQuantity, sampleInfo()->isLite()), &t_met);
            setBranch(chain, branches, sys()->branchName("met_fJVT" + selectionSuffix() + "_phi", Systematics::METQuantity, sampleInfo()->isLite()), &t_metPhi);
            setBranch(chain, branches, sys()->branchName("met_fJVT" + selectionSuffix() + "_significance", Systematics::METQuantity, sampleInfo()->isLite()), &t_metSignificance);
        } else {
            setBranch(chain, branches, sys()->branchName("met" + selectionSuffix(), Systematics::METQuantity, sampleInfo()->isLite()), &t_met);
            setBranch(chain, branches, sys()->branchName("met" + selectionSuffix() + "_phi", Systematics::METQuantity, sampleInfo()->isLite()), &t_metPhi);
            setBranch(chain, branches, sys()->branchName("met" + selectionSuffix() + "_significance", Systematics::METQuantity, sampleInfo()->isLite()), &t_metSignificance);
        }
    }
}

double METReader::significance() const
{
    if (isLegacy()) {
        return t_legacy_metSignificance->back();
    }

    return t_metSignificance;
}

size_t METReader::size() const
{
    if (isLegacy()) {
        return t_legacy_met->size();
    }

    throw std::runtime_error("Non-legacy MET branch has no size.");
}

void METReader::setPreselectionBranches(TTree *tree)
{
    enablePreselection();

    if (isLegacy()) {
        setPreselectionBranch(tree, "met", &t_legacy_met);
        setPreselectionBranch(tree, "met_phi", &t_legacy_metPhi);
        setPreselectionBranch(tree, "met_significance", &t_legacy_metSignificance);
    } else {
        setPreselectionBranch(tree, "met", &t_met);
        setPreselectionBranch(tree, "met_phi", &t_metPhi);
        setPreselectionBranch(tree, "met_significance", &t_metSignificance);
    }
}

} // namespace TNAnalysis
