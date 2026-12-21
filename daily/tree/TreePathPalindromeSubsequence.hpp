#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathPalindromeSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreePathPalindromeSubsequence.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class TreePathPalindromeSubsequence {
    using Cell = std::uint16_t;
    static constexpr Cell missing = std::numeric_limits<Cell>::max();
    int n = 0, best = 0;
    std::vector<Cell> hop, dp;

    void check(int u) const {
        if (u < 0 || u >= n) throw std::out_of_range("tree palindrome endpoint");
    }
    int step(int u,int v) const { return hop[static_cast<std::size_t>(v)*n+u]; }
    Cell& get(int u,int v) { return dp[index(u,v)]; }
    Cell get(int u,int v) const { return dp[index(u,v)]; }
    static std::size_t index(int u,int v) {
        if (u > v) std::swap(u,v);
        return static_cast<std::size_t>(v)*(v+1)/2+u;
    }

public:
    template<class Labels>
    TreePathPalindromeSubsequence(const Labels& labels,std::span<const std::pair<int,int>> edges) {
        if (labels.size() > missing) throw std::length_error("tree palindrome too many vertices");
        n = static_cast<int>(labels.size());
        if (edges.size() != static_cast<std::size_t>(n ? n-1 : 0))
            throw std::invalid_argument("expected a tree");
        if (!n) return;
        const std::size_t vn = n;
        if (vn > hop.max_size()/vn || vn+1 > dp.max_size()/vn)
            throw std::length_error("tree palindrome table");
        std::vector<std::vector<int>> g(n);
        for (auto [u,v] : edges) {
            check(u); check(v);
            g[u].push_back(v); g[v].push_back(u);
        }
        hop.assign(vn*vn,missing);
        std::vector<int> visit;
        visit.reserve(n);
        for (int r = 0; r < n; ++r) {
            auto* row = hop.data()+static_cast<std::size_t>(r)*vn;
            visit.clear(); visit.push_back(r); row[r] = static_cast<Cell>(r);
            for (std::size_t i = 0; i < visit.size(); ++i) {
                const int u = visit[i];
                for (int v : g[u]) if (row[v] == missing) { row[v] = static_cast<Cell>(u); visit.push_back(v); }
            }
            if (visit.size() != vn) throw std::invalid_argument("expected a connected tree");
        }

        dp.assign(vn*(vn+1)/2,0);
        best = 1;
        for (int u = 0; u < n; ++u) get(u,u) = 1;
        std::vector<std::pair<int,int>> pending;
        for (int u = 0; u < n; ++u) for (int v = u+1; v < n; ++v) {
            if (get(u,v)) continue;
            pending.emplace_back(u,v);
            while (!pending.empty()) {
                const auto [a,b] = pending.back();
                const int c = step(a,b), d = step(b,a);
                if (!get(c,b)) { pending.emplace_back(c,b); continue; }
                if (!get(a,d)) { pending.emplace_back(a,d); continue; }
                int j = std::max(get(c,b),get(a,d));
                if (labels[a] == labels[b]) {
                    if (c == b) j = 2;
                    else {
                        if (!get(c,d)) { pending.emplace_back(c,d); continue; }
                        j = std::max(j,2+get(c,d));
                    }
                }
                get(a,b) = static_cast<Cell>(j);
                best = std::max(best,j);
                pending.pop_back();
            }
        }
    }

    int size() const { return n; }
    int maximum_length() const { return best; }
    int length(int u,int v) const { check(u); check(v); return get(u,v); }
    std::vector<int> subsequence(int u,int v) const {
        check(u); check(v);
        std::vector<int> left,right;
        left.reserve(get(u,v));
        for (;;) {
            if (u == v) { left.push_back(u); break; }
            const int a = step(u,v), b = step(v,u), target = get(u,v);
            if (get(a,v) == target) { u = a; continue; }
            if (get(u,b) == target) { v = b; continue; }
            left.push_back(u); right.push_back(v);
            if (a == v) break;
            u = a; v = b;
        }
        left.insert(left.end(),right.rbegin(),right.rend());
        return left;
    }
};

} // namespace eez::daily
