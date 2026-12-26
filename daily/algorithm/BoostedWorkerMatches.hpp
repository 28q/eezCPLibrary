#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoostedWorkerMatches.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoostedWorkerMatches.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <span>
#include <vector>

namespace eez::daily {
inline std::size_t max_boosted_jobs(std::span<const std::uint32_t> tasks,std::span<const std::uint32_t> workers,std::size_t pills,std::uint32_t boost){
    std::vector<std::uint32_t> t(tasks.begin(),tasks.end()),w(workers.begin(),workers.end());
    std::sort(t.begin(),t.end());std::sort(w.begin(),w.end());
    auto fits=[&](std::size_t k){
        std::deque<std::uint32_t> available;std::size_t j=0,left=pills;
        for(auto it=w.end()-k;it!=w.end();++it){
            while(j<k && t[j]<=std::uint64_t(*it)+boost)available.push_back(t[j++]);
            if(available.empty())return false;
            if(available.front()<=*it)available.pop_front();
            else{if(!left)return false;--left;available.pop_back();}
        }
        return true;
    };
    std::size_t lo=0,hi=std::min(t.size(),w.size());
    while(lo<hi){const auto m=lo+(hi-lo)/2+(hi-lo)%2;if(fits(m))lo=m;else hi=m-1;}
    return lo;
}
} // namespace eez::daily
