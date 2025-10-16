#ifndef TN_TTBARNNLOREWEIGHTING_H_
#define TN_TTBARNNLOREWEIGHTING_H_

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class TH1;

namespace TNAnalysis
{

class TTbarNNLOReweighting
{
public:
    explicit TTbarNNLOReweighting(const std::string &inputDirectory,
                                  int sampleId = 0,
                                  int systematicsVariation = 0,
                                  bool theory = false);

    [[nodiscard]] bool enabled() const { return _enabled; };
    [[nodiscard]] double reweight(double x,
                                  size_t index = 0) const;
    [[nodiscard]] double getWeight(double topPt,
                                   double antiTopPt,
                                   double ttbarM,
                                   double ttbarPt) const;

    [[nodiscard]] TTbarNNLOReweighting *getVariation(int variation) const;

    static int sampleToId(const std::string &id);

private:
    bool _enabled{};

    std::vector<std::unique_ptr<TH1>> _histNNLO;
    std::vector<std::unique_ptr<TH1>> _histMC;
    std::vector<std::string> _reweightingList;

    std::unique_ptr<TTbarNNLOReweighting> _ttbarNNLOMuR1up;
    std::unique_ptr<TTbarNNLOReweighting> _ttbarNNLOMuR1down;
    std::unique_ptr<TTbarNNLOReweighting> _ttbarNNLOMuF1up;
    std::unique_ptr<TTbarNNLOReweighting> _ttbarNNLOMuF1down;
};

} // namespace TNAnalysis

#endif // TN_TTBARNNLOREWEIGHTING_H_
