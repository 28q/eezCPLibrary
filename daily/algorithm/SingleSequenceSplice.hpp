#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleSequenceSplice.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleSequenceSplice.hpp.html
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

namespace eez::daily {

// Every valid start of one contiguous deletion is in the inclusive interval [first,last].
template<class P, class Q>
std::optional<std::pair<std::size_t, std::size_t>>
single_block_deletion_positions(const P& p, const Q& q) {
    const std::size_t n = p.size(), m = q.size();
    if (n < m) return std::nullopt;
    std::size_t prefix = 0, suffix = 0;
    while (prefix < m && p[prefix] == q[prefix]) ++prefix;
    while (suffix < m && p[n - suffix - 1] == q[m - suffix - 1]) ++suffix;
    if (m - suffix > prefix) return std::nullopt;
    return std::pair{m - suffix, prefix};
}

// Insert q[g,g+q.size()-p.size()) at gap g in p. Both bounds are inclusive.
template<class P, class Q>
std::optional<std::pair<std::size_t, std::size_t>>
single_block_insertion_positions(const P& p, const Q& q) {
    return single_block_deletion_positions(q, p);
}

struct SingleElementMoveBox {
    std::size_t removed_first, removed_last;
    std::size_t final_first, final_last;
};

// Remove one element of p and reinsert it at its final 0-based position in q.
// The disjoint closed rectangles describe all (removed index, final index) choices.
template<class P, class Q>
std::vector<SingleElementMoveBox> single_element_moves(const P& p, const Q& q) {
    const std::size_t n = p.size();
    if (q.size() != n) return {};
    std::size_t a = 0;
    while (a < n && p[a] == q[a]) ++a;
    std::vector<SingleElementMoveBox> answer;
    if (a == n) {
        // Staying within a maximal run of equal elements makes exactly no change.
        for (std::size_t l = 0; l < n;) {
            std::size_t r = l + 1;
            while (r < n && p[l] == p[r]) ++r;
            answer.push_back({l, r - 1, l, r - 1});
            l = r;
        }
        return answer;
    }
    std::size_t b = n - 1;
    while (p[b] == q[b]) --b;
    auto add_extensions = [&](std::size_t source, bool to_right) {
        std::size_t l = a, r = b;
        while (l && p[l - 1] == p[source]) --l;
        while (r + 1 < n && p[r + 1] == p[source]) ++r;
        if (to_right) answer.push_back({l, a, b, r});
        else answer.push_back({b, r, l, a});
    };
    if (p[a] == q[b]) {
        auto t = a;
        while (t < b && p[t + 1] == q[t]) ++t;
        if (t == b) add_extensions(a, true);
    }
    if (p[b] == q[a]) {
        auto t = a;
        while (t < b && p[t] == q[t + 1]) ++t;
        if (t == b) add_extensions(b, false);
    }
    return answer;
}

} // namespace eez::daily
