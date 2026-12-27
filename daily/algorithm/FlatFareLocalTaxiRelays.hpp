#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlatFareLocalTaxiRelays.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FlatFareLocalTaxiRelays.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <optional>
#include <utility>
#include <functional>

namespace eez::daily {
struct FlatFareLocalTaxiRelays {
    struct Taxi{std::uint32_t radius,fare;};struct Road{int u,v;std::uint32_t length;};
    struct Result{std::uint64_t cost;std::vector<int> stops;};
    static std::optional<Result> solve(std::span<const Taxi> cars,std::span<const Road> roads,int s,int t){
        using namespace transport_detail;int n=size(cars.size());check(0<=s&&s<n&&0<=t&&t<n);
        std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);
        for(auto [u,v,w]:roads){check(0<=u&&u<n&&0<=v&&v<n);g[u].emplace_back(v,w);g[v].emplace_back(u,w);}
        using Item=std::pair<U,int>;using Heap=std::priority_queue<Item,std::vector<Item>,std::greater<Item>>;
        const U inf=std::numeric_limits<U>::max();std::vector<U> fare(n,inf);std::vector<int> parent(n,-1);
        Heap h;fare[s]=0;h.emplace(0,s);
        while(!h.empty()){
            auto [f,u]=h.top();h.pop();if(f!=fare[u])continue;
            if(u==t){std::vector<int> a;for(int v=t;v>=0;v=parent[v])a.push_back(v);
                std::reverse(a.begin(),a.end());return Result{f,std::move(a)};}
            std::vector<U> d(n,inf);d[u]=0;Heap q;q.emplace(0,u);
            while(!q.empty()){
                auto [du,v]=q.top();q.pop();if(du!=d[v])continue;
                U nf=f+cars[u].fare;
                if(nf<fare[v]){fare[v]=nf;parent[v]=u;h.emplace(nf,v);}
                for(auto [w,len]:g[v]){U z=du+len;if(z<=cars[u].radius&&z<d[w]){d[w]=z;q.emplace(z,w);}}
            }
        }
        return std::nullopt;
    }
};
} // namespace eez::daily
