#include "fill/readers/TruthTopReader.h"

#include "common/LorentzChargeVector.h"
#include "common/SystematicsHelpers.h"
#include "common/Units.h"
#include "common/enums/Config.h"
#include "common/enums/Systematics.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "config/ConfigManager.h"
#include "config/JobConfig.h"
#include "tools/TTbarNNLOReweighting.h"

#include <cstddef>
#include <string>
#include <vector>

namespace TNAnalysis
{

double TruthTopReader::ttbarNNLOReweighting(const Systematics::Info &sys)
{
    if (config()->jobConfig()->ttbarReweightingMode() == TTbarReweighting::Disabled) {
        return 1.;
    }

    if (_ttbarNNLOReweighting == nullptr) {
        throw RuntimeError("TTbarNNLOReweighting not initialized", InternalError::UndefinedBehaviour);
    }

    if (!_ttbarNNLOReweighting->enabled()) {
        return 1.0;
    }

    process();

    if (_vectors.size() != 2) {
        return 1.0;
    }

    const LorentzChargeVector &top = _vectors.at(_top.front());
    const LorentzChargeVector &antiTop = _vectors.at(_antiTop.front());
    const LorentzChargeVector ttbar = top + antiTop;

    if (sys.category == Systematics::TheoryScaleRenormalisation) {
        if (sys.name.find("1up") != std::string::npos) {
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return _ttbarNNLOReweighting->getVariation(6)->getWeight(top.Pt(), antiTop.Pt(), ttbar.M(), ttbar.Pt());
        }
        if (sys.name.find("1down") != std::string::npos) {
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return _ttbarNNLOReweighting->getVariation(7)->getWeight(top.Pt(), antiTop.Pt(), ttbar.M(), ttbar.Pt());
        }
    } else if (sys.category == Systematics::TheoryScaleFactorisation) {
        if (sys.name.find("1up") != std::string::npos) {
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return _ttbarNNLOReweighting->getVariation(8)->getWeight(top.Pt(), antiTop.Pt(), ttbar.M(), ttbar.Pt());
        }
        if (sys.name.find("1down") != std::string::npos) {
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
            return _ttbarNNLOReweighting->getVariation(9)->getWeight(top.Pt(), antiTop.Pt(), ttbar.M(), ttbar.Pt());
        }
    }

    return _ttbarNNLOReweighting->getWeight(top.Pt(), antiTop.Pt(), ttbar.M(), ttbar.Pt());
}

bool TruthTopReader::process()
{
    _vectors.clear();

    for (size_t i = 0; i < t_truthTop_charge->size(); i++) {
        if (t_truthTop_charge->at(i) > 0) {
            _top.push_back(i);
        } else {
            _antiTop.push_back(i);
        }

        _vectors.push_back(createVector(i));
    }

    return true;
}

LorentzChargeVector TruthTopReader::createVector(size_t index) const
{
    return {t_truthTop_pt->at(index) * Units::GeV,
            t_truthTop_eta->at(index),
            t_truthTop_phi->at(index),
            t_truthTop_m->at(index) * Units::GeV,
            t_truthTop_charge->at(index),
            index};
}

void TruthTopReader::setBranches(TChain *chain,
                                 std::vector<TBranch *> *branches)
{
    if (chain->FindBranch("truthTop_m") != nullptr) {
        setBranch(chain, branches, "truthTop_m", &t_truthTop_m);
    }

    setBranch(chain, branches, "truthTop_pt", &t_truthTop_pt);
    setBranch(chain, branches, "truthTop_eta", &t_truthTop_eta);
    setBranch(chain, branches, "truthTop_phi", &t_truthTop_phi);
    setBranch(chain, branches, "truthTop_charge", &t_truthTop_charge);
}

void TruthTopReader::setPreselectionBranches(TTree *tree)
{
    enablePreselection();

    setPreselectionBranch(tree, "truthTop_m", &t_truthTop_m);
    setPreselectionBranch(tree, "truthTop_pt", &t_truthTop_pt);
    setPreselectionBranch(tree, "truthTop_eta", &t_truthTop_eta);
    setPreselectionBranch(tree, "truthTop_phi", &t_truthTop_phi);
    setPreselectionBranch(tree, "truthTop_charge", &t_truthTop_charge);
}

} // namespace TNAnalysis
