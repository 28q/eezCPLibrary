#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactTwoComponentPurchase.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactTwoComponentPurchase.hpp.html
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
struct TwoComponentPack{std::uint16_t a,b;std::uint32_t cost;};
inline std::optional<std::uint64_t> exact_two_component_purchase(std::span<const TwoComponentPack> packs,std::uint16_t ra,std::uint16_t rb,std::size_t span_limit=2000000){
    using U=std::uint64_t;using W=std::int64_t;if(!ra||!rb)throw std::invalid_argument("positive ratio");if(packs.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("pack count");
    std::vector<std::pair<W,std::uint32_t>> p;U neg=0,pos=0;auto g=std::gcd(ra,rb);ra/=g;rb/=g;for(auto v:packs)if(v.a||v.b){W d=W(v.a)*rb-W(v.b)*ra;U shift=U(d<0?-d:d);
        if(shift>=span_limit || neg+pos>=span_limit-shift || neg+pos+shift>=U(std::numeric_limits<W>::max()))throw std::length_error("deviation span");
        (d<0?neg:pos)+=shift;p.emplace_back(d,v.cost);}
    auto n=std::size_t(neg+pos+1);if(n>span_limit)throw std::length_error("deviation span");constexpr U inf=std::numeric_limits<U>::max();std::vector<U> dp(n,inf);
    for(auto [d,c]:p){auto next=dp;auto base=std::size_t(W(neg)+d);next[base]=std::min<U>(next[base],c);for(std::size_t i=0;i<n;++i)if(dp[i]!=inf){auto j=W(i)+d;if(j>=0&&U(j)<n)next[std::size_t(j)]=std::min(next[std::size_t(j)],dp[i]+c);}dp.swap(next);}
    if(dp[neg]==inf)return std::nullopt;
    return dp[neg];
}
} // namespace eez::daily
