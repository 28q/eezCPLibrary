#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TopTradingHouseCycles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TopTradingHouseCycles.hpp.html
#include <algorithm>
#include <cstddef>
#include <queue>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::size_t> top_trading_houses(const std::vector<std::vector<std::size_t>>& preferences){
    const auto n=preferences.size();std::vector<std::size_t> stamp(n,n),pointer(n),assigned(n,n),to(n),degree(n);
    for(std::size_t i=0;i<n;++i){if(preferences[i].size()!=n)throw std::invalid_argument("complete ranking required");
        for(auto h:preferences[i]){if(h>=n||stamp[h]==i)throw std::invalid_argument("bad house preference");stamp[h]=i;}}
    std::size_t left=n;
    while(left){
        std::fill(degree.begin(),degree.end(),0);
        for(std::size_t i=0;i<n;++i)if(assigned[i]==n){auto& p=pointer[i];while(assigned[preferences[i][p]]!=n)++p;to[i]=preferences[i][p];++degree[to[i]];}
        std::queue<std::size_t> q;for(std::size_t i=0;i<n;++i)if(assigned[i]==n && !degree[i])q.push(i);
        while(!q.empty()){auto j=to[q.front()];q.pop();if(!--degree[j])q.push(j);}
        for(std::size_t i=0;i<n;++i)if(assigned[i]==n && degree[i]){assigned[i]=to[i];--left;}
    }return assigned;
}
} // namespace eez::daily
