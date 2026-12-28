#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PaidPrefixPermutationInventory.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PaidPrefixPermutationInventory.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::uint64_t, std::uint32_t>
paid_prefix_permutation_inventory(std::vector<std::uint32_t> a, std::uint32_t erase, std::uint32_t insert) {
    using U = std::uint64_t;
    if (a.size() > 1000000)
        throw std::length_error("items");
    std::sort(a.begin(), a.end());
    if (!a.empty() && !a[0])
        throw std::invalid_argument("positive value");
    bool one = !a.empty() && a[0] == 1;
    std::pair<U, std::uint32_t> best{(a.size() - one) * U(erase) + (!one) * U(insert), 1};
    U k = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (!i || a[i - 1] != a[i]) {
            ++k;
            U deleted = (a.size() - k) * erase, holes = a[i] - k;
            if (deleted <= best.first && (!holes || insert <= (best.first - deleted) / holes))
                best = std::min(best, std::pair<U, std::uint32_t>{deleted + holes * insert, a[i]});
        }
    return best;
}
} // namespace eez::daily
