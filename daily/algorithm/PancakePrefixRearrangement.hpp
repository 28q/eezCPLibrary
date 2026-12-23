#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PancakePrefixRearrangement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PancakePrefixRearrangement.hpp.html
#include "../tree/LinkCutPathFold.hpp"
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace pancake_prefix_detail {
// 'target' is a permutation of original occurrence IDs; length fits in int.
inline std::vector<int> direct(const std::vector<int>& target) {
    const int n = static_cast<int>(target.size());
    std::vector<int> cur(n), ops;
    std::iota(cur.begin(),cur.end(),0);
    for (int m = n; m > 1; --m) {
        const int x = target[m - 1];
        if (cur[m - 1] == x) continue;
        const auto pos = std::find(cur.begin(),cur.begin() + m,x);
        if (pos != cur.begin()) {
            ops.push_back(static_cast<int>(pos - cur.begin()) + 1);
            std::reverse(cur.begin(),pos + 1);
        }
        ops.push_back(m);
        std::reverse(cur.begin(),cur.begin() + m);
    }
    return ops;
}

inline std::vector<int> path(const std::vector<int>& target) {
    const int n = static_cast<int>(target.size());
    if (n < 2) return {};
    // The monoid values are unused; path_size / kth_on_path carry the geometry.
    auto nothing = [](unsigned char, unsigned char) { return static_cast<unsigned char>(0); };
    LinkCutPathFold<unsigned char,decltype(nothing)> tree(std::vector<unsigned char>(n),0,nothing);
    for (int i = 1; i < n; ++i) tree.link(i-1,i);
    int head = 0, tail = n-1;
    std::vector<int> ops;
    for (int m=n; m>1; --m) {
        const int x = target[m-1];
        if (x == tail) { tail = *tree.kth_on_path(tail,head,1); continue; }
        if (x == head) {
            const int next = *tree.kth_on_path(head,tail,1);
            ops.push_back(m); head = tail; tail = next;
            continue;
        }
        // U x V  -->  x rev(U) V  -->  rev(V) U x.
        const int left = *tree.kth_on_path(x,head,1);
        const int right = *tree.kth_on_path(x,tail,1);
        ops.push_back(*tree.path_size(head,x));
        ops.push_back(m);
        tree.cut(x,right); tree.link(head,right);
        head = tail; tail = left; // x is no longer on the active path.
    }
    return ops;
}
} // namespace pancake_prefix_detail

// Each returned k reverses [0,k). Equal values under comp are interchangeable.
// This is a constructive bound, not a minimum-distance algorithm.
template<class Seq, class Compare = std::less<>>
std::optional<std::vector<int>> pancake_prefix_rearrangement(
        const Seq& p, const Seq& q, Compare comp = {}) {
    if (p.size() != q.size()) return std::nullopt;
    std::size_t m = p.size();
    auto equal = [&](const auto& x,const auto& y) { return !comp(x,y) && !comp(y,x); };
    while (m && equal(p[m-1],q[m-1])) --m;
    if (!m) return std::vector<int>{};
    if (m > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("pancake prefix length exceeds int");
    // If one prefix flip suffices, the first and last mismatches must be mirrors.
    std::size_t a=0;
    while (equal(p[a],q[a])) ++a; // m-1 is known to differ.
    if (a <= p.size()-m && a <= static_cast<std::size_t>(std::numeric_limits<int>::max())-m) {
        const auto k=a+m;
        bool reversed=true;
        for (std::size_t i=0;i<k && reversed;++i) reversed=equal(p[k-1-i],q[i]);
        if (reversed) return std::vector<int>{static_cast<int>(k)};
    }
    std::map<typename Seq::value_type,std::vector<int>,Compare> occurrence(comp);
    for (int i=static_cast<int>(m); i-- > 0;) occurrence[p[i]].push_back(i);
    std::vector<int> target;
    target.reserve(m);
    for (std::size_t i=0;i<m;++i) {
        auto it = occurrence.find(q[i]);
        if (it == occurrence.end() || it->second.empty()) return std::nullopt;
        target.push_back(it->second.back()); it->second.pop_back();
    }
    if (m <= 4096) return pancake_prefix_detail::direct(target);
    return pancake_prefix_detail::path(target);
}
} // namespace eez::daily
