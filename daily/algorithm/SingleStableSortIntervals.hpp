#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleStableSortIntervals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleStableSortIntervals.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <vector>

namespace eez::daily {

// Valid half-open intervals [l,r) satisfy these inclusive endpoint bounds AND l <= r.
struct StableSortIntervalRegion {
    std::size_t l_first, l_last, r_first, r_last;
    bool contains(std::size_t l, std::size_t r) const {
        return l_first <= l && l <= l_last && r_first <= r && r <= r_last && l <= r;
    }
};

// Find every interval whose single stable sort under comp changes p into q.
// comp compares keys; operator== compares the full records, including any payload.
template<class P, class Q, class Compare = std::less<>>
std::vector<StableSortIntervalRegion> single_stable_sort_intervals(
        const P& p, const Q& q, Compare comp = {}) {
    const std::size_t n = p.size();
    if (n != q.size()) return {};
    std::size_t a = 0;
    while (a < n && p[a] == q[a]) ++a;
    if (a == n) {
        // Partition by *left* endpoint so each empty boundary interval occurs only once.
        std::vector<StableSortIntervalRegion> regions;
        std::size_t s = 0;
        for (std::size_t i = 1; i < n; ++i) if (comp(q[i], q[i - 1])) {
            regions.push_back({s, i - 1, s, i});
            s = i;
        }
        regions.push_back({s, n, s, n}); // includes [n,n), also for empty p
        return regions;
    }
    std::size_t b = n;
    while (p[b - 1] == q[b - 1]) --b;

    // Build each equal-key run of the proposed sorted core [a,b).
    struct Run { std::size_t first, next, end; };
    std::vector<Run> runs{{a, a, b}};
    for (std::size_t t = a + 1; t < b; ++t) {
        if (comp(q[t], q[t - 1])) return {};
        if (comp(q[t - 1], q[t])) {
            runs.back().end = t;
            runs.push_back({t, t, b});
        }
    }
    // Stable sort preserves the exact arrival order within each key class.
    // Binary search on the runs, not on all M records, and never copy an element.
    for (std::size_t t = a; t < b; ++t) {
        auto it = std::lower_bound(runs.begin(), runs.end(), p[t],
            [&](const Run& run, const auto& value) { return comp(q[run.first], value); });
        if (it == runs.end() || it->next == it->end || !(p[t] == q[it->next])) return {};
        ++it->next;
    }
    std::size_t l = a, r = b;
    while (l && !comp(q[l], q[l - 1])) --l;
    while (r < n && !comp(q[r], q[r - 1])) ++r;
    return {{l, a, b, r}};
}

} // namespace eez::daily
