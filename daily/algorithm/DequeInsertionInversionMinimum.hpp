#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DequeInsertionInversionMinimum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DequeInsertionInversionMinimum.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct InversionDequePlan{std::uint64_t inversions;std::vector<std::size_t> original_indices;};
// Read numbers in fixed order, inserting each at either end. Equal keys are not inversions.
inline InversionDequePlan deque_insertion_inversion_minimum(std::span<const int> p){
    if(p.size()>std::size_t(std::numeric_limits<int>::max()/2))throw std::length_error("deque length");
    std::vector<int> keys(p.begin(),p.end());std::sort(keys.begin(),keys.end());keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
    std::vector<int> bit(keys.size()+1);std::deque<std::size_t> ids;std::uint64_t ans=0;
    auto sum=[&](int x){int s=0;for(;x>0;x-=x&-x)s+=bit[x];return s;};
    for(std::size_t i=0;i<p.size();++i){
        const int k=int(std::lower_bound(keys.begin(),keys.end(),p[i])-keys.begin())+1;
        const int less=sum(k-1),greater=int(i)-sum(k);
        if(less<greater){ans+=less;ids.push_front(i);}else{ans+=greater;ids.push_back(i);}
        for(int j=k;j<int(bit.size());j+=j&-j)++bit[j];
    }return {ans,{ids.begin(),ids.end()}};
}
}  // namespace eez::daily
