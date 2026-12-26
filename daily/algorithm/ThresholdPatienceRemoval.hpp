#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdPatienceRemoval.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdPatienceRemoval.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::size_t> threshold_patience_removal(std::span<const std::int32_t> arrivals,std::size_t k){
    if(!k)throw std::invalid_argument("positive stack size");
    std::set<std::int32_t> seen;std::map<std::int32_t,std::size_t> tops;auto n=arrivals.size();std::vector<std::size_t> under(n,n),count(n,1),answer(n);
    for(std::size_t i=0;i<n;++i){auto x=arrivals[i];if(!seen.insert(x).second)throw std::invalid_argument("distinct cards");auto it=tops.lower_bound(x);
        if(it!=tops.end()){under[i]=it->second;count[i]+=count[it->second];tops.erase(it);}
        if(count[i]==k){for(auto j=i;j!=n;j=under[j])answer[j]=i+1;}else tops.emplace(x,i);}
    return answer;
}
} // namespace eez::daily
