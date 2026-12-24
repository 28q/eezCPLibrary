#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StreamingDequeDispatch.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StreamingDequeDispatch.hpp.html
#include "detail/YardRanks.hpp"
#include <deque>
#include <string>
namespace eez::daily {
// Arrivals only at the back; dispatch from either end (distinct labels).
inline std::optional<std::string> streaming_deque_dispatch(std::span<const int> p,std::span<const int> q){
    auto r=transport_detail::ranks(p,q);if(!r)return std::nullopt;
    std::deque<int> line;std::size_t idx=0;std::string out;
    std::vector<bool> present(q.size());for(int k=0;k<static_cast<int>(q.size());++k){
        while(!present[k]){int x=(*r)[idx++];present[x]=true;line.push_back(x);out+='P';}
        if(line.front()==k){line.pop_front();out+='L';}
        else if(line.back()==k){line.pop_back();out+='R';}
        else return std::nullopt;
    }
    return out;
}
}
