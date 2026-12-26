#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoStarUnlockCompletion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoStarUnlockCompletion.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <queue>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::pair<std::size_t,unsigned>>> two_star_route(std::span<const std::pair<std::uint32_t,std::uint32_t>> levels){
    const auto n=levels.size();std::vector<std::size_t> one(n),two(n);std::iota(one.begin(),one.end(),std::size_t{0});two=one;
    std::sort(one.begin(),one.end(),[&](auto i,auto j){return levels[i].first<levels[j].first;});
    std::sort(two.begin(),two.end(),[&](auto i,auto j){return levels[i].second<levels[j].second;});
    std::vector<unsigned> state(n);std::vector<std::pair<std::size_t,unsigned>> seq;
    std::priority_queue<std::pair<std::uint32_t,std::size_t>> q;std::size_t i=0,j=0;std::uint64_t stars=0;
    while(j<n){
        if(levels[two[j]].second<=stars){auto h=two[j++];stars+=2-state[h];state[h]=2;seq.emplace_back(h,2);continue;}
        while(i<n && levels[one[i]].first<=stars){auto h=one[i++];if(!state[h])q.emplace(levels[h].second,h);}
        while(!q.empty() && state[q.top().second])q.pop();
        if(q.empty())return std::nullopt;
        auto h=q.top().second;q.pop();state[h]=1;++stars;seq.emplace_back(h,1);
    }return seq;
}
} // namespace eez::daily
