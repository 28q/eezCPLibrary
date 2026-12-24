#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelFifoYard.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelFifoYard.hpp.html
#include "detail/YardRanks.hpp"
namespace eez::daily {
struct FifoYardPlan {int lanes=0;std::vector<int> lane;};
inline std::optional<FifoYardPlan> parallel_fifo_yard(std::span<const int> arrival,
        std::span<const int> departure){
    auto r=transport_detail::ranks(arrival,departure);if(!r)return std::nullopt;
    FifoYardPlan ans;std::map<int,int> tails;
    for(int x:*r){auto it=tails.lower_bound(x);int id;
        if(it==tails.begin())id=ans.lanes++;
        else {--it;id=it->second;tails.erase(it);}
        tails.emplace(x,id);ans.lane.push_back(id);
    }
    return ans;
}
}
