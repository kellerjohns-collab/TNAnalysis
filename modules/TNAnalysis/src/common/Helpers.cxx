#include "common/Helpers.h"

#include "common/Constants.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace TNAnalysis
{

std::string replaceAll(const std::string &string,
                       const std::string &search,
                       const std::string &replace)
{
    if (string.empty()) {
        return string;
    }

    std::string s = string;
    for (size_t pos = 0;; pos += replace.length()) {
        // Locate the substring to replace
        pos = s.find(search, pos);
        if (pos == std::string::npos) {
            break;
        }
        // Replace by erasing and inserting
        s.erase(pos, search.length());
        s.insert(pos, replace);
    }

    return s;
}

std::vector<std::string> stringSplit(const std::string &string,
                                     char delimiter)
{
    std::string::size_type b = 0;
    std::vector<std::string> result;

    while ((b = string.find_first_not_of(delimiter, b)) != std::string::npos) {
        const std::string::size_type e = string.find_first_of(delimiter, b);
        result.push_back(string.substr(b, e - b));
        b = e;
    }

    return result;
}

std::vector<std::string> stringSplit(const std::string &string,
                                     const std::string &delimiter)
{
    if (string.find(delimiter) == std::string::npos) {
        return {string};
    }

    std::string::size_type b = 0;
    std::vector<std::string> result;

    while ((b = string.find_first_not_of(delimiter, b)) != std::string::npos) {
        const std::string::size_type e = string.find_first_of(delimiter, b);
        result.push_back(string.substr(b, e - b));
        b = e;
    }

    return result;
}

std::string stringJoin(const std::vector<std::string> &stringList,
                       const std::string &delimiter)
{
    std::string out;
    for (size_t i{}; i < stringList.size(); i++) {
        out.append(stringList[i]);
        if (i < stringList.size() - 1) {
            out.append(delimiter);
        }
    }
    return out;
}

size_t extractCommonPrefix(const std::string &a,
                           const std::string &b)
{
    size_t i{1};
    while (a.compare(0, i, b, 0, i) == 0) {
        i++;
    }

    return i;
}

std::string tolower(const std::string &string)
{
    std::string out = string;
    std::ranges::transform(out, out.begin(), [](unsigned char c) { return std::tolower(c); });
    return out;
}

std::vector<double> linearScale(uint16_t N,
                                double start,
                                double end,
                                bool rounded)
{
    const double f = (end - start) / N;

    std::vector<double> edges;
    edges.reserve(N + 1);
    for (uint16_t i = 0; i <= N; i++) {
        if (rounded) {
            edges.push_back(std::round(start + (i * f)));
        } else {
            edges.push_back(start + (i * f));
        }
    }

    return edges;
}

std::vector<double> logScale(uint16_t N,
                             double start,
                             double end,
                             bool rounded)
{
    const double f = std::pow(end / start, 1.0 / N);

    std::vector<double> edges;
    edges.reserve(N + 1);
    for (uint16_t i = 0; i <= N; i++) {
        if (rounded) {
            edges.push_back(std::round(start * std::pow(f, i)));
        } else {
            edges.push_back(start * std::pow(f, i));
        }
    }

    return edges;
}

bool equidistantScale(const std::vector<double> &scale)
{
    if (scale.size() < 3) {
        return true;
    }

    for (size_t i = 0; i < scale.size() - 2; i++) {
        if (std::abs((scale[i + 1] - scale[i]) - (scale[i + 2] - scale[i + 1])) > PRECISION) {
            return false;
        }
    }

    return true;
}

double sum(const std::vector<double> &values)
{
    double value{};
    for (const double &v : values) {
        value += v;
    }
    return value;
}

size_t placeInBin(double value,
                  const std::vector<double> &edges)
{
    if (edges.empty()) {
        return -1;
    }

    if (value < edges[0]) {
        return 0;
    }

    if (value >= edges[edges.size() - 1]) {
        return edges.size();
    }

    for (size_t i = 0; i < edges.size(); i++) {
        if (value >= edges[i] && value < edges[i + 1]) {
            return i + 1;
        }
    }

    return -1;
}

} // namespace TNAnalysis
