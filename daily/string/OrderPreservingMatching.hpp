#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/OrderPreservingMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/string/OrderPreservingMatching.hpp.html
#include <cstddef>
#include <functional>
#include <iterator>
#include <numeric>
#include <set>
#include <vector>

namespace eez::daily {

// Find windows with the same pairwise <, =, > relations as the pattern.
template<class Text, class Pattern, class Compare = std::less<>>
std::vector<std::size_t> order_preserving_occurrences(const Text& text, const Pattern& pattern,
                                                       Compare cmp = {}) {
    const std::size_t n = text.size(), m = pattern.size();
    if (!m) {
        std::vector<std::size_t> out(n + 1);
        std::iota(out.begin(), out.end(), std::size_t{0});
        return out;
    }
    if (m > n) return {};
    struct Bound { std::size_t lower, upper, equal; };
    std::vector<Bound> bounds(m, {m, m, m});
    const auto less_at = [&](std::size_t i, std::size_t j) { return cmp(pattern[i], pattern[j]); };
    std::set<std::size_t, decltype(less_at)> seen(less_at);
    for (std::size_t i = 0; i < m; ++i) {
        const auto it = seen.lower_bound(i);
        if (it != seen.end() && !less_at(i, *it)) {
            bounds[i].equal = *it;
        } else {
            if (it != seen.end()) bounds[i].upper = *it;
            if (it != seen.begin()) bounds[i].lower = *std::prev(it);
            seen.insert(it, i);
        }
    }
    const auto fits = [&](const auto& seq, std::size_t i, std::size_t k) {
        const auto [lo, hi, eq] = bounds[k];
        const auto start = i - k;
        if (eq != m) return !cmp(seq[i], seq[start + eq]) && !cmp(seq[start + eq], seq[i]);
        return (lo == m || cmp(seq[start + lo], seq[i])) &&
               (hi == m || cmp(seq[i], seq[start + hi]));
    };
    std::vector<std::size_t> pi(m), out;
    for (std::size_t i = 1, k = 0; i < m; ++i) {
        while (k && !fits(pattern, i, k)) k = pi[k - 1];
        if (fits(pattern, i, k)) ++k;
        pi[i] = k;
    }
    for (std::size_t i = 0, k = 0; i < n; ++i) {
        while (k && !fits(text, i, k)) k = pi[k - 1];
        if (fits(text, i, k)) ++k;
        if (k == m) {
            out.push_back(i + 1 - m);
            k = pi[k - 1];
        }
    }
    return out;
}

} // namespace eez::daily
