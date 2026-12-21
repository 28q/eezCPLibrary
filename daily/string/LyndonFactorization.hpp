#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/LyndonFactorization.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LyndonFactorization.hpp.html
#include <cstddef>
#include <functional>
#include <vector>

namespace eez::daily {

template<class Seq, class Less = std::less<>>
std::vector<std::size_t> lyndon_factor_boundaries(const Seq& s, Less less = {}) {
    const std::size_t n = s.size();
    std::vector<std::size_t> cuts{0};
    for (std::size_t i = 0; i < n;) {
        auto j = i + 1, k = i;
        while (j < n && !less(s[j], s[k])) {
            k = less(s[k], s[j]) ? i : k + 1;
            ++j;
        }
        const auto len = j - k;
        while (i <= k) {
            i += len;
            cuts.push_back(i);
        }
    }
    return cuts;
}

struct CyclicRotation {
    std::size_t start = 0;
    std::size_t period = 0;
};

template<class Seq, class Less = std::less<>>
CyclicRotation minimal_cyclic_rotation(const Seq& s, Less less = {}) {
    const std::size_t n = s.size();
    const auto at = [&](std::size_t i) -> decltype(auto) { return s[i < n ? i : i - n]; };
    CyclicRotation out;
    // Duval's algorithm on the virtual concatenation S + S.
    for (std::size_t i = 0; i < n;) {
        out.start = i;
        auto j = i + 1, k = i;
        while (j < n + n && !less(at(j), at(k))) {
            k = less(at(k), at(j)) ? i : k + 1;
            ++j;
        }
        out.period = j - k;
        while (i <= k) i += out.period;
    }
    return out;
}

} // namespace eez::daily
