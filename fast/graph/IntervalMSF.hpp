#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/IntervalMSF.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/IntervalMSF.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::interval_msf {
struct Edge { int u, v; long long weight; int l, r; };
struct Snapshot { __int128_t weight; int components; };
struct Result {
    std::vector<Snapshot> at;
    std::vector<std::vector<std::pair<int,int>>> active; // selected, not merely present
};

namespace detail {
struct Dsu {
    std::vector<int> p;
    explicit Dsu(int n) : p(n,-1) {}
    int root(int v) {
        int a = v;
        while (p[a] >= 0) a = p[a];
        while (v != a) {
            int u = p[v];
            p[v] = a;
            v = u;
        }
        return a;
    }
    bool join(int u,int v) {
        u = root(u);
        v = root(v);
        if (u == v) return false;
        if (p[u] > p[v]) std::swap(u,v);
        p[u] += p[v];
        p[v] = u;
        return true;
    }
};
struct Candidate { int u, v, id, l, r; };
} // namespace detail

// Offline Kruskal for every integer time 0..times-1. Ties use input order.
inline Result solve(int n,int times,const std::vector<Edge>& edges) {
    if (n < 0 || times < 0) throw std::invalid_argument("negative size");
    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("too many edges");
    using Candidates = std::vector<detail::Candidate>;
    Candidates all;
    std::vector<int> events;
    all.reserve(edges.size());
    events.reserve(2*edges.size());
    for (int i = 0; i < int(edges.size()); ++i) {
        auto [u,v,w,l,r] = edges[i];
        if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range("vertex index");
        if (l < 0 || l > r || r > times) throw std::out_of_range("invalid interval");
        if (u == v || l == r) continue;
        all.push_back({u,v,i,l,r});
        if (l > 0) events.push_back(l);
        if (r < times) events.push_back(r);
    }
    std::sort(all.begin(),all.end(),[&](const auto& a,const auto& b) {
        long long x = edges[a.id].weight, y = edges[b.id].weight;
        return x != y ? x < y : a.id < b.id;
    });
    std::sort(events.begin(),events.end());
    detail::Dsu fixed(n), worst(n), contracted(n);
    Result out;
    out.at.resize(times);
    out.active.resize(edges.size());
    using It = std::vector<int>::const_iterator;
    auto rec = [&](auto&& self,int l,int r,It first,It last,Candidates list,Snapshot base)->void {
        // Reinitialize touched endpoints only. No ancestor uses these DSUs
        // after descent: each child already receives contracted coordinates.
        for (const auto& e : list) {
            fixed.p[e.u] = fixed.p[e.v] = -1;
            worst.p[e.u] = worst.p[e.v] = -1;
            contracted.p[e.u] = contracted.p[e.v] = -1;
        }
        for (const auto& e : list) if (e.l > l || e.r < r) worst.join(e.u,e.v);
        std::size_t keep = 0;
        for (const auto& e : list) {
            if (e.l > l || e.r < r) {
                list[keep++] = e;
                continue;
            }
            // A fixed edge rejected even in the absence of partial edges
            // never wins. An edge accepted with ALL partial edges first
            // must win at every time in this interval.
            if (!fixed.join(e.u,e.v)) continue;
            if (!worst.join(e.u,e.v)) {
                list[keep++] = e;
                continue;
            }
            contracted.join(e.u,e.v);
            --base.components;
            base.weight += edges[e.id].weight;
            auto& runs = out.active[e.id];
            if (!runs.empty() && runs.back().second == l) runs.back().second = r;
            else runs.emplace_back(l,r);
        }
        if (!keep) {
            std::fill(out.at.begin()+l,out.at.begin()+r,base);
            return;
        }

        // Split by endpoint multiplicity, not by elapsed time. There are
        // <=2 retained candidates per interior endpoint, so even with a
        // highly skewed timeline outstanding siblings occupy linear space.
        It mid = first+(last-first)/2;
        const int t = *mid;
        It a = std::lower_bound(first,mid,t), b = std::upper_bound(mid,last,t);
        Candidates left,right;
        left.reserve(keep);
        right.reserve(keep);
        for (std::size_t i = 0; i < keep; ++i) {
            auto e = list[i];
            e.u = contracted.root(e.u);
            e.v = contracted.root(e.v);
            if (e.u == e.v) continue;
            if (e.l < t) left.push_back(e);
            if (e.r > t) right.push_back(e);
        }
        Candidates().swap(list);
        self(self,l,t,first,a,std::move(left),base);
        self(self,t,r,b,last,std::move(right),base);
    };
    rec(rec,0,times,events.begin(),events.end(),std::move(all),Snapshot{0,n});
    return out;
}
} // namespace eez::fast::interval_msf
