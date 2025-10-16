#include "fill/FillManager.h"

#include "common/enums/Config.h"
#include "common/errors/Exceptions.h"
#include "common/errors/InternalError.h"
#include "config/ConfigManager.h"
#include "config/JobConfig.h"
#include "fill/mode/DiLeptonFill.h"
#include "fill/mode/FakeElectronClosureFill.h"
#include "fill/mode/FakeElectronClosureTPFill.h"
#include "fill/mode/FakeElectronFill.h"
#include "fill/mode/FakeElectronTPFill.h"
#include "fill/mode/FakeMuonClosureFill.h"
#include "fill/mode/FakeMuonClosureTPFill.h"
#include "fill/mode/FakeMuonFill.h"
#include "fill/mode/FakeMuonTPFill.h"
#include "fill/mode/FiveLeptonFill.h"
#include "fill/mode/FourLeptonFill.h"
#include "fill/mode/MultiJetFill.h"
#include "fill/mode/SingleLeptonFill.h"
#include "fill/mode/TriLeptonFill.h"
#include "fill/preselection/DiLeptonPreselection.h"
#include "fill/preselection/DiLeptonPreselectionML.h"
#include "fill/preselection/FourLeptonPreselection.h"
#include "fill/preselection/FourLeptonPreselectionML.h"
#include "fill/preselection/HadronicWPreselectionML.h"
#include "fill/preselection/SingleLeptonPreselection.h"
#include "fill/preselection/SingleLeptonPreselectionML.h"
#include "fill/preselection/TriLeptonPreselection.h"
#include "fill/preselection/TriLeptonPreselectionML.h"

#include <TChain.h>

#include <memory>
#include <utility>

namespace TNAnalysis
{

FillManager::FillManager(ConfigManager *config,
                         SampleInfoManager *sampleInfo,
                         SystematicsManager *systematics,
                         std::unique_ptr<TChain> chain)
{
    switch (config->jobConfig()->fillMode()) {
    case Fill::ZeroLepton:
        _algorithm = std::make_unique<class MultiJetFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::SingleLepton:
        _algorithm = std::make_unique<class SingleLeptonFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::DiLepton:
        _algorithm = std::make_unique<class DiLeptonFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::TriLepton:
        _algorithm = std::make_unique<class TriLeptonFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::FourLepton:
        _algorithm = std::make_unique<class FourLeptonFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::FiveLepton:
        _algorithm = std::make_unique<class FiveLeptonFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::FakeElectron:
        _algorithm = std::make_unique<class FakeElectronFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::FakeElectronTP:
        _algorithm = std::make_unique<class FakeElectronTPFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::FakeElectronClosure:
        _algorithm = std::make_unique<class FakeElectronClosureFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::FakeElectronClosureTP:
        _algorithm = std::make_unique<class FakeElectronClosureTPFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::FakeMuon:
        _algorithm = std::make_unique<class FakeMuonFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::FakeMuonTP:
        _algorithm = std::make_unique<class FakeMuonTPFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::FakeMuonClosure:
        _algorithm = std::make_unique<class FakeMuonClosureFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::FakeMuonClosureTP:
        _algorithm = std::make_unique<class FakeMuonClosureTPFill>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::SingleLeptonPreselection:
        _algorithm = std::make_unique<class SingleLeptonPreselection>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::DiLeptonPreselection:
        _algorithm = std::make_unique<class DiLeptonPreselection>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::TriLeptonPreselection:
        _algorithm = std::make_unique<class TriLeptonPreselection>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::FourLeptonPreselection:
        _algorithm = std::make_unique<class FourLeptonPreselection>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::SingleLeptonPreselectionML:
        _algorithm = std::make_unique<class SingleLeptonPreselectionML>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::DiLeptonPreselectionML:
        _algorithm = std::make_unique<class DiLeptonPreselectionML>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::TriLeptonPreselectionML:
        _algorithm = std::make_unique<class TriLeptonPreselectionML>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::FourLeptonPreselectionML:
        _algorithm = std::make_unique<class FourLeptonPreselectionML>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::HadronicWPreselectionML:
        _algorithm = std::make_unique<class HadronicWPreselectionML>(config, sampleInfo, systematics, std::move(chain));
        return;
    case Fill::Unknown:
        break;
    }

    throw RuntimeError("unsupported fill mode", InternalError::NotSupported);
}

FillManager::~FillManager() = default;

} // namespace TNAnalysis
