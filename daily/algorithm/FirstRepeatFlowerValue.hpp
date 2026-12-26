#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstRepeatFlowerValue.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstRepeatFlowerValue.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct FlowerMultibuy{std::uint64_t value;std::vector<std::uint32_t> counts;};
inline std::optional<FlowerMultibuy> best_flower_multibuy(std::span<const std::pair<std::uint32_t,std::uint32_t>> types,std::uint32_t k){
    using U=std::uint64_t;auto n=types.size();if(n>std::numeric_limits<std::uint32_t>::max())throw std::length_error("flower types");
    FlowerMultibuy out{0,std::vector<std::uint32_t>(n)};if(!k)return out;if(!n)return std::nullopt;
    std::vector<std::size_t> ids(n),rank(n);std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return types[i].first>types[j].first;});
    std::vector<std::uint32_t> first(n);std::vector<U> sum(n+1);for(std::size_t i=0;i<n;++i){rank[ids[i]]=i;first[i]=types[ids[i]].first;sum[i+1]=sum[i]+first[i];}
    std::size_t best=0,others=0;
    for(std::size_t t=0;t<n;++t){auto [a,b]=types[t];auto higher=std::size_t(std::lower_bound(first.begin(),first.end(),b,std::greater<>{})-first.begin());
        auto take=std::min<std::size_t>(k-1,higher-(rank[t]<higher));U distinct=rank[t]<take?sum[take+1]-a:sum[take];
        U value=distinct+a+U(k-1-take)*b;if(t==0||value>out.value){out.value=value;best=t;others=take;}}
    out.counts[best]=k-std::uint32_t(others);for(auto i:ids)if(i!=best && others){out.counts[i]=1;--others;}
    return out;
}
} // namespace eez::daily
