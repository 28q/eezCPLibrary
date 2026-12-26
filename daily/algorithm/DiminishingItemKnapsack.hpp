#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiminishingItemKnapsack.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DiminishingItemKnapsack.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::uint64_t diminishing_item_knapsack(std::span<const std::pair<std::uint32_t,std::uint32_t>> types,std::uint32_t capacity){
    using U=std::uint64_t;if(U(capacity)+1>std::numeric_limits<std::size_t>::max())throw std::length_error("capacity table");
    std::map<std::uint32_t,std::priority_queue<std::uint32_t>> groups;for(auto [w,v]:types){if(!w)throw std::invalid_argument("positive item weight");if(w<=capacity&&v>1)groups[w].push(v-1);}
    std::vector<U> dp(std::size_t(capacity)+1);for(auto&[w,heap]:groups){std::vector<U> gain(1);while(!heap.empty()&&gain.size()<=capacity/w){auto x=heap.top();heap.pop();gain.push_back(gain.back()+x);if(x>2)heap.push(x-2);}
        for(std::size_t cap=dp.size();cap-->w;)for(std::size_t k=1;k<gain.size()&&k<=cap/w;++k)dp[cap]=std::max(dp[cap],dp[cap-k*w]+gain[k]);}
    return dp.back();
}
} // namespace eez::daily
