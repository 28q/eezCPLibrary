#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CanonicalShortestRoutes.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/CanonicalShortestRoutes.hpp.html
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct CanonicalRouteArc { int from,to; std::uint64_t weight; };
struct CanonicalRouteMetric { std::uint64_t weight; int hops; };
struct CanonicalRoute { CanonicalRouteMetric metric; std::vector<int> vertices; std::vector<std::size_t> edges; };

class CanonicalShortestRoutes {
    using Size=std::size_t;
    using W=std::uint64_t;
    using Pair=std::pair<W,int>;
    static constexpr Size nil=std::numeric_limits<Size>::max();
    int target_;
    std::vector<std::optional<Pair>> dist_;
    std::vector<Size> next_edge_;
    std::vector<int> next_;
    void check(int v) const {
        if (v<0 || static_cast<Size>(v)>=dist_.size()) throw std::out_of_range("route vertex");
    }

public:
    CanonicalShortestRoutes(int n,std::span<const CanonicalRouteArc> edges,int target):target_(target) {
        if (n<0) throw std::invalid_argument("negative route size");
        dist_.resize(n); next_edge_.assign(n,nil); next_.assign(n,-1);
        check(target);
        std::vector<std::vector<Size>> rev(n);
        for (Size i=0;i<edges.size();++i) {
            check(edges[i].from); check(edges[i].to); rev[edges[i].to].push_back(i);
        }
        using Item=std::tuple<W,int,int>;
        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> queue;
        dist_[target]=Pair{0,0}; queue.emplace(0,0,target);
        while (!queue.empty()) {
            const auto [d,k,v]=queue.top(); queue.pop();
            if (*dist_[v]!=Pair{d,k}) continue;
            for (Size i:rev[v]) {
                const auto [u,w,c]=edges[i]; (void)w;
                if (c>std::numeric_limits<W>::max()-d) continue;
                const Pair p{d+c,k+1};
                if (!dist_[u] || p<*dist_[u]) { dist_[u]=p; queue.emplace(p.first,p.second,u); }
            }
        }
        for (Size i=0;i<edges.size();++i) {
            const auto [u,v,w]=edges[i];
            if (!dist_[u] || !dist_[v]) continue;
            const auto [a,h]=*dist_[u]; const auto [b,k]=*dist_[v];
            if (h!=k+1 || a<b || a-b!=w) continue;
            if (next_[u]<0 || std::pair{v,i}<std::pair{next_[u],next_edge_[u]}) {
                next_[u]=v; next_edge_[u]=i;
            }
        }
    }
    std::optional<CanonicalRouteMetric> metric(int source) const {
        check(source);
        if (!dist_[source]) return std::nullopt;
        return CanonicalRouteMetric{dist_[source]->first,dist_[source]->second};
    }
    std::optional<CanonicalRoute> route(int source) const {
        const auto d=metric(source);
        if (!d) return std::nullopt;
        CanonicalRoute result{*d,{source},{}};
        while (source!=target_) {
            result.edges.push_back(next_edge_[source]);
            source=next_[source]; result.vertices.push_back(source);
        }
        return result;
    }
};
}  // namespace eez::daily
