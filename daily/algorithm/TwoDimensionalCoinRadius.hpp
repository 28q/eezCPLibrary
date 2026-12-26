#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDimensionalCoinRadius.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDimensionalCoinRadius.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::size_t>> two_dimensional_coin_radius(std::span<const std::pair<std::uint32_t,std::uint32_t>> coins,std::uint32_t r,std::size_t state_limit=4000000){
    using U=std::uint64_t;if(!r)return std::vector<std::size_t>{};U axis=U(r)+1;if(axis>state_limit/axis)throw std::length_error("disk state budget");std::size_t sz=std::size_t(axis*axis);
    std::vector<std::size_t> from(sz,sz),which(sz),queue{0};from[0]=0;U goal=U(r)*r;for(std::size_t h=0;h<queue.size();++h){auto id=queue[h];U x=id/axis,y=id%axis;
        for(std::size_t c=0;c<coins.size();++c){auto [dx,dy]=coins[c];U u=x+dx,v=y+dy;if(u>r||v>r)continue;U cmp=goal-u*u;if(v*v>cmp)continue;
            auto j=std::size_t(u*axis+v);if(from[j]!=sz)continue;from[j]=id;which[j]=c;if(v*v==cmp){std::vector<std::size_t> path;for(auto i=j;i;i=from[i])path.push_back(which[i]);std::reverse(path.begin(),path.end());return path;}queue.push_back(j);}}
    return std::nullopt;
}
} // namespace eez::daily
