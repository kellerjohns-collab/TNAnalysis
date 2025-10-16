#include "tools/TTbarNNLOReweighting.h"

#include "common/FileSystemHelpers.h"
#include "common/errors/ConfigError.h"
#include "common/errors/Exceptions.h"
#include "common/errors/IOError.h"

#include "TFile.h"
#include "TH1.h"

#include <cmath>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace TNAnalysis
{

TTbarNNLOReweighting::TTbarNNLOReweighting(const std::string &inputDirectory,
                                           int sampleId,
                                           int systematicsVariation,
                                           bool theory)
{
    if (systematicsVariation != 0 && sampleId != 0) {
        throw RuntimeError("ttbar reweighting: systematic variation for non-nominal sample", ConfigError::UnknownSystematics);
    }

    if (theory && sampleId == 0) {
        _ttbarNNLOMuR1up = std::make_unique<TTbarNNLOReweighting>(inputDirectory, 6);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        _ttbarNNLOMuR1down = std::make_unique<TTbarNNLOReweighting>(inputDirectory, 7); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        _ttbarNNLOMuF1up = std::make_unique<TTbarNNLOReweighting>(inputDirectory, 8);   // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        _ttbarNNLOMuF1down = std::make_unique<TTbarNNLOReweighting>(inputDirectory, 9); // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    // here the order of the reweighting steps is defined
    // it should be the same as the one used when deriving the reweighting
    _reweightingList = {"TTbarPt",
                        "TTbarM",
                        "TopPt",
                        "TopPt",
                        "TTbarPt",
                        "TTbarM",
                        "TopPt",
                        "TopPt",
                        "TTbarPt",
                        "TTbarM",
                        "TopPt",
                        "TopPt"};

    std::string sampleStr = "PP8";
    std::string sysStr;

    switch (sampleId) {
    case 0:
        _enabled = true;
        break;
    case 1:
        _enabled = true;
        sampleStr = "PH7new";
        break;
    case 2:
        _enabled = true;
        sampleStr = "aMCH7";
        break;
    case 3:
        _enabled = true;
        sampleStr = "PH7";
        break;
    case 4:
        _enabled = true;
        sampleStr = "aMCP8";
        break;
    case 5: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        _enabled = true;
        sampleStr = "PP8hdamp";
        break;
    case 6: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        _enabled = true;
        sampleStr = "PP8muRup";
        break;
    case 7: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        _enabled = true;
        sampleStr = "PP8muRdown";
        break;
    case 8: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        _enabled = true;
        sampleStr = "PP8muFup";
        break;
    case 9: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        _enabled = true;
        sampleStr = "PP8muFdown";
        break;
    case 10: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        _enabled = true;
        sampleStr = "PP8FSRup";
        break;
    case 11: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        _enabled = true;
        sampleStr = "PP8FSRdown";
        break;
    case 12: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        _enabled = true;
        sampleStr = "PP8pthard1";
        break;
    case -1:
        _enabled = true;
        sampleStr = "MECoff";
        break;
    default:
        break;
    }

    if (!_enabled) {
        return;
    }

    switch (systematicsVariation) {
    case 1:
        sysStr = "_scaleUpTopPt";
        break;
    case -1:
        sysStr = "_scaleDownTopPt";
        break;
    case 2:
        sysStr = "_scaleUpTTbarM";
        break;
    case -2:
        sysStr = "_scaleDownTTbarM";
        break;
    case 3:
        sysStr = "_scaleUpTTbarPt";
        break;
    case -3:
        sysStr = "_scaleDownTTbarPt";
        break;
    case 4:
        sysStr = "_PDFUp";
        break;
    case -4:
        sysStr = "_PDFDown";
        break;
    case 10: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        sysStr = "_muRUp";
        break;
    case -10: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        sysStr = "_muRDown";
        break;
    case 20: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        sysStr = "_muFUp";
        break;
    case -20: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        sysStr = "_muFDown";
        break;
    case 11: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        sysStr = "_muRUpTopPt";
        break;
    case -11: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        sysStr = "_muRDownTopPt";
        break;
    case 21: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        sysStr = "_muFUpTopPt";
        break;
    case -21: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        sysStr = "_muFDownTopPt";
        break;
    case 12: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        sysStr = "_muRUpTTbarM";
        break;
    case -12: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        sysStr = "_muRDownTTbarM";
        break;
    case 22: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        sysStr = "_muFUpTTbarM";
        break;
    case -22: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        sysStr = "_muFDownTTbarM";
        break;
    case 100: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        sysStr = "_noEW";
        break;
    default:
        break;
    }

    const std::string inputSuffix{"_3iter_2023_LUX"};
    const std::string fileName = inputDirectory + "/RecursiveReweighting__" + sampleStr + sysStr + inputSuffix + ".root";

    int status{};
    std::unique_ptr<TFile> file = FS::openFile(fileName, &status);
    if (status != 0) {
        throw RuntimeError("", IOError::InputNotFound);
    }

    // get NNLO prediction
    for (const std::string &item : _reweightingList) {
        auto *tmp = file->Get<TH1>(("h_" + item).c_str());
        if (tmp == nullptr) {
            throw RuntimeError("h_" + item, IOError::InputHistogramMissing);
        }
        _histNNLO.emplace_back(tmp);
        _histNNLO.back()->SetDirectory(nullptr);
    }

    // get MC prediction (after proper reweighting)
    for (size_t i{}; i < _reweightingList.size(); i++) {
        const std::string &item = _reweightingList[i];
        std::string histName = "h_" + item;
        histName.append("_").append(sampleStr);
        if (i == 0) {
            auto *tmp = file->Get<TH1>(histName.c_str());
            if (tmp == nullptr) {
                throw RuntimeError(histName, IOError::InputHistogramMissing);
            }
            _histMC.emplace_back(tmp);
        } else {
            histName.append("_rew_").append(std::to_string(i - 1));
            auto *tmp = file->Get<TH1>(histName.c_str());
            if (tmp == nullptr) {
                throw RuntimeError(histName, IOError::InputHistogramMissing);
            }
            _histMC.emplace_back(tmp);
        }
        _histMC.back()->SetDirectory(nullptr);
    }

    file->Close();
}

double TTbarNNLOReweighting::reweight(double x,
                                      size_t index) const
{
    const int bin = _histNNLO[index]->FindBin(x);
    if (bin == 0 || bin > _histNNLO[index]->GetNbinsX()) {
        return 1.;
    }

    const double yNNLO = _histNNLO[index]->GetBinContent(bin);
    const double yMC = _histMC[index]->GetBinContent(bin);
    if (yNNLO == 0.) {
        return 1.;
    }
    if (yMC == 0.) {
        return 1.;
    }
    return yNNLO / yMC;
}

double TTbarNNLOReweighting::getWeight(double topPt,
                                       double antiTopPt,
                                       double ttbarM,
                                       double ttbarPt) const
{
    double result{1.};
    for (size_t i{}; i < _reweightingList.size(); i++) {
        const std::string &item = _reweightingList[i];
        if (item == "TopPt") {
            result *= std::sqrt(reweight(topPt, i) * reweight(antiTopPt, i));
        } else if (item == "TTbarPt") {
            result *= reweight(ttbarPt, i);
        } else if (item == "TTbarM") {
            result *= reweight(ttbarM, i);
        }
    }
    return result;
}

int TTbarNNLOReweighting::sampleToId(const std::string &id)
{
    if (id.find("ttbar") == std::string::npos) {
        std::cout << "    TTbarNNLOReweighting: not a ttbar sample\n";
        return -100; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }

    if (id.find("ttbar_inclusive") != std::string::npos
        || id.find("ttbar_enhanced") != std::string::npos) {
        return 0;
    }
    if (id.find("ttbar_inclusive_aMcAtNlo_fast") != std::string::npos
        || id.find("ttbar_enhanced_aMcAtNlo_fast") != std::string::npos) {
        return 4;
    }
    if (id.find("ttbar_inclusive_Herwig71_fast") != std::string::npos
        || id.find("ttbar_enhanced_Herwig71_fast") != std::string::npos) {
        return 1;
    }
    if (id.find("ttbar_inclusive_hdamp_fast") != std::string::npos
        || id.find("ttbar_enhanced_hdamp_fast") != std::string::npos) {
        return 5; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }
    if (id.find("ttbar_inclusive_pThard_fast") != std::string::npos
        || id.find("ttbar_enhanced_pThard_fast") != std::string::npos) {
        return 12; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    }
    if (id.find("ttbar_inclusive_madspin_fast") != std::string::npos
        || id.find("ttbar_enhanced_madspin_fast") != std::string::npos) {
        return 0;
    }
    if (id.find("ttbar_inclusive_Trec_fast") != std::string::npos
        || id.find("ttbar_enhanced_Trec_fast") != std::string::npos) {
        return 0;
    }
    if (id.find("ttbar_inclusive_mtop169_fast") != std::string::npos
        || id.find("ttbar_enhanced_mtop169_fast") != std::string::npos) {
        return 0;
    }
    if (id.find("ttbar_inclusive_mtop172_fast") != std::string::npos
        || id.find("ttbar_enhanced_mtop172_fast") != std::string::npos) {
        return 0;
    }
    if (id.find("ttbar_inclusive_mtop173_fast") != std::string::npos
        || id.find("ttbar_enhanced_mtop173_fast") != std::string::npos) {
        return 0;
    }
    if (id.find("ttbar_inclusive_mtop176_fast") != std::string::npos
        || id.find("ttbar_enhanced_mtop176_fast") != std::string::npos) {
        return 0;
    }

    std::cout << "    TTbarNNLOReweighting: not a ttbar sample\n";
    return -100; // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
}

TTbarNNLOReweighting *TTbarNNLOReweighting::getVariation(int variation) const
{
    if (_ttbarNNLOMuR1up == nullptr) {
        throw std::runtime_error("undefined behaviour");
    }

    switch (variation) {
    case 6: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        return _ttbarNNLOMuR1up.get();
    case 7: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        return _ttbarNNLOMuR1down.get();
    case 8: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        return _ttbarNNLOMuF1up.get();
    case 9: // NOLINT(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
        return _ttbarNNLOMuF1down.get();
    default:
        throw std::runtime_error("undefined behaviour");
    }
}

} // namespace TNAnalysis
