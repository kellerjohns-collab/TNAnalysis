#include "fill/readers/PhotonReader.h"
#include "fill/readers/BaseReader.h"

#include "common/LorentzChargeVector.h"
#include "common/Units.h"
#include "common/enums/Systematics.h"
#include "common/enums/WorkingPoints.h"
#include "config/ConfigManager.h"
#include "config/GlobalConfig.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"

#include <cstddef>
#include <string>
#include <vector>

namespace TNAnalysis
{

PhotonReader::PhotonReader(ConfigManager *config,
                           SampleInfoManager *sampleInfo,
                           SystematicsManager *systematics)
    : BaseReader(config, sampleInfo, systematics)
{
}

LorentzChargeVector PhotonReader::createVector(size_t index) const
{
    return {t_ph_pt->at(index) * Units::GeV,
            t_ph_eta->at(index),
            t_ph_phi->at(index),
            0,
            0,
            index};
}

std::vector<LorentzChargeVector> PhotonReader::vectors() const
{
    std::vector<LorentzChargeVector> vec;
    vec.reserve(t_ph_pt->size());
    for (size_t k = 0; k < t_ph_pt->size(); k++) {
        vec.emplace_back(createVector(k));
    }
    return vec;
}

void PhotonReader::setBranches(TChain *chain,
                               std::vector<TBranch *> *branches)
{
    const std::string isol = PhotonIsolation::string(config()->globalConfig()->photonIsolation());

    setBranch(chain, branches, sys()->branchName("ph_pt", Systematics::PhotonPt, sampleInfo()->isLite()), &t_ph_pt);
    setBranch(chain, branches, "ph_eta", &t_ph_eta);
    setBranch(chain, branches, "ph_phi", &t_ph_phi);

    if (sampleInfo()->isLite()) {
        // setBranch(chain, branches, "ph_type", &t_ph_type);
    } else {
        setBranch(chain, branches, sys()->branchName("ph_selected", Systematics::PhotonSelected), &t_ph_selected);
        setBranch(chain, branches, sys()->branchName("ph_isIsolated_" + isol, Systematics::PhotonIsolated), &t_ph_isIsolated);
    }
}

void PhotonReader::setPreselectionBranches(TTree *tree)
{
    enablePreselection();

    // t_ph_type = new std::vector<int>;

    setPreselectionBranch(tree, "ph_pt", &t_ph_pt);
    setPreselectionBranch(tree, "ph_eta", &t_ph_eta);
    setPreselectionBranch(tree, "ph_phi", &t_ph_phi);
    // setPreselectionBranch(tree, "ph_type", &t_ph_type);
}

} // namespace TNAnalysis
