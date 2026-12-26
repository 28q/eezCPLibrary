#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FreshBatchServiceOrders.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FreshBatchServiceOrders.hpp.html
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
struct FreshBatchOrder{std::size_t happy=0;std::vector<std::size_t> order;};
inline FreshBatchOrder fresh_batch_service_orders(std::span<const std::uint32_t> sizes,std::uint32_t b,std::size_t state_limit=2000000){
    if(!b||b>64||!state_limit)throw std::invalid_argument("box size or state limit");
    if(sizes.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("group count");
    std::vector<std::vector<std::size_t>> ids(b);for(std::size_t i=0;i<sizes.size();++i){if(!sizes[i])throw std::invalid_argument("positive group");ids[sizes[i]%b].push_back(i);}
    std::vector<std::size_t> stride(b);std::size_t states=1;for(std::size_t r=1;r<b;++r){auto radix=ids[r].size()+1;if(!radix||states>state_limit/radix)throw std::length_error("count-state limit");stride[r]=states;states*=radix;}
    std::vector<std::uint32_t> dp(states);std::vector<std::uint8_t> from(states);for(std::size_t s=0;s<states;++s){std::uint64_t sum=0;for(std::size_t r=1;r<b;++r)sum+=(s/stride[r]%(ids[r].size()+1))*r;
        for(std::size_t r=1;r<b;++r)if(s/stride[r]%(ids[r].size()+1)<ids[r].size()){auto next=s+stride[r];auto v=dp[s]+(sum%b==0);if(!from[next]||v>dp[next]){dp[next]=v;from[next]=std::uint8_t(r);}}}
    FreshBatchOrder out{ids[0].size()+dp.back(),ids[0]};std::vector<std::size_t> rev;for(std::size_t s=states-1;s;){auto r=from[s];rev.push_back(ids[r].back());ids[r].pop_back();s-=stride[r];}out.order.insert(out.order.end(),rev.rbegin(),rev.rend());return out;
}
} // namespace eez::daily
