#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BurrowsWheelerTransform.hpp
// https://28q.github.io/eezCPLibrary/daily/string/BurrowsWheelerTransform.hpp.html
#include "SuffixIndex.hpp"
#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace eez::daily {

struct BurrowsWheelerTransform {
    std::string last;
    std::size_t primary; // Position of the removed sentinel in the full last column.
};

inline BurrowsWheelerTransform burrows_wheeler_transform(std::string_view s) {
    if (s.empty()) return {{}, 0};
    const SuffixIndex index(s);
    BurrowsWheelerTransform out{{}, 0};
    out.last.reserve(s.size());
    out.last.push_back(s.back()); // The sentinel-only suffix sorts first.
    const auto sa = index.suffix_array();
    for (std::size_t i = 0; i < sa.size(); ++i)
        if (sa[i]) out.last.push_back(s[sa[i] - 1]);
        else out.primary = i + 1;
    return out;
}

inline std::string inverse_burrows_wheeler(const BurrowsWheelerTransform& t) {
    const std::size_t n = t.last.size();
    if (t.primary > n || n == std::numeric_limits<std::size_t>::max())
        throw std::invalid_argument("invalid Burrows-Wheeler primary row");
    std::array<std::size_t, 256> count{};
    for (unsigned char c : t.last) ++count[c];
    for (std::size_t i = 0, sum = 1; i < count.size(); ++i) {
        const auto add = count[i];
        count[i] = sum;
        sum += add;
    }
    const auto last = [&](std::size_t i) { return t.last[i - (i > t.primary)]; };
    std::vector<std::size_t> lf(n + 1);
    for (std::size_t i = 0; i <= n; ++i)
        if (i != t.primary) lf[i] = count[static_cast<unsigned char>(last(i))]++;
    std::string out(n, '\0');
    std::size_t row = t.primary;
    for (std::size_t i = n; i > 0; --i) {
        row = lf[row];
        if (row == t.primary) throw std::invalid_argument("Burrows-Wheeler data has multiple cycles");
        out[i - 1] = last(row);
    }
    return out;
}

} // namespace eez::daily
