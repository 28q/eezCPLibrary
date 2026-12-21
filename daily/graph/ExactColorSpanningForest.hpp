#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ExactColorSpanningForest.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/ExactColorSpanningForest.hpp.html
#include "../data-structure/UnionFind.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct ColoredSpanningEdge { int u,v; std::int32_t weight; bool marked; };
struct ExactColorSpanningForest { long long cost = 0; std::vector<std::size_t> edge_ids; };

// Span every original component using exactly k marked edges in total.
inline std::optional<ExactColorSpanningForest> minimum_exact_color_spanning_forest(
    int n,std::span<const ColoredSpanningEdge> edges,int k) {
    if (n < 0 || k < 0) throw std::invalid_argument("negative spanning forest size or marked count");
    using Id = std::size_t;
    std::vector<Id> blue, red;
    auto low = std::numeric_limits<std::int32_t>::max(), high = std::numeric_limits<std::int32_t>::min();
    for (Id i = 0; i < edges.size(); ++i) {
        const auto [u,v,w,marked] = edges[i];
        if (u < 0 || u >= n || v < 0 || v >= n)
            throw std::out_of_range("colored spanning forest endpoint");
        if (u != v) {
            (marked ? red : blue).push_back(i);
            low = std::min(low,w); high = std::max(high,w);
        }
    }
    if (red.empty() && blue.empty())
        return k == 0 ? std::optional{ExactColorSpanningForest{}} : std::nullopt;
    auto by_weight = [&](Id a,Id b) {
        return edges[a].weight != edges[b].weight ? edges[a].weight < edges[b].weight : a < b;
    };
    std::sort(blue.begin(),blue.end(),by_weight);
    std::sort(red.begin(),red.end(),by_weight);
    auto weight = [&](Id e,long long penalty) -> long long {
        return static_cast<long long>(edges[e].weight)+(edges[e].marked ? penalty : 0);
    };
    auto each = [&](long long penalty,bool red_first,auto emit) {
        Id b = 0,r = 0;
        while (b < blue.size() || r < red.size()) {
            if (b == blue.size() || (r < red.size() &&
                weight(red[r],penalty)-static_cast<int>(red_first) < weight(blue[b],penalty)))
                emit(red[r++]);
            else emit(blue[b++]);
        }
    };
    auto count = [&](long long penalty,bool red_first) {
        UnionFind uf(n);
        int total = 0;
        each(penalty,red_first,[&](Id i) {
            const auto e = edges[i];
            if (uf.merge(e.u,e.v) && e.marked) ++total;
        });
        return total;
    };
    const long long bound = static_cast<long long>(high)-low+1;
    if (k < count(bound,false) || k > count(-bound,true)) return std::nullopt;
    long long l = -bound, r = bound;
    while (l < r) {
        const long long mid = l+(r-l)/2;
        if (count(mid,false) <= k) r = mid;
        else l = mid+1;
    }
    const long long penalty = l;
    int extra = k-count(penalty,false);
    std::vector<Id> order;
    order.reserve(blue.size()+red.size());
    each(penalty,false,[&](Id i) { order.push_back(i); });

    UnionFind global(n);
    std::vector<int> local(n,-1), touched;
    struct LocalEdge { int u,v; Id id; };
    std::vector<LocalEdge> batch, seed;
    ExactColorSpanningForest answer;
    for (Id begin = 0; begin < order.size();) {
        const auto w = weight(order[begin],penalty);
        auto local_id = [&](int u) {
            if (local[u] < 0) {
                local[u] = static_cast<int>(touched.size());
                touched.push_back(u);
            }
            return local[u];
        };
        do {
            const Id e = order[begin++];
            const int u = global.leader(edges[e].u), v = global.leader(edges[e].v);
            if (u != v) batch.push_back({local_id(u),local_id(v),e});
        } while (begin < order.size() && weight(order[begin],penalty) == w);
        UnionFind min_red(touched.size()), chosen(touched.size());
        for (auto [u,v,e] : batch) if (!edges[e].marked) min_red.merge(u,v);
        for (auto item : batch) if (edges[item.id].marked && min_red.merge(item.u,item.v))
            seed.push_back(item);

        auto append = [&](LocalEdge item) {
            if (!chosen.merge(item.u,item.v)) return false;
            const auto e = edges[item.id];
            global.merge(e.u,e.v);
            answer.cost += e.weight;
            answer.edge_ids.push_back(item.id);
            return true;
        };
        // These red edges already connect the blue-only components as much as possible.
        // Extend them by more independent red edges, then complete with blue edges.
        for (auto item : seed) append(item);
        for (auto item : batch)
            if (extra > 0 && edges[item.id].marked && append(item)) --extra;
        for (auto item : batch) if (!edges[item.id].marked) append(item);
        for (int u : touched) local[u] = -1;
        touched.clear(); batch.clear(); seed.clear();
    }
    if (extra) throw std::logic_error("missing marked spanning forest exchanges");
    return answer;
}

} // namespace eez::daily
