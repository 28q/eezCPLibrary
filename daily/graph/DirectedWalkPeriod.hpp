#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedWalkPeriod.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DirectedWalkPeriod.hpp.html
#include "StronglyConnectedComponents.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct WalkPeriodArc { int from,to; std::uint64_t length = 1; };
struct WalkLengthCongruence {
    std::uint64_t period,residue;
    // Necessary for every walk, sufficient at all sufficiently large
    // lengths when period > 0. For period == 0, length zero is exact.
    bool allows(std::uint64_t length) const {
        return period ? length%period == residue : length == 0;
    }
};

class DirectedWalkPeriod {
    using W = std::uint64_t;
    using Id = std::size_t;
    std::vector<int> part;
    std::vector<W> potential,periods;

    void check(int v) const {
        if (v < 0 || static_cast<Id>(v) >= part.size()) throw std::out_of_range("walk period vertex");
    }

public:
    DirectedWalkPeriod(int n,std::span<const WalkPeriodArc> arcs) {
        if (n < 0) throw std::invalid_argument("negative walk period graph size");
        part.resize(n); potential.resize(n);
        std::vector<std::vector<int>> graph(n);
        for (auto [u,v,w] : arcs) {
            check(u); check(v); graph[u].push_back(v);
        }
        auto scc = scc_ids(graph);
        part = std::move(scc.id);
        periods.resize(scc.count);
        std::vector<W> total(scc.count);
        std::vector<std::vector<Id>> internal(n);
        for (Id e = 0; e < arcs.size(); ++e) {
            const auto [u,v,w] = arcs[e];
            if (part[u] != part[v]) continue;
            auto& x = total[part[u]];
            if (w > std::numeric_limits<W>::max()-x)
                throw std::overflow_error("sum of lengths within a strongly connected component");
            x += w;
            internal[u].push_back(e);
        }
        std::vector<bool> seen(n);
        std::vector<int> todo;
        for (int r = 0; r < n; ++r) if (!seen[r]) {
            todo.assign(1,r);
            seen[r] = true;
            for (Id i = 0; i < todo.size(); ++i) {
                const int u = todo[i];
                for (Id e : internal[u]) {
                    const auto a = arcs[e];
                    if (!seen[a.to]) {
                        potential[a.to] = potential[u]+a.length;
                        seen[a.to] = true;
                        todo.push_back(a.to);
                    }
                }
            }
        }
        for (auto [u,v,w] : arcs) if (part[u] == part[v]) {
            const W a = potential[u]+w, b = potential[v];
            auto& g = periods[part[u]];
            g = std::gcd(g,a >= b ? a-b : b-a);
        }
    }

    int component(int v) const { check(v); return part[v]; }
    W period(int v) const { return periods[component(v)]; }
    std::optional<WalkLengthCongruence> congruence(int u,int v) const {
        check(u); check(v);
        if (part[u] != part[v]) return std::nullopt;
        const W g = periods[part[u]];
        if (!g) return WalkLengthCongruence{0,0};
        const W a = potential[u]%g, b = potential[v]%g;
        return WalkLengthCongruence{g,b >= a ? b-a : g-(a-b)};
    }
};

} // namespace eez::daily
