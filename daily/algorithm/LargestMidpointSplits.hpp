#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestMidpointSplits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestMidpointSplits.hpp.html
#include <algorithm>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::optional<std::pair<std::uint64_t,std::uint64_t>> kth_largest_midpoint_split(std::span<const std::uint64_t> lengths,std::uint64_t k){
    using U=std::uint64_t;if(!k)throw std::invalid_argument("one-based rank");
    std::map<U,U,std::greater<>> groups;
    auto add=[&](U len,U n){if(!len)return;auto& c=groups[len];c+=std::min(n,k-std::min(k,c));};
    for(auto x:lengths)add(x,1);
    while(!groups.empty()){
        auto [x,c]=*groups.begin();groups.erase(groups.begin());const U a=x/2,b=(x-1)/2;
        if(k<=c)return std::pair{a,b};
        k-=c;add(a,c);add(b,c);
    }return std::nullopt;
}
} // namespace eez::daily
