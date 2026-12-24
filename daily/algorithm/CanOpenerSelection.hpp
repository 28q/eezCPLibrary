#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CanOpenerSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CanOpenerSelection.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_openable_can_value_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_openable_can_value_detail
inline std::uint64_t maximum_openable_can_value(std::span<const std::uint32_t> ready,
                                                std::span<const std::uint32_t> locked,
                                                std::span<const std::uint32_t> openers,
                                                std::uint32_t k) {
    using namespace maximum_openable_can_value_detail;

    check(ready.size());
    check(locked.size());
    check(openers.size());
    auto sorted = [](auto s) {
        std::vector<std::uint32_t> a(s.begin(), s.end());
        std::sort(a.rbegin(), a.rend());
        return a;
    };
    auto r = sorted(ready), l = sorted(locked), o = sorted(openers);
    std::vector<U> pref{0};
    for (U x : r)
        pref.push_back(pref.back() + x);
    U best = pref[std::min<std::size_t>(k, r.size())], val = 0, cap = 0;
    std::size_t t = 0;
    for (std::size_t j = 1; j <= l.size() && j <= k; ++j) {
        val += l[j - 1];
        while (cap < j && t < o.size())
            cap += o[t++];
        if (cap < j || U(j) + t > k)
            break;
        best = std::max(best, val + pref[std::min<std::size_t>(k - j - t, r.size())]);
    }
    return best;
}
} // namespace eez::daily
