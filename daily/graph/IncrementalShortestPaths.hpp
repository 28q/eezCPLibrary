#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalShortestPaths.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalShortestPaths.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct IncrementalShortestArc { int from,to; std::uint64_t weight; };
struct IncrementalShortestMetric { std::uint64_t distance; int hops; };
struct IncrementalShortestWalk {
    IncrementalShortestMetric metric;
    std::vector<std::size_t> edge_ids;
};

class IncrementalShortestPaths {
    using W = std::uint64_t;
    using Id = std::size_t;
    struct Entry { W distance = 0; Id edge = 0; int hops = -1,next = -1; };
    static constexpr W max = std::numeric_limits<W>::max();
    int n;
    Id next_id = 0;
    std::vector<Entry> d, column, row;

    void check(int v) const {
        if (v < 0 || v >= n) throw std::out_of_range("incremental shortest path vertex");
    }
    Entry& at(int u,int v) { return d[static_cast<Id>(u)*n+v]; }
    const Entry& at(int u,int v) const { return d[static_cast<Id>(u)*n+v]; }
    static bool improves(const Entry& old,W weight,int hops) {
        return old.hops < 0 || weight < old.distance || (weight == old.distance && hops < old.hops);
    }

public:
    IncrementalShortestPaths(int vertices,std::span<const IncrementalShortestArc> initial = {}) : n(vertices) {
        if (n < 0) throw std::invalid_argument("negative incremental shortest path size");
        if (n && static_cast<Id>(n) > d.max_size()/n)
            throw std::length_error("incremental shortest path matrix");
        d.resize(static_cast<Id>(n)*n);
        column.resize(n); row.resize(n);
        for (int u = 0; u < n; ++u) at(u,u) = {0,0,0,u};
        for (const auto [u,v,w] : initial) {
            check(u); check(v);
            auto& x = at(u,v);
            if (improves(x,w,1)) x = {w,next_id,1,v};
            ++next_id;
        }
        if (!initial.empty()) for (int k = 0; k < n; ++k) for (int u = 0; u < n; ++u) if (u != k) {
            const auto a = at(u,k);
            if (a.hops < 0) continue;
            for (int v = 0; v < n; ++v) {
                const auto b = at(k,v);
                if (b.hops < 0 || b.distance > max-a.distance || b.hops >= n-a.hops) continue;
                const W weight = a.distance+b.distance;
                const int hops = a.hops+b.hops;
                auto& target = at(u,v);
                if (improves(target,weight,hops)) target = {weight,a.edge,hops,a.next};
            }
        }
    }

    // Arc IDs are assigned in input/insert chronology, including dominated arcs.
    Id insert(int u,int v,W w) {
        check(u); check(v);
        if (next_id == std::numeric_limits<Id>::max()) throw std::length_error("too many shortest path insertions");
        const Id id = next_id++;
        if (!improves(at(u,v),w,1)) return id;
        for (int i = 0; i < n; ++i) { column[i] = at(i,u); row[i] = at(v,i); }
        for (int i = 0; i < n; ++i) {
            const auto a = column[i];
            if (a.hops < 0 || w > max-a.distance || a.hops >= n-1) continue;
            const W prefix = a.distance+w;
            for (int j = 0; j < n; ++j) {
                const auto b = row[j];
                if (b.hops < 0 || b.distance > max-prefix || b.hops >= n-1-a.hops) continue;
                const W weight = prefix+b.distance;
                const int hops = a.hops+1+b.hops;
                auto& target = at(i,j);
                if (improves(target,weight,hops))
                    target = {weight,i == u ? id : a.edge,hops,i == u ? v : a.next};
            }
        }
        return id;
    }

    std::optional<IncrementalShortestMetric> metric(int u,int v) const {
        check(u); check(v);
        const auto x = at(u,v);
        if (x.hops < 0) return std::nullopt;
        return IncrementalShortestMetric{x.distance,x.hops};
    }
    std::optional<IncrementalShortestWalk> walk(int u,int v) const {
        const auto m = metric(u,v);
        if (!m) return std::nullopt;
        IncrementalShortestWalk result{*m,{}};
        result.edge_ids.reserve(m->hops);
        while (u != v) {
            const auto x = at(u,v);
            result.edge_ids.push_back(x.edge);
            u = x.next;
        }
        return result;
    }
};

} // namespace eez::daily
