#include "common/Helpers.h"
#include "common/ToolHelpers.h"
#include "common/enums/Config.h"
#include "common/errors/ConfigError.h"
#include "common/errors/TaskError.h"
#include "common/errors/Utils.h"
#include "common/histograms/Source.h"
#include "config/ConfigManager.h"
#include "config/JobConfig.h"
#include "latex/Tables.h"

#include <docopt/docopt_value.h>

#include <cstddef>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
const char *USAGE =
    R"(TNAnalysis export_latex

Usage:
  tn_export_latex <config> <name> <outputLatex> [INPUT ...]
  tn_export_latex (-h | --help)
  tn_export_latex --version

Options:
  -h --help        Show help screen.
     --version     Show version.
)";

void writeCutflow(const std::string &filename,
                  const std::string &sampleId,
                  const std::vector<std::string> &inputs,
                  bool hasMultipleSigns,
                  bool outputEfficiency = false)
{
    std::ofstream out;
    out.open(filename, std::ios::out | std::ios::app);

    const size_t count = hasMultipleSigns ? inputs.size() / 2 : inputs.size();
    for (size_t i = 0; i < count; i++) {
        out << R"(\subfloat{%")" << '\n';

        std::string in = inputs[i];
        in = TNAnalysis::replaceAll(in, "yields", "cutflow");
        in += "_" + sampleId + "_" + "weighted";

        std::vector<std::string> labels;
        std::unordered_map<std::string, double> cutflow;
        const std::string label = TNAnalysis::readTableCutflow(in, &labels, &cutflow, hasMultipleSigns);
        if (hasMultipleSigns) {
            in = TNAnalysis::replaceAll(in, "OS", "SS");
            TNAnalysis::readTableCutflow(in, nullptr, &cutflow, hasMultipleSigns);
        }

        TNAnalysis::writeTableCutflow(out, label, labels, cutflow, hasMultipleSigns, outputEfficiency);

        out << "}" << '\n';

        if (i % 2 != 0) {
            out << R"(\\)" << '\n';
        }
    }

    out.close();
}

void writeCutflowFull(const std::string &filename,
                      const TNAnalysis::Histograms::Source &data,
                      const std::vector<TNAnalysis::Histograms::Source> &signals,
                      const std::vector<TNAnalysis::Histograms::Source> &backgrounds,
                      const std::string &input,
                      const bool readData)
{
    std::ofstream out;
    out.open(filename, std::ios::out);

    std::unordered_map<std::string, std::unordered_map<std::string, double>> cutflows;
    std::string label;
    std::vector<std::string> labels;
    std::vector<std::string> samples;
    // signals
    for (const TNAnalysis::Histograms::Source &source : signals) {
        std::vector<std::string> labelsCurrent;
        if (!source.inPublicResults) {
            continue;
        }

        std::string in = input;
        in = TNAnalysis::replaceAll(in, "yields", "cutflow");
        in += "_" + source.sample->id + "_" + "weighted";

        std::unordered_map<std::string, double> cutflow;
        label = TNAnalysis::readTableCutflow(in, &labelsCurrent, &cutflow, false);

        const std::string sampleId = TNAnalysis::replaceAll(source.sample->id, "_", "");
        cutflows.emplace(sampleId, std::move(cutflow));
        samples.emplace_back(sampleId);

        if (labelsCurrent.size() > labels.size()) {
            labels = labelsCurrent;
        }
    }
    // backgrounds
    for (const TNAnalysis::Histograms::Source &source : backgrounds) {
        std::vector<std::string> labelsCurrent;
        if (!source.inPublicResults || source.sample->id == "fakes") {
            continue;
        }

        std::string in = input;
        in = TNAnalysis::replaceAll(in, "yields", "cutflow");
        in += "_" + source.sample->id + "_" + "weighted";

        std::unordered_map<std::string, double> cutflow;
        label = TNAnalysis::readTableCutflow(in, &labelsCurrent, &cutflow, false);

        const std::string sampleId = TNAnalysis::replaceAll(source.sample->id, "_", "");
        cutflows.emplace(sampleId, std::move(cutflow));
        samples.emplace_back(sampleId);

        if (labelsCurrent.size() > labels.size()) {
            labels = labelsCurrent;
        }
    }
    // data
    if (readData) {
        std::vector<std::string> labelsCurrent;
        std::string in = input;
        in = TNAnalysis::replaceAll(in, "yields", "cutflow");
        in += "_" + data.sample->id + "_" + "weighted";

        std::unordered_map<std::string, double> cutflow;
        label = TNAnalysis::readTableCutflow(in, &labelsCurrent, &cutflow, false);

        const std::string sampleId = TNAnalysis::replaceAll(data.sample->id, "_", "");
        cutflows.emplace(sampleId, std::move(cutflow));
        samples.emplace_back(sampleId);

        if (labelsCurrent.size() > labels.size()) {
            labels = labelsCurrent;
        }
    }

    TNAnalysis::writeTableCutflowFull(out, label, labels, samples, cutflows);

    out.close();
}

} // namespace

int main(int argc, char **argv)
{
    namespace TN = TNAnalysis;

    std::string config;
    std::string name;
    std::string outputLatex;
    std::vector<std::string> inputs;

    try {
        std::map<std::string, docopt::value> args
            = TN::parseArgv(USAGE, argc, argv);

        config = args["<config>"].asString();
        name = args["<name>"].asString();
        outputLatex = args["<outputLatex>"].asString();
        inputs = args["INPUT"].asStringList();
    } catch (const std::invalid_argument &) {
        return TN::returnError(TN::TaskError::CommandLineParseError);
    } catch (...) {
        return TN::returnError(TN::TaskError::CommandLineRuntimeError);
    }

    bool OS = false;
    bool SS = false;
    for (const std::string &in : inputs) {
        OS = OS || in.find("OS") != std::string::npos;
        SS = SS || in.find("SS") != std::string::npos;
    }

    auto configMgr = std::make_unique<TN::ConfigManager>(config, "", TN::Config::Fit);
    if (!configMgr->valid()) {
        return TN::returnError(TN::ConfigError::ConfigurationLoadError);
    }

    const bool readData = !configMgr->jobConfig()->blinded();
    TN::Histograms::Source data = TN::JobConfig::data();
    const std::vector<TN::Histograms::Source> predictions = configMgr->jobConfig()->samples();
    const std::vector<TN::Histograms::Source> signals = configMgr->jobConfig()->signals();
    std::cout << "Has multiple signs: " << (OS && SS) << '\n';

    std::ofstream out;
    out.open(outputLatex + "/" + name + "_yields.tex", std::ios::out | std::ios::trunc);

    const size_t count = OS && SS ? inputs.size() / 2 : inputs.size();
    for (size_t i = 0; i < count; i++) {
        out << "\\subfloat{%" << '\n';

        std::unordered_map<std::string, std::pair<double, double>> yields;
        std::string in = inputs[i];
        const std::string label = TN::readTableYields(in, &yields, OS && SS);
        if (OS && SS) {
            in = TN::replaceAll(in, "OS", "SS");
            TN::readTableYields(in, &yields, OS && SS);
        }

        TN::writeTableYields(out, label, yields, predictions, signals, OS && SS);

        out << "}" << '\n';

        if (i % 2 != 0) {
            out << "\\\\" << '\n';
        }
    }

    out.close();

    // Cutflows
    // background
    for (const TN::Histograms::Source &s : predictions) {
        const std::string id = s.sample->id;
        if (id == "fakes") {
            continue;
        }

        const std::string outputName = std::string(outputLatex).append("/").append(name).append("_cutflow_").append(id).append(".tex");
        writeCutflow(outputName, id, inputs, OS && SS);
    }
    // signal
    for (const TN::Histograms::Source &s : signals) {
        const std::string id = s.sample->id;
        std::string input = inputs[0];
        input = TN::replaceAll(input, "yields", "cutflow");
        input += "_" + id + "_" + "weighted";

        std::ifstream in;
        in.open(input, std::ios::in);
        if (!in.good()) {
            continue;
        }
        in.close();

        const std::string outputName = std::string(outputLatex).append("/").append(name).append("_cutflow_").append(id).append(".tex");
        writeCutflow(outputName, id, inputs, OS && SS, true);
    }
    // data
    if (readData) {
        const std::string id = data.sample->id;
        std::string input = inputs[0];
        input = TN::replaceAll(input, "yields", "cutflow") + "_" + id;
        const std::string outputName = std::string(outputLatex).append("/").append(name).append("_cutflow_").append(id).append(".tex");
        writeCutflow(outputName, id, inputs, OS && SS);
    }
    // combined
    for (size_t i = 0; i < inputs.size(); i++) {
        const std::string outputName = std::string(outputLatex).append("/").append(name).append("_cutflow_full_").append(std::to_string(i + 1)).append(".tex");
        writeCutflowFull(outputName, data, signals, predictions, inputs[i], readData);
    }

    return 0;
}
