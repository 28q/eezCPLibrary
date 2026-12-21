#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/ForestLabeling.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/ForestLabeling.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
using ForestLabelCost=std::optional<std::int64_t>;

struct ForestLabelEdge {
    int u,v;
    std::vector<std::vector<ForestLabelCost>> cost; // Label at u, then label at v.
};
struct ForestLabelingResult {
    std::int64_t cost;
    std::vector<std::size_t> labels;
    std::vector<std::vector<ForestLabelCost>> forced_cost;
};

inline std::optional<ForestLabelingResult> minimum_cost_forest_labeling(
    std::span<const std::vector<ForestLabelCost>> unary,std::span<const ForestLabelEdge> edges) {
    using Id=std::size_t;
    using I=std::int64_t;
    using U=std::uint64_t;
    using Cost=ForestLabelCost;
    if(unary.size()>static_cast<Id>(std::numeric_limits<int>::max()))
        throw std::length_error("forest labeling vertex count");
    const int n=static_cast<int>(unary.size());
    constexpr U limit=std::numeric_limits<I>::max();
    U magnitude=0;
    auto abs=[](Cost x)->U {return !x?0:*x<0?U(-(*x+1))+1:U(*x);};
    auto allow=[&](U factor) {
        if(factor>limit-magnitude) throw std::overflow_error("forest labeling factor magnitude");
        magnitude+=factor;
    };
    for(const auto& row:unary) {
        if(row.empty()) throw std::invalid_argument("empty forest labeling domain");
        U bound=0;
        for(Cost c:row) bound=std::max(bound,abs(c));
        allow(bound);
    }

    const Id nil=edges.size();
    struct Link {int vertex;Id id;unsigned side;};
    std::vector<std::vector<Link>> graph(n);
    for(Id id=0;id<edges.size();++id) {
        const auto& e=edges[id];
        if(e.u<0 || e.u>=n || e.v<0 || e.v>=n) throw std::out_of_range("forest labeling vertex");
        if(e.cost.size()!=unary[e.u].size()) throw std::invalid_argument("forest labeling table height");
        U bound=0;
        for(const auto& row:e.cost) {
            if(row.size()!=unary[e.v].size()) throw std::invalid_argument("forest labeling table width");
            for(Cost c:row) bound=std::max(bound,abs(c));
        }
        allow(bound);
        graph[e.u].push_back({e.v,id,0});graph[e.v].push_back({e.u,id,1});
    }
    auto pair_cost=[&](Link a,Id u,Id v)->const Cost& {
        return a.side?edges[a.id].cost[v][u]:edges[a.id].cost[u][v];
    };
    std::vector<Link> parent(n,{-1,nil,0});
    std::vector<int> order,roots,root_of(n,-1);
    for(int s=0;s<n;++s) if(root_of[s]<0) {
        const Id start=order.size();
        order.push_back(s);roots.push_back(s);root_of[s]=s;
        for(Id i=start;i<order.size();++i) {
            const int u=order[i];
            for(auto a:graph[u]) if(a.id!=parent[u].id) {
                const int v=a.vertex;
                if(root_of[v]>=0) throw std::invalid_argument("labeling requires forest edges");
                root_of[v]=s;parent[v]={u,a.id,a.side^1U};order.push_back(v);
            }
        }
    }

    struct Aggregate {I total=0;Id missing=0;};
    std::vector<std::array<std::vector<Cost>,2>> messages(edges.size());
    auto sum=[&](int u,bool all) {
        std::vector<Aggregate> acc(unary[u].size());
        for(Id i=0;i<acc.size();++i) {
            if(unary[u][i]) acc[i].total=*unary[u][i];else ++acc[i].missing;
        }
        for(auto a:graph[u]) if(all || a.id!=parent[u].id) {
            const auto& from=messages[a.id][a.side^1U];
            for(Id i=0;i<acc.size();++i) {
                if(from[i]) acc[i].total+=*from[i];else ++acc[i].missing;
            }
        }
        return acc;
    };
    auto send=[&](const std::vector<Aggregate>& acc,Link a,bool exclude_neighbor) {
        auto& to=messages[a.id][a.side];
        to.resize(unary[a.vertex].size());
        for(Id i=0;i<acc.size();++i) {
            auto [value,missing]=acc[i];
            if(exclude_neighbor) {
                const auto& excluded=messages[a.id][a.side^1U][i];
                if(excluded) value-=*excluded;else --missing;
            }
            if(missing) continue;
            for(Id j=0;j<to.size();++j) if(const auto& c=pair_cost(a,i,j)) {
                const I candidate=value+*c;
                if(!to[j] || candidate<*to[j]) to[j]=candidate;
            }
        }
    };
    std::vector<std::vector<Cost>> down(n);
    for(auto it=order.rbegin();it!=order.rend();++it) {
        const int u=*it;
        const auto acc=sum(u,false);
        down[u].resize(acc.size());
        for(Id i=0;i<acc.size();++i) if(!acc[i].missing) down[u][i]=acc[i].total;
        if(parent[u].id!=nil) send(acc,parent[u],false);
    }
    ForestLabelingResult out{0,std::vector<Id>(n),std::vector<std::vector<Cost>>(n)};
    std::vector<I> component_cost(n);
    for(int s:roots) {
        Cost best;
        for(Id i=0;i<down[s].size();++i) if(down[s][i] && (!best || *down[s][i]<*best)) {
            best=down[s][i];out.labels[s]=i;
        }
        if(!best) return std::nullopt;
        out.cost+=*best;component_cost[s]=*best;
    }
    for(int u:order) {
        const auto acc=sum(u,true);
        const I outside=out.cost-component_cost[root_of[u]];
        auto& values=out.forced_cost[u];values.resize(acc.size());
        for(Id i=0;i<acc.size();++i) if(!acc[i].missing) values[i]=outside+acc[i].total;
        for(auto a:graph[u]) if(a.id!=parent[u].id) {
            const int v=a.vertex;
            Cost best;
            for(Id j=0;j<down[v].size();++j) {
                const auto& c=pair_cost(a,out.labels[u],j);
                if(c && down[v][j]) {
                    const I candidate=*c+*down[v][j];
                    if(!best || candidate<*best) {best=candidate;out.labels[v]=j;}
                }
            }
            if(!best) throw std::logic_error("forest labeling witness invariant");
            send(acc,a,true);
        }
    }
    return out;
}

}  // namespace eez::daily
