#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctApprovalBallotEligibility.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctApprovalBallotEligibility.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<bool> distinct_approval_ballot_eligibility(std::span<const std::uint32_t> a,
                                                              std::uint32_t judges, unsigned v,
                                                              unsigned p) {
    using U = std::uint64_t;
    std::size_t n = a.size();
    if (n > 1000000 || v > n || p > n)
        throw std::invalid_argument("ballot size or quota");
    std::vector<bool> z(n);
    if (!p)
        return z;
    std::vector<std::size_t> o(n);
    std::iota(o.begin(), o.end(), 0);
    std::sort(o.begin(), o.end(), [&](auto i, auto j) { return a[i] > a[j]; });
    std::vector<U> s(n + 1);
    for (std::size_t i = 0; i < n; ++i)
        s[i + 1] = s[i] + a[o[i]];
    for (std::size_t i = 0; i < n; ++i) {
        if (i < p) {
            z[o[i]] = true;
            continue;
        }
        U top = U(a[o[i]]) + (v ? judges : 0);
        if (top < a[o[p - 1]])
            continue;
        U cap = U(judges) * (n - i + p - 1) + top * (i - p + 1) - (s[i] - s[p - 1]);
        z[o[i]] = cap >= U(judges) * v;
    }
    return z;
}
} // namespace eez::daily
