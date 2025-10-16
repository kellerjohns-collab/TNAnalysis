#ifndef TN_HELPERS_
#define TN_HELPERS_

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace TNAnalysis
{

// Template helpers
template <typename T>
bool contains(const std::vector<T> &vector,
              const T &value)
{
    auto result = std::ranges::find(vector, value);
    return result != std::end(vector);
}

template <typename T>
size_t indexOf(const std::vector<T> &vector,
               const T &value)
{
    auto result = std::ranges::find(vector, value);
    if (result != std::end(vector)) {
        return result - std::begin(vector);
    }
    return -1;
}

template <typename T>
std::vector<T> join(const std::vector<T> &a,
                    const std::vector<T> &b)
{
    std::vector<T> ab;
    ab.reserve(a.size() + b.size());
    ab.insert(ab.end(), a.begin(), a.end());
    ab.insert(ab.end(), b.begin(), b.end());
    return ab;
}

template <typename T>
std::vector<T> joinWithMove(std::vector<T> a,
                            std::vector<T> b)
{
    std::vector<T> ab;
    ab.reserve(a.size() + b.size());
    ab.insert(ab.end(), std::make_move_iterator(a.begin()), std::make_move_iterator(a.end()));
    ab.insert(ab.end(), std::make_move_iterator(b.begin()), std::make_move_iterator(b.end()));
    return ab;
}

template <typename T>
bool isEqual(const std::vector<T> &a,
             const std::vector<T> &b)
{
    if (a.size() != b.size()) {
        return false;
    }

    for (size_t i = 0; i < a.size(); i++) {
        if (a[i] != b[i]) {
            return false;
        }
    }

    return true;
}

// Strings
std::string replaceAll(const std::string &string,
                       const std::string &search,
                       const std::string &replace);

std::vector<std::string> stringSplit(const std::string &string,
                                     char delimiter);
std::vector<std::string> stringSplit(const std::string &string,
                                     const std::string &delimiter);
std::string stringJoin(const std::vector<std::string> &stringList,
                       const std::string &delimiter);

size_t extractCommonPrefix(const std::string &a,
                           const std::string &b);

std::string tolower(const std::string &string);

// Scales
std::vector<double> linearScale(uint16_t N,
                                double start,
                                double end,
                                bool rounded = true);

std::vector<double> logScale(uint16_t N,
                             double start,
                             double end,
                             bool rounded = true);

bool equidistantScale(const std::vector<double> &scale);

// Histograms
double sum(const std::vector<double> &values);

size_t placeInBin(double value,
                  const std::vector<double> &edges);

} // namespace TNAnalysis

#endif // TN_HELPERS_
