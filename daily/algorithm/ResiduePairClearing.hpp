#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResiduePairClearing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ResiduePairClearing.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace residue_pair_clearable_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace residue_pair_clearable_detail
inline bool residue_pair_clearable(std::span<const std::uint32_t> a, std::uint32_t m,
                                   std::uint32_t t) {
    using namespace residue_pair_clearable_detail;

    check(a.size());
    if (!m || t >= m || a.size() % 2)
        return false;
    std::map<U, U> f;
    for (auto x : a)
        ++f[x % m];
    for (auto [r, c] : f) {
        U s = (U(t) + m - r) % m;
        if (r == s) {
            if (c % 2)
                return false;
        } else {
            auto jt = f.find(s);
            if (jt == f.end() || c != jt->second)
                return false;
        }
    }
    return true;
}
} // namespace eez::daily
