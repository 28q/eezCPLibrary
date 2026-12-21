#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/JohnsonShortestPaths.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/JohnsonShortestPaths.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Preprocess one potential, then query only the required source rows.
class JohnsonShortestPaths {
    using Int=long long;
    using Id=std::size_t;
    static constexpr Int lo=std::numeric_limits<Int>::min(),hi=std::numeric_limits<Int>::max();
    struct Arc { int to; Int reduced; Id id; };
    std::vector<Int> h_;
    std::vector<std::vector<Arc>> adj_;

    static Int add(Int a,Int b) {
        if ((b>0 && a>hi-b) || (b<0 && a<lo-b)) throw std::overflow_error("Johnson sum overflow");
        return a+b;
    }
    static Int sub(Int a,Int b) {
        if ((b>0 && a<lo+b) || (b<0 && a>hi+b)) throw std::overflow_error("Johnson difference overflow");
        return a-b;
    }
    void check(int v) const {
        if (v<0 || Id(v)>=adj_.size()) throw std::out_of_range("Johnson vertex");
    }

public:
    struct Edge { int from,to; Int cost; };
    struct Row {
        int source;
        std::vector<std::optional<Int>> distance;
        std::vector<int> parent;
        std::vector<Id> parent_edge;

        std::vector<Id> edge_path(int target) const {
            if (!distance.at(target)) return {};
            std::vector<Id> p;
            for (int v=target;v!=source;v=parent[v]) p.push_back(parent_edge[v]);
            std::reverse(p.begin(),p.end());
            return p;
        }
    };

    JohnsonShortestPaths(int n,std::span<const Edge> edges) {
        if (n<0) throw std::invalid_argument("negative graph size");
        adj_.resize(n); h_.resize(n);
        bool has_negative=false;
        for (auto [u,v,w]:edges) { check(u); check(v); has_negative|=w<0; }
        if (has_negative) for (int i=0;i<n;++i) {
            bool changed=false;
            for (auto [u,v,w]:edges) {
                Int d=add(h_[u],w);
                if (d<h_[v]) {
                    if (i==n-1) throw std::invalid_argument("negative cycle in Johnson graph");
                    h_[v]=d; changed=true;
                }
            }
            if (!changed) break;
        }
        for (Id i=0;i<edges.size();++i) {
            auto [u,v,w]=edges[i];
            // Bellman-Ford has checked h[u]+w. Computing h[u]-h[v]
            // first could overflow even when the reduced cost is zero.
            adj_[u].push_back({v,sub(add(h_[u],w),h_[v]),i});
        }
    }

    Row from(int s) const {
        check(s);
        Row r{s,std::vector<std::optional<Int>>(adj_.size()),std::vector<int>(adj_.size(),-1),
              std::vector<Id>(adj_.size(),std::numeric_limits<Id>::max())};
        using Node=std::pair<Int,int>;
        std::priority_queue<Node,std::vector<Node>,std::greater<Node>> q;
        q.emplace(0,s); r.distance[s]=0;
        while (!q.empty()) {
            auto [d,u]=q.top(); q.pop();
            if (d!=*r.distance[u]) continue;
            for (auto [v,w,id]:adj_[u]) {
                Int nd=add(d,w);
                if (!r.distance[v] || nd<*r.distance[v]) {
                    r.distance[v]=nd; r.parent[v]=u; r.parent_edge[v]=id;
                    q.emplace(nd,v);
                }
            }
        }
        for (Id v=0;v<adj_.size();++v) if (r.distance[v])
            r.distance[v]=sub(add(*r.distance[v],h_[v]),h_[s]);
        return r;
    }
};

} // namespace eez::daily
