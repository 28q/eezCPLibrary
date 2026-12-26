#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestNearbyBagTrade.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BestNearbyBagTrade.hpp.html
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
struct NearbyBagTrade{std::size_t left,right;std::int64_t sum;};
inline std::optional<NearbyBagTrade> best_nearby_bag_trade(std::span<const std::int64_t> a,std::span<const std::int64_t>b,std::uint64_t d){
    constexpr auto bound=std::numeric_limits<std::int64_t>::max()/2;
    for(auto x:a)if(x < -bound||x>bound)throw std::out_of_range("price");
    for(auto y:b)if(y < -bound||y>bound)throw std::out_of_range("price");
    std::vector<std::pair<std::int64_t,std::size_t>> v;for(std::size_t j=0;j<b.size();++j)v.emplace_back(b[j],j);std::sort(v.begin(),v.end());std::optional<NearbyBagTrade> best;
    for(std::size_t i=0;i<a.size();++i){auto x=std::int64_t(a[i]);auto it=std::upper_bound(v.begin(),v.end(),x,[d](auto y,auto z){return y<z.first && std::uint64_t(z.first-y)>d;});
        if(it!=v.begin()){--it;if((it->first>=x || std::uint64_t(x-it->first)<=d) && (!best||x+it->first>best->sum))best=NearbyBagTrade{i,it->second,x+it->first};}}
    return best;
}
} // namespace eez::daily
