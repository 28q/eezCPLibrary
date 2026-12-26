#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HeaviestStoneCollisions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestStoneCollisions.hpp.html
#include <cstdint>
#include <queue>
#include <span>

namespace eez::daily {
inline std::uint32_t heaviest_collision_remainder(std::span<const std::uint32_t> stones){
    std::priority_queue<std::uint32_t> q(stones.begin(),stones.end());
    while(q.size()>1){
        auto h=q.top(); q.pop(); auto l=q.top(); q.pop();
        if(h!=l) q.push(h-l);
    }
    return q.empty()?0:q.top();
}
} // namespace eez::daily
