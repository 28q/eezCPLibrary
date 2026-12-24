#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneRangeOffsetFrequency.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneRangeOffsetFrequency.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <span>

namespace eez::daily {
struct RangeOffsetFrequency{std::size_t frequency,left,right;std::int64_t offset;};
// Add one signed constant on one half-open interval, or skip it.
inline RangeOffsetFrequency one_range_offset_frequency(std::span<const int> p,int target){
    struct State{std::size_t gain=0,targets=0,left=0;};
    std::map<int,State> state;std::size_t total=0,best=0;RangeOffsetFrequency ans{};
    for(std::size_t i=0;i<p.size();++i){
        if(p[i]==target){++total;continue;}
        auto& s=state[p[i]];const auto lost=total-s.targets;
        if(s.gain<=lost){s.gain=1;s.left=i;}else{s.gain=s.gain-lost+1;}s.targets=total;
        if(s.gain>best){best=s.gain;ans.left=s.left;ans.right=i+1;ans.offset=std::int64_t(target)-p[i];}
    }
    ans.frequency=total+best;return ans;
}
}  // namespace eez::daily
