#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ZAlgorithm.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ZAlgorithm.hpp.html
#include <algorithm>
#include <cstddef>
#include <vector>

namespace eez::daily {

template<class Seq>
std::vector<std::size_t> z_algorithm(const Seq& s) {
    const std::size_t n = s.size();
    std::vector<std::size_t> z(n);
    if (!n) return z;
    z[0] = n;
    for (std::size_t i = 1, l = 0, r = 0; i < n; ++i) {
        if (i < r) z[i] = std::min(r - i, z[i - l]);
        while (z[i] < n - i && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    return z;
}

} // namespace eez::daily
