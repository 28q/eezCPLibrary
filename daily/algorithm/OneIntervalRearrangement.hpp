#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneIntervalRearrangement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneIntervalRearrangement.hpp.html
#include "../string/Manacher.hpp"
#include "../string/PrefixFunction.hpp"
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Shortest half-open interval whose reversal changes p into q; [0,0) for equality.
template<class P, class Q>
std::optional<std::pair<std::size_t, std::size_t>> one_reversal(const P& p, const Q& q) {
    const std::size_t n = p.size();
    if (n != q.size()) return std::nullopt;
    std::size_t l = 0, r = n;
    while (l < n && p[l] == q[l]) ++l;
    if (l == n) return std::pair{std::size_t{0}, std::size_t{0}};
    while (p[r - 1] == q[r - 1]) --r; // l is known to differ.
    for (std::size_t i = l, j = r; i < r; ++i)
        if (!(p[i] == q[--j])) return std::nullopt;
    return std::pair{l, r};
}

// Leftmost witnessing interval of exactly k positions, including no-change reversals.
template<class P, class Q>
std::optional<std::pair<std::size_t, std::size_t>>
one_reversal_of_length(const P& p, const Q& q, std::size_t k) {
    const std::size_t n = p.size();
    if (k > n) return std::nullopt;
    const auto core = one_reversal(p, q);
    if (!core) return std::nullopt;
    auto [l, r] = *core;
    if (l == r) {
        if (k <= 1) return std::pair{std::size_t{0}, k};
        const Manacher pal(p);
        for (std::size_t a = 0; a <= n - k; ++a)
            if (pal.is_palindrome(a, a + k)) return std::pair{a, a + k};
        return std::nullopt;
    }
    const auto len = r - l;
    if (k < len || (k - len) % 2) return std::nullopt;
    const auto extra = (k - len) / 2;
    if (extra > l || extra > n - r) return std::nullopt;
    for (std::size_t i = 0; i < extra; ++i)
        if (!(p[l - i - 1] == q[r + i])) return std::nullopt;
    return std::pair{l - extra, r + extra};
}

namespace one_interval_detail {
template<class Seq> struct Slice {
    const Seq& s;
    std::size_t start, length;
    std::size_t size() const { return length; }
    decltype(auto) operator[](std::size_t i) const { return s[start + i]; }
};
} // namespace one_interval_detail

// All normalized left shifts of the specified [l,r) turning the entire p into q.
// Empty interval: {0} for equality. Invalid interval on p: std::out_of_range.
template<class P, class Q>
std::vector<std::size_t> interval_rotation_shifts(
        const P& p, const Q& q, std::size_t l, std::size_t r) {
    const std::size_t n = p.size();
    if (l > r || r > n) throw std::out_of_range("interval_rotation_shifts: invalid interval");
    if (n != q.size()) return {};
    for (std::size_t i = 0; i < l; ++i) if (!(p[i] == q[i])) return {};
    for (std::size_t i = r; i < n; ++i) if (!(p[i] == q[i])) return {};
    const auto m = r - l;
    if (!m) return {0};
    const one_interval_detail::Slice<Q> pattern{q, l, m};
    const auto pi = prefix_function(pattern);
    std::size_t k = 0;
    auto found = [&](std::size_t i) {
        while (k && !(p[l + i] == pattern[k])) k = pi[k - 1];
        if (p[l + i] == pattern[k]) ++k;
        if (k != m) return false;
        k = pi[m - 1];
        return true;
    };
    std::vector<std::size_t> shifts;
    // Stream a full lap plus its first m-1 symbols. No doubled array or 2*m counter.
    for (std::size_t i = 0; i < m; ++i) if (found(i)) shifts.push_back(0);
    for (std::size_t i = 0; i < m - 1; ++i) if (found(i)) shifts.push_back(i + 1);
    return shifts;
}

} // namespace eez::daily
