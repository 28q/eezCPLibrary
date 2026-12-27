#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicUnitMultisetCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicUnitMultisetCount.hpp.html
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint32_t dyadic_unit_multiset_count(unsigned n, unsigned k, std::uint32_t mod = 998244353) {
    if (!mod || n > 3000)
        throw std::out_of_range("dyadic partition domain");
    if (k > n)
        return 0;
    std::vector<std::uint32_t> prev(n + 1), cur(n + 1);
    prev[0] = 1 % mod;
    for (unsigned i = 1; i <= n; ++i) {
        cur[0] = 0;
        for (unsigned j = i; j; --j)
            cur[j] = static_cast<std::uint32_t>((std::uint64_t(prev[j - 1]) + (j <= i / 2 ? cur[2 * j] : 0)) %
                                                mod);
        prev.swap(cur);
    }
    return prev[k];
}
} // namespace eez::daily
