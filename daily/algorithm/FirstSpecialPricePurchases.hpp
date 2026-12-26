#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstSpecialPricePurchases.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstSpecialPricePurchases.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::size_t> special_first_purchases(std::span<const std::pair<std::uint32_t,std::uint32_t>> costs,std::uint64_t budget){
    using U=std::uint64_t;const auto n=costs.size();if(n>std::numeric_limits<std::uint32_t>::max())throw std::length_error("purchase count");
    std::vector<std::size_t> ids(n),rank(n);std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return costs[i].second<costs[j].second;});
    std::vector<U> sum(n+1);for(std::size_t i=0;i<n;++i){sum[i+1]=sum[i]+costs[ids[i]].second;rank[ids[i]]=i;}
    std::size_t best=0,first=0;for(std::size_t i=0;i<n;++i)if(costs[i].first<=budget){
        U left=budget-costs[i].first;std::size_t lo=0,hi=n-1;
        while(lo<hi){auto k=lo+(hi-lo+1)/2;auto spend=rank[i]<k?sum[k+1]-costs[i].second:sum[k];if(spend<=left)lo=k;else hi=k-1;}
        if(1+lo>best){best=1+lo;first=i;}}
    std::vector<std::size_t> order;if(best)order.push_back(first);for(auto i:ids)if(order.size()<best && i!=first)order.push_back(i);return order;
}
} // namespace eez::daily
