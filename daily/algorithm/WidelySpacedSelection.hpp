#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WidelySpacedSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WidelySpacedSelection.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::uint32_t,std::vector<std::size_t>> widely_spaced_selection(std::span<const std::int32_t> coords,std::size_t k){
    if(k<2||k>coords.size())throw std::invalid_argument("selection size");
    std::vector<std::size_t> ids(coords.size());std::iota(ids.begin(),ids.end(),std::size_t{0});
    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return coords[i]<coords[j];});
    auto fill=[&](std::uint64_t d,std::vector<std::size_t>* path){
        std::int64_t last=coords[ids[0]];std::size_t used=1;if(path)path->push_back(ids[0]);
        for(std::size_t i=1;i<ids.size() && used<k;++i)if(std::uint64_t(std::int64_t(coords[ids[i]])-last)>=d){
            last=coords[ids[i]];++used;if(path)path->push_back(ids[i]);}
        return used==k;
    };
    std::uint64_t lo=0,hi=std::int64_t(coords[ids.back()])-coords[ids.front()];
    while(lo<hi){auto mid=(lo+hi+1)/2;if(fill(mid,nullptr))lo=mid;else hi=mid-1;}
    std::vector<std::size_t> out;fill(lo,&out);return {std::uint32_t(lo),std::move(out)};
}
} // namespace eez::daily
