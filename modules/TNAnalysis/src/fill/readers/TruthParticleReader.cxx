#include "fill/readers/TruthParticleReader.h"
#include "fill/readers/BaseReader.h"

#include "common/LorentzChargeVector.h"
#include "common/Units.h"
#include "config/ConfigManager.h"
#include "fill/SampleInfoManager.h"
#include "fill/SystematicsManager.h"

#include <cstddef>

namespace TNAnalysis
{

TruthParticleReader::TruthParticleReader(ConfigManager *config,
                                         SampleInfoManager *sampleInfo,
                                         SystematicsManager *systematics,
                                         double particleMass)
    : BaseReader(config, sampleInfo, systematics),
      _mass(particleMass) {}

TruthParticleReader::~TruthParticleReader()
{
    delete t_tp_selected;
}

LorentzChargeVector TruthParticleReader::createVector(size_t index) const
{
    return {t_tp_pt->at(index) * Units::GeV,
            t_tp_eta->at(index),
            t_tp_phi->at(index),
            _mass * Units::GeV,
            t_tp_charge->at(index),
            index};
}

} // namespace TNAnalysis
