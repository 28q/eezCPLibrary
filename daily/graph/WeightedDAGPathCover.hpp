#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/WeightedDAGPathCover.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/WeightedDAGPathCover.hpp.html
#include "MinCostFlow.hpp"
#include "TopologicalSort.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct CostedDAGArc { int from,to; std::int64_t cost; };
struct DAGPathEndpointCost { std::int64_t start,finish; };
struct CostedDAGPath { std::vector<int> vertices;std::vector<std::size_t> edges; };
struct CostedDAGPathCover { std::int64_t cost;std::vector<CostedDAGPath> paths; };

class WeightedDAGPathCover {
    using I=std::int64_t;
    using Id=std::size_t;
    int n_;
    I baseline_=0;
    std::vector<CostedDAGArc> arcs_;

    MinCostFlow network() const {
        const int s=2*n_,t=s+1;
        MinCostFlow flow(t+1);
        for(int v=0;v<n_;++v) {
            flow.add_edge(s,v,1,0);flow.add_edge(n_+v,t,1,0);
        }
        for(auto e:arcs_) flow.add_edge(e.from,n_+e.to,1,e.cost);
        return flow;
    }

public:
    WeightedDAGPathCover(int n,std::span<const CostedDAGArc> arcs,
                         std::span<const DAGPathEndpointCost> endpoints={})
        :n_(n),arcs_(arcs.begin(),arcs.end()) {
        if(n<0) throw std::invalid_argument("negative weighted DAG cover size");
        if(n>(std::numeric_limits<int>::max()-2)/2) throw std::length_error("weighted DAG cover size");
        if(!endpoints.empty() && endpoints.size()!=static_cast<Id>(n))
            throw std::invalid_argument("wrong DAG path endpoint cost count");
        constexpr I limit=std::numeric_limits<I>::max()/16;
        I abs_sum=0;
        auto bound=[&](I x) {
            if(x< -limit || x>limit) throw std::overflow_error("DAG cover cost magnitude");
            const I a=x<0?-x:x;
            if(a>limit-abs_sum) throw std::overflow_error("DAG cover absolute cost sum");
            abs_sum+=a;
        };
        for(auto [s,t]:endpoints) {bound(s);bound(t);baseline_+=s+t;}
        std::vector<std::vector<int>> g(n);
        for(auto& [u,v,w]:arcs_) {
            if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("weighted DAG cover endpoint");
            bound(w);g[u].push_back(v);
            // Joining two paths removes a finish charge and a start charge.
            if(!endpoints.empty()) w-=endpoints[u].finish+endpoints[v].start;
        }
        if(!topological_sort(g).acyclic()) throw std::invalid_argument("weighted path cover requires a DAG");
    }

    std::vector<std::optional<I>> cost_by_path_count() const {
        auto flow=network();
        const auto slope=flow.slope(2*n_,2*n_+1,n_);
        std::vector<std::optional<I>> answer(static_cast<Id>(n_)+1);
        answer[n_]=baseline_;
        for(Id j=1;j<slope.size();++j) {
            const auto a=slope[j-1],b=slope[j];
            const auto marginal=(b.cost-a.cost)/(b.flow-a.flow);
            for(long long f=a.flow+1;f<=b.flow;++f)
                answer[n_-f]=baseline_+a.cost+marginal*(f-a.flow);
        }
        return answer;
    }

    // With an unspecified count, minimize the path count first, then cost.
    std::optional<CostedDAGPathCover> solve(std::optional<int> count=std::nullopt) const {
        if(count && (*count<0 || *count>n_)) throw std::out_of_range("DAG cover path count");
        auto flow=network();
        const int limit=count?n_-*count:n_;
        const auto opt=flow.flow(2*n_,2*n_+1,limit);
        if(count && opt.flow!=limit) return std::nullopt;
        std::vector<int> next(n_,-1);
        std::vector<Id> next_edge(n_,arcs_.size());
        std::vector<bool> incoming(n_);
        for(Id i=0;i<arcs_.size();++i) if(flow.edge(static_cast<Id>(2*n_)+i).flow) {
            const auto [u,v,w]=arcs_[i];(void)w;
            next[u]=v;next_edge[u]=i;incoming[v]=true;
        }
        CostedDAGPathCover out{baseline_+opt.cost,{}};
        for(int s=0;s<n_;++s) if(!incoming[s]) {
            CostedDAGPath path;
            for(int u=s;u>=0;u=next[u]) {
                path.vertices.push_back(u);
                if(next[u]>=0) path.edges.push_back(next_edge[u]);
            }
            out.paths.push_back(std::move(path));
        }
        return out;
    }
};
}  // namespace eez::daily
