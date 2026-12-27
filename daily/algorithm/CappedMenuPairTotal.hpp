#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedMenuPairTotal.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedMenuPairTotal.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t capped_menu_pair_total(std::vector<std::uint32_t> a, std::vector<std::uint32_t> b,
                                            std::uint32_t cap) {
    using U = std::uint64_t;
    if (a.size() > 1000000 || b.size() > 1000000)
        throw std::length_error("menu sizes");
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    auto j = b.size();
    U sum = std::accumulate(b.begin(), b.end(), U(0)), ans = 0;
    for (auto x : a) {
        while (j && U(x) + b[j - 1] > cap)
            sum -= b[--j];
        U gain = U(x) * j + sum + U(cap) * (b.size() - j);
        if (gain > std::numeric_limits<U>::max() - ans)
            throw std::overflow_error("menu sum");
        ans += gain;
    }
    return ans;
}
} // namespace eez::daily
