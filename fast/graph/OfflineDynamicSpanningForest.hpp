#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/OfflineDynamicSpanningForest.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/OfflineDynamicSpanningForest.hpp.html
#include "IntervalMSF.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

class OfflineDynamicSpanningForest {
public:
    using Weight=std::int64_t;
    using Total=__int128_t;
    using Id=std::size_t;
    struct Edge { int u,v; std::optional<Weight> weight; };
    struct Update { Id edge; std::optional<Weight> weight; };
    struct State {
        Total weight=0;
        int components=0;
        bool operator==(const State&) const=default;
    };
    struct Change {
        std::optional<Id> added,removed;
        bool operator==(const Change&) const=default;
    };
    struct Trace {
        std::vector<Id> initial_edges;
        std::vector<Change> changes;
        bool operator==(const Trace&) const=default;
    };
    struct Result {
        std::vector<State> states;
        std::optional<Trace> trace;
        bool operator==(const Result&) const=default;
    };

    // Each fixed-weight version occupies one lifetime, grouped by logical edge ID
    // so the lifetime engine's ordering agrees with the original-ID tie rule.
    static Result solve(int vertices,std::span<const Edge> edges,std::span<const Update> updates,
                        bool include_trace=false) {
        if(vertices<0)throw std::invalid_argument("negative dynamic spanning forest vertex count");
        constexpr Id cap=std::numeric_limits<int>::max();
        if(updates.size()>=cap)throw std::length_error("dynamic spanning forest timeline size");
        const int end=static_cast<int>(updates.size()+1);
        std::vector<std::optional<Weight>> weights(edges.size());
        std::vector<Id> first(edges.size()+1);
        for(Id i=0;i<edges.size();++i){
            const auto e=edges[i];
            if(e.u<0||e.u>=vertices||e.v<0||e.v>=vertices)
                throw std::out_of_range("dynamic spanning forest edge endpoint");
            if(e.u!=e.v&&e.weight){weights[i]=e.weight;first[i+1]=1;}
        }
        for(auto u:updates){
            if(u.edge>=edges.size())throw std::out_of_range("dynamic spanning forest update edge");
            const auto e=edges[u.edge];
            if(e.u==e.v||weights[u.edge]==u.weight)continue;
            weights[u.edge]=u.weight;
            if(u.weight)++first[u.edge+1];
        }
        for(Id i=1;i<first.size();++i){
            if(first[i]>cap-first[i-1])throw std::length_error("too many edge weight lifetimes");
            first[i]+=first[i-1];
        }
        std::vector<interval_msf::Edge> versions(first.back());
        auto next=first;
        for(Id i=0;i<edges.size();++i){
            const auto e=edges[i];
            weights[i]=e.u==e.v?std::nullopt:e.weight;
            if(weights[i])versions[next[i]++]={e.u,e.v,*e.weight,0,end};
        }
        for(Id i=0;i<updates.size();++i){
            const auto u=updates[i];
            const auto e=edges[u.edge];
            auto& old=weights[u.edge];
            if(e.u==e.v||old==u.weight)continue;
            const int t=static_cast<int>(i+1);
            if(old)versions[next[u.edge]-1].r=t;
            old=u.weight;
            if(old)versions[next[u.edge]++]={e.u,e.v,*old,t,end};
        }
        const auto raw=interval_msf::solve(vertices,end,versions);
        Result out;
        out.states.reserve(raw.at.size());
        for(auto a:raw.at)out.states.push_back({a.weight,a.components});
        if(include_trace){
            out.trace.emplace();
            out.trace->changes.resize(updates.size());
            for(Id e=0;e<edges.size();++e){
                int l=-1,r=-1;
                const auto emit=[&](){
                    if(l==0)out.trace->initial_edges.push_back(e);
                    else if(l>0)out.trace->changes[l-1].added=e;
                    if(r>0&&r<end)out.trace->changes[r-1].removed=e;
                };
                for(Id j=first[e];j<first[e+1];++j)for(auto [x,y]:raw.active[j]){
                    if(x==r)r=y;
                    else{emit();l=x;r=y;}
                }
                emit();
            }
        }
        return out;
    }
};

} // namespace eez::fast
