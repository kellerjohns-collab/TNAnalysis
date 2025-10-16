#include "latex/Tables.h"

#include "common/Helpers.h"
#include "common/Quantity.h"
#include "common/Variation.h"
#include "common/enums/Config.h"
#include "common/histograms/Source.h"

#include <TAxis.h>
#include <TH1.h>

#include <cfloat>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <ios>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
constexpr size_t UNITS_REMOVAL_LENGTH = 5;
constexpr double INFINITY_THRESHOLD = 1e6;
} // namespace

namespace TNAnalysis
{

void tableYields(LeptonChannel::Type channel,
                 LeptonSign::Type sign,
                 const std::string &filename,
                 const std::string &histNameBase,
                 const std::string &alternativeBase,
                 const std::unordered_map<std::string, std::string> &alternativesSuffixes,
                 TH1 *data,
                 const std::unordered_map<std::string, TH1 *> &totalPredictionMap,
                 const std::vector<Histograms::Source> &predictions,
                 const std::unordered_map<std::string, std::vector<TH1 *>> &predictionHistsMap,
                 const std::vector<Histograms::Source> &signals,
                 const std::vector<std::unique_ptr<TH1>> &signalHists)
{
    double error{};
    double integral{};
    std::unordered_map<std::string, std::pair<double, double>> yields;

    std::ofstream out;
    out.open(filename, std::ios::out | std::ios::trunc);

    // Write variation metadata
    out << channel << '\t' << sign << "\n\n";

    // Write total
    for (const auto &[alternative, totalPrediction] : totalPredictionMap) {
        integral = totalPrediction->IntegralAndError(1, totalPrediction->GetNbinsX(), error);

        if (alternative == alternativeBase) {
            yields.emplace("total", std::make_pair(integral, error));
            out << "total\t" << integral << '\t' << error << '\n';
        } else {
            std::cout << "total\t" << alternativesSuffixes.at(alternative) << '\t' << integral << '\t' << error << '\n';
        }
    }

    // Write data
    if (data != nullptr) {
        integral = data->IntegralAndError(1, data->GetNbinsX(), error);
        yields.emplace("data", std::make_pair(integral, error));
        out << "data\t" << integral << '\t' << error << '\n';
    }

    out << '\n';

    // Write nominal MC
    for (const TH1 *h : predictionHistsMap.at(alternativeBase)) {
        std::string name = h->GetName();
        name = replaceAll(name, histNameBase, "");
        name = replaceAll(name, "datafakes", "fakes");

        integral = h->IntegralAndError(1, h->GetNbinsX(), error);
        yields.emplace(name, std::make_pair(integral, error));
        out << name << '\t' << integral << '\t' << error << '\n';
    }
    // check other alternatives
    if (predictionHistsMap.size() > 1) {
        for (const auto &[_, histList] : predictionHistsMap) {
            if (histList == predictionHistsMap.at(alternativeBase)) {
                continue;
            }
            for (const TH1 *h : histList) {
                std::string name = h->GetName();
                name = replaceAll(name, histNameBase, "");
                name = replaceAll(name, "datafakes", "fakes");

                integral = h->IntegralAndError(1, h->GetNbinsX(), error);
                yields.emplace(name, std::make_pair(integral, error));
                out << name << '\t' << integral << '\t' << error << '\n';
            }
        }
    }
    for (const Histograms::Source &s : predictions) {
        // Add 0 if not there
        if (!yields.contains(s.sample->id)) {
            yields.emplace(s.sample->id, std::make_pair(0, 0));
            out << s.sample->id << '\t' << 0 << '\t' << 0 << '\n';
        }
    }

    // Write signals
    for (const std::unique_ptr<TH1> &h : signalHists) {
        std::string name = h->GetName();
        name = replaceAll(name, histNameBase, "");

        integral = h->IntegralAndError(1, h->GetNbinsX(), error);
        yields.emplace(name, std::make_pair(integral, error));
        out << name << '\t' << integral << '\t' << error << '\n';
    }

    out.close();

    out.open(filename + ".tex", std::ios::out | std::ios::trunc);
    writeTableYields(out, LeptonSign::string(sign) + R"( \()" + LeptonChannel::latex(channel) + R"(\))", yields, predictions, signals);
    out.close();
}

std::string readTableYields(const std::string &filename,
                            std::unordered_map<std::string, std::pair<double, double>> *yields,
                            bool hasMultipleSigns)
{
    std::ifstream in;
    in.open(filename, std::ios::in);

    int channel{};
    int sign{};
    in >> channel;
    in >> sign;

    while (!in.eof()) {
        std::string id;
        double yield{};
        double error{};
        in >> id >> yield >> error;

        if (id.empty()) {
            break;
        }

        if (hasMultipleSigns) {
            if (static_cast<LeptonSign::Type>(sign) == LeptonSign::OppositeSign) {
                id.insert(0, "OS_");
            } else if (static_cast<LeptonSign::Type>(sign) == LeptonSign::SameSign) {
                id.insert(0, "SS_");
            }
        }

        yields->emplace(id, std::make_pair(yield, error));
    }

    if (hasMultipleSigns) {
        return R"(\()" + LeptonChannel::latex(static_cast<LeptonChannel::Type>(channel)) + R"(\))";
    }

    return LeptonSign::string(static_cast<LeptonSign::Type>(sign)) + R"( \()" + LeptonChannel::latex(static_cast<LeptonChannel::Type>(channel)) + R"(\))";
}

void writeTableYields(std::ofstream &out,
                      const std::string &label,
                      const std::unordered_map<std::string, std::pair<double, double>> &yields,
                      const std::vector<Histograms::Source> &predictions,
                      const std::vector<Histograms::Source> &signals,
                      bool hasMultipleSigns)
{
    out << R"(\begin{tabular}{%)"
        << "\n"
        << '\t' << R"(l @{\,} )"
        << R"(S[table-format=4.4, table-alignment=right, round-mode=figures, round-precision=3] @{\(\,\pm\,\)} S[table-format=2.3, table-alignment=right, round-mode=figures, round-precision=2])";

    if (hasMultipleSigns) {
        out << R"( @{\,} S[table-format=4.4, table-alignment=right, round-mode=figures, round-precision=3] @{\(\,\pm\,\)} S[table-format=2.3, table-alignment=right, round-mode=figures, round-precision=2])";
    }

    out << "}" << '\n';

    out << '\t' << R"(\toprule)" << '\n';
    if (hasMultipleSigns) {
        out << "\t " << label << R"( & \multicolumn{2}{c}{OS} & \multicolumn{2}{c}{SS})";
    } else {
        out << "\t " << label << R"( & \multicolumn{2}{c}{Yield})";
    }

    out << R"(\\)" << '\n'
        << '\t' << R"(\midrule)" << '\n';

    if (!signals.empty()) {
        bool hasSignal = true;
        for (const Histograms::Source &h : signals) {
            if (hasMultipleSigns) {
                if (!yields.contains("OS_" + h.sample->id)) {
                    hasSignal = false;
                    break;
                }

                out << '\t' << h.sample->label << " & " << yields.at("OS_" + h.sample->id).first << " & " << yields.at("OS_" + h.sample->id).second << " & " << yields.at("SS_" + h.sample->id).first << " & " << yields.at("SS_" + h.sample->id).second << R"( \\)" << '\n';
            } else {
                if (!yields.contains(h.sample->id)) {
                    hasSignal = false;
                    break;
                }

                out << '\t' << h.sample->label << " & " << yields.at(h.sample->id).first << " & " << yields.at(h.sample->id).second << R"( \\)" << '\n';
            }
        }

        if (hasSignal) {
            out << '\t' << R"(\midrule)" << '\n';
        }
    }

    for (const Histograms::Source &h : predictions) {
        if (hasMultipleSigns) {
            out << '\t' << h.sample->label << " & " << yields.at("OS_" + h.sample->id).first << " & " << yields.at("OS_" + h.sample->id).second << " & " << yields.at("SS_" + h.sample->id).first << " & " << yields.at("SS_" + h.sample->id).second << R"( \\)" << '\n';
        } else {
            out << '\t' << h.sample->label << " & " << yields.at(h.sample->id).first << " & " << yields.at(h.sample->id).second << R"( \\)" << '\n';
        }
    }

    out << '\t' << R"(\midrule)" << '\n';

    if (hasMultipleSigns) {
        out << "\t Expected & " << yields.at("OS_total").first << " & " << yields.at("OS_total").second << " & " << yields.at("SS_total").first << " & " << yields.at("SS_total").second << R"( \\)" << '\n';

        if (yields.contains("OS_data")) {
            out << "\t Data & " << yields.at("OS_data").first << " & " << yields.at("OS_data").second << " & " << yields.at("SS_data").first << " & " << yields.at("SS_data").second << R"( \\)" << '\n';
        }
    } else {
        out << "\t Expected & " << yields.at("total").first << " & " << yields.at("total").second << R"( \\)" << '\n';

        if (yields.contains("data")) {
            out << "\t Data & " << yields.at("data").first << " & " << yields.at("data").second << R"( \\)" << '\n';
        }
    }

    out << '\t' << R"(\bottomrule)" << '\n';
    out << R"(\end{tabular})" << '\n';
}

void tableCutflow(LeptonChannel::Type channel,
                  LeptonSign::Type sign,
                  const std::string &filename,
                  const std::string &sampleId,
                  TH1 *cutflow,
                  TH1 *cutflowWeighted)
{
    std::unordered_map<std::string, double> cutflowMap;
    std::unordered_map<std::string, double> cutflowWeightedMap;

    std::vector<std::string> labels;

    const std::string cutflowName = filename + "_" + sampleId;
    const std::string cutflowNameWeighted = filename + "_" + sampleId + "_" + "weighted";

    // Event cutflow
    std::ofstream out;
    out.open(cutflowName, std::ios::out | std::ios::trunc);

    // Write variation metadata
    out << channel << '\t' << sign << "\n\n";

    // Write cutflow
    TAxis *cutflowAxis = cutflow->GetXaxis();
    for (int i = 1; i <= cutflow->GetNbinsX(); i++) {
        std::string l = cutflowAxis->GetBinLabel(i);
        if (l.empty()) {
            continue;
        }
        if (l == "charge_OS" || l == "charge_SS") {
            l = "charge";
        }
        labels.push_back(l);
        cutflowMap.emplace(l, cutflow->GetBinContent(i));
        out << l << '\t' << cutflow->GetBinContent(i) << '\n';
    }

    out.close();

    // Weighted cutflow
    out.open(cutflowNameWeighted, std::ios::out | std::ios::trunc);

    // Write variation metadata
    out << channel << '\t' << sign << "\n\n";

    // Write cutflow
    TAxis *cutflowWeightedAxis = cutflowWeighted->GetXaxis();
    for (int i = 1; i <= cutflowWeighted->GetNbinsX(); i++) {
        std::string l = cutflowWeightedAxis->GetBinLabel(i);
        if (l.empty()) {
            continue;
        }
        if (l == "charge_OS" || l == "charge_SS") {
            l = "charge";
        }
        cutflowWeightedMap.emplace(l, cutflowWeighted->GetBinContent(i));
        out << l << '\t' << cutflowWeighted->GetBinContent(i) << '\n';
    }

    out.close();

    out.open(cutflowName + ".tex", std::ios::out | std::ios::app);
    writeTableCutflow(out, LeptonSign::string(sign) + R"( \()" + LeptonChannel::latex(channel) + R"(\))", labels, cutflowMap);
    out.close();

    out.open(cutflowNameWeighted + ".tex", std::ios::out | std::ios::app);
    writeTableCutflow(out, LeptonSign::string(sign) + R"( \()" + LeptonChannel::latex(channel) + R"(\))", labels, cutflowWeightedMap);
    out.close();
}

std::string readTableCutflow(const std::string &filename,
                             std::vector<std::string> *labels,
                             std::unordered_map<std::string, double> *cutflow,
                             bool hasMultipleSigns)
{
    std::ifstream in;
    in.open(filename, std::ios::in);

    if (!in.good()) {
        return "";
    }

    int channel{};
    int sign{};
    in >> channel;
    in >> sign;

    while (!in.eof()) {
        std::string label;
        double value{};
        in >> label >> value;

        if (label.empty()) {
            break;
        }

        if (labels != nullptr) {
            labels->push_back(label);
        }

        if (hasMultipleSigns) {
            if (static_cast<LeptonSign::Type>(sign) == LeptonSign::OppositeSign) {
                label.insert(0, "OS_");
            } else if (static_cast<LeptonSign::Type>(sign) == LeptonSign::SameSign) {
                label.insert(0, "SS_");
            }
        }

        cutflow->emplace(label, value);
    }

    if (hasMultipleSigns) {
        return R"(\()" + LeptonChannel::latex(static_cast<LeptonChannel::Type>(channel)) + R"(\))";
    }

    return LeptonSign::string(static_cast<LeptonSign::Type>(sign)) + R"( \()" + LeptonChannel::latex(static_cast<LeptonChannel::Type>(channel)) + R"(\))";
}

void writeTableCutflow(std::ofstream &out,
                       const std::string &label,
                       const std::vector<std::string> &labels,
                       const std::unordered_map<std::string, double> &cutflow,
                       bool hasMultipleSigns,
                       bool outputEfficiency)
{
    // Event cutflow
    out << R"(\begin{tabular}{%)" << '\n';

    if (outputEfficiency) {
        out << '\t' << R"(l @{\,} S[table-format=4.2e-1, table-alignment=right, round-mode=figures, round-precision=3] @{(} S[table-format=1.3, table-alignment=right, round-mode=places, round-precision=3] @{)})";

        if (hasMultipleSigns) {
            out << R"( @{\,} S[table-format=4.2e-1, table-alignment=right, round-mode=figures, round-precision=3] @{(} S[table-format=1.3, table-alignment=right, round-mode=places, round-precision=3] @{)})";
        }
    } else {
        out << '\t' << R"(l @{\,} S[table-format=4.2e-1, table-alignment=right, round-mode=figures, round-precision=3])";

        if (hasMultipleSigns) {
            out << R"( @{\,} S[table-format=4.2e-1, table-alignment=right, round-mode=figures, round-precision=3])";
        }
    }

    out << "}" << '\n';

    out << '\t' << R"(\toprule)" << '\n';

    const int columns = outputEfficiency ? 1 : 0;
    if (hasMultipleSigns) {
        out << "\t " << label << R"( & \multicolumn{)" << columns << R"(}{c}{OS} & \multicolumn{)" << columns << "}{c}{SS}";
    } else {
        out << "\t " << label << R"( & \multicolumn{)" << columns << "}{c}{Yield}";
    }

    out << R"(\\)" << '\n';
    out << '\t' << R"(\midrule)" << '\n';

    double totalOS = DBL_MIN;
    double totalSS = DBL_MIN;
    double total = DBL_MIN;
    for (const std::string &l : labels) {
        if (l.empty()) {
            continue;
        }

        const std::string pl = cutflowLabel(l);

        if (hasMultipleSigns) {
            const double valueOS = cutflow.contains("OS_" + l) ? cutflow.at("OS_" + l) : 0;
            const double valueSS = cutflow.contains("SS_" + l) ? cutflow.at("SS_" + l) : 0;

            if (totalOS == DBL_MIN) {
                totalOS = valueOS;
            }
            if (totalSS == DBL_MIN) {
                totalSS = valueSS;
            }

            if (outputEfficiency) {
                out << std::setprecision(3) << "\t " << pl << " & " << valueOS << " & " << valueOS / totalOS << " & " << valueSS << " & " << valueSS / totalSS << R"( \\)" << '\n';
            } else {
                out << std::setprecision(3) << "\t " << pl << " & " << valueOS << " & " << valueSS << R"( \\)" << '\n';
            }
        } else {
            const double value = cutflow.contains(l) ? cutflow.at(l) : 0;

            if (total == DBL_MIN) {
                total = value;
            }

            if (outputEfficiency) {
                out << std::setprecision(3) << "\t " << pl << " & " << value << " & " << value / total << R"( \\)" << '\n';
            } else {
                out << std::setprecision(3) << "\t " << pl << " & " << value << R"( \\)" << '\n';
            }
        }
    }

    out << '\t' << R"(\bottomrule)" << '\n';
    out << R"(\end{tabular})" << '\n';
}

void writeTableCutflowFull(std::ofstream &out,
                           const std::string &label,
                           const std::vector<std::string> &labels,
                           const std::vector<std::string> &samples,
                           const std::unordered_map<std::string, std::unordered_map<std::string, double>> &cutflows)
{
    // Event cutflow
    out << R"(\begin{tabular}{%)" << '\n';
    out << R"(l @{\,} )";
    for (const std::string &sample : samples) {
        (void)sample;
        out << '\t' << R"(S[table-format=4.2e-1, table-alignment=right, round-mode=figures, round-precision=3])";
    }

    out << "}" << '\n';
    out << '\t' << R"(\toprule)" << '\n';

    out << "\t " << label;

    for (const std::string &sample : samples) {
        out << R"( & \multicolumn{)" << 0 << "}{c}{" << sample << "}";
    }

    out << R"(\\)" << '\n';
    out << '\t' << R"(\midrule)" << '\n';

    for (const std::string &l : labels) {
        if (l.empty()) {
            continue;
        }

        const std::string pl = cutflowLabel(l);
        out << std::setprecision(3) << "\t " << pl;
        for (const std::string &sample : samples) {
            const double value = cutflows.at(sample).contains(l) ? cutflows.at(sample).at(l) : 0;
            out << std::setprecision(3) << " & " << value << '\n';
        }

        out << R"( \\)" << '\n';
    }

    out << '\t' << R"(\bottomrule)" << '\n';
    out << R"(\end{tabular})" << '\n';
}

void tableChiSq(const std::string &filename,
                const std::vector<std::string> &observables,
                const std::vector<std::string> &predictions,
                const std::map<std::pair<std::string, std::string>, double> &chisq,
                const std::map<std::pair<std::string, std::string>, int> &ndf,
                const std::map<std::pair<std::string, std::string>, double> &pval)
{
    const std::string outName = filename + ".tex";
    std::ofstream out;
    out.open(outName, std::ios::out | std::ios::trunc);

    out << R"(\begin{tabular}{%)" << '\n';
    out << '\t' << R"(|c|)" << '\n';
    for (size_t i = 0; i < predictions.size(); i++) {
        out << '\t' << R"(S[table-format=2.2, round-mode=places, round-precision=2]@{\: / \:} S[table-format=1.0] S[table-format=1.3, round-mode=places, round-precision=3] |)" << '\n';
    }
    out << "}" << '\n';
    out << '\t' << R"(\toprule)" << '\n'
        << '\n';
    out << "\t "
        << "Observable";

    for (const std::string &prediction : predictions) {
        out << R"( &)" << '\n'
            << '\t' << R"(\multicolumn{)" << 3 << "}{c|}{" << prediction << "}";
    }
    out << R"( \\)" << '\n';
    out << '\n'
        << '\t' << R"(\midrule)" << '\n'
        << '\n';

    for (size_t i = 0; i < predictions.size(); i++) {
        out << '\t' << R"(&)" << '\n'
            << '\t' << R"(\multicolumn{2}{c}{\(\chi^2\) / NDF} & {\(p\)-value})";
    }
    out << '\t' << R"(\\)"
        << "\n\n";
    out << '\t' << R"(\midrule)"
        << "\n\n";

    for (const std::string &observable : observables) {
        const std::string pl = Quantity::latex(Quantity::type(observable));

        if (pl.find("GeV") != std::string::npos) {
            out << '\t' << pl.substr(0, pl.size() - UNITS_REMOVAL_LENGTH) << '\t'; // Remove GeV units
        } else {
            out << '\t' << pl << '\t';
        }
        for (const std::string &prediction : predictions) {
            if (chisq.at(std::pair(prediction, observable)) > INFINITY_THRESHOLD) {
                out << R"( & \( \infty \))";
            } else {
                out << R"( & )" << chisq.at(std::pair(prediction, observable));
            }
            out << R"( & )" << ndf.at(std::pair(prediction, observable));
            out << R"( & )" << pval.at(std::pair(prediction, observable));
        }
        out << R"( \\ )"
            << "\n";
    }
    out << '\n'
        << '\t' << R"(\bottomrule)" << '\n';
    out << R"(\end{tabular})" << '\n';
    out.close();
}

} // namespace TNAnalysis
