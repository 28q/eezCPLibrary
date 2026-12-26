#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TopPairSumReceipts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TopPairSumReceipts.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t> top_pair_sum_total(std::span<const std::uint32_t> left,std::span<const std::uint32_t> right,std::uint64_t k){
    using U=std::uint64_t;constexpr U limit=std::numeric_limits<U>::max(),maxn=std::numeric_limits<std::uint32_t>::max();
    if(left.size()>maxn || right.size()>maxn)throw std::length_error("pair bag");
    if(k>U(left.size())*right.size())return std::nullopt;
    if(!k)return 0;
    std::vector<std::uint32_t> b(right.begin(),right.end());std::sort(b.begin(),b.end());
    auto first=[&](U x,U t){return std::size_t(std::lower_bound(b.begin(),b.end(),t>x?t-x:0)-b.begin());};
    auto at_least=[&](U t){U cnt=0;for(auto x:left){cnt+=b.size()-first(x,t);if(cnt>=k)return true;}return false;};
    U lo=0,hi=U(*std::max_element(left.begin(),left.end()))+b.back();
    while(lo<hi){U t=lo+(hi-lo+1)/2;if(at_least(t))lo=t;else hi=t-1;}
    std::vector<U> sums(b.size()+1);for(std::size_t i=0;i<b.size();++i)sums[i+1]=sums[i]+b[i];
    U used=0,total=0;auto add=[&](U amount){if(amount>limit-total)throw std::overflow_error("pair total");total+=amount;};
    for(U x:left){auto p=first(x,lo+1);U count=b.size()-p;used+=count;add(count*x);add(sums.back()-sums[p]);}
    if(k>used && lo>(limit-total)/(k-used))throw std::overflow_error("pair total");
    return total+(k-used)*lo;
}
} // namespace eez::daily
