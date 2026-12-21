#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/FuelPriceRouting.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/FuelPriceRouting.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct FuelRoad { int source,target; std::size_t consumption; };
struct FuelAction {
    enum Kind { Buy, Travel };
    Kind kind;
    int vertex; // Vertex at which the action begins.
    std::size_t road; // Input ID for Travel; road_count for Buy.
    std::size_t amount; // Quantity bought or consumed.
};
struct FuelRoute {
    std::uint64_t cost;
    std::size_t final_fuel;
    std::vector<FuelAction> actions;
};

inline std::optional<FuelRoute> minimum_fuel_route(std::span<const std::uint64_t> price,
    std::span<const FuelRoad> roads,std::size_t capacity,int source,int target,
    std::size_t initial_fuel=0,std::size_t required_fuel=0) {
    using Id=std::size_t;
    using Cost=std::uint64_t;
    const Id n=price.size(), bound=std::numeric_limits<Id>::max();
    if(n>static_cast<Id>(std::numeric_limits<int>::max()) || capacity==bound || (n && capacity+1>bound/n))
        throw std::length_error("too many fuel states");
    auto check=[&](int v) {
        if(v<0 || static_cast<Id>(v)>=n) throw std::out_of_range("fuel route vertex");
    };
    check(source);check(target);
    if(initial_fuel>capacity || required_fuel>capacity) throw std::invalid_argument("fuel outside tank");
    const Id width=capacity+1,missing=roads.size(),states=n*width;
    std::vector<std::vector<Id>> out(n);
    for(Id i=0;i<roads.size();++i) {
        auto [u,v,w]=roads[i];check(u);check(v);
        if(w<=capacity) out[u].push_back(i);
    }
    using Item=std::pair<Cost,Id>;
    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> queue;
    struct Pred { Id state,road; };
    std::vector<Pred> pred(states,{states,missing});
    std::vector<Cost> dist(states);
    const Id start=Id(source)*width+initial_fuel;
    pred[start].state=start;queue.emplace(0,start);
    while(!queue.empty()) {
        const auto [cost,s]=queue.top();queue.pop();
        if(cost!=dist[s]) continue;
        const int v=static_cast<int>(s/width);
        const Id load=s%width;
        if(v==target && load>=required_fuel) {
            FuelRoute result{cost,load,{}};
            for(Id x=s;x!=start;) {
                const auto [prev,road]=pred[x];
                if(road==missing) {
                    const int p=static_cast<int>(prev/width);
                    if(!result.actions.empty() && result.actions.back().kind==FuelAction::Buy &&
                       result.actions.back().vertex==p) ++result.actions.back().amount;
                    else result.actions.push_back({FuelAction::Buy,p,missing,1});
                } else result.actions.push_back({FuelAction::Travel,roads[road].source,road,roads[road].consumption});
                x=prev;
            }
            std::reverse(result.actions.begin(),result.actions.end());
            return result;
        }
        auto relax=[&](Id t,Cost next,Id road) {
            if(pred[t].state==states || next<dist[t]) {
                pred[t]={s,road};dist[t]=next;queue.emplace(next,t);
            }
        };
        if(load<capacity && price[v]<=std::numeric_limits<Cost>::max()-cost)
            relax(s+1,cost+price[v],missing);
        for(Id i:out[v]) {
            const auto [u,to,w]=roads[i];(void)u;
            if(w<=load) relax(Id(to)*width+load-w,cost,i);
        }
    }
    return std::nullopt;
}
}  // namespace eez::daily
