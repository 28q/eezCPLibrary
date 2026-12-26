#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdTopBenefits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdTopBenefits.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint64_t> threshold_top_benefits(std::span<const std::pair<std::int32_t,std::int32_t>> items,std::size_t k){
    using U=std::uint64_t;if(items.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("number of items");std::vector<std::size_t> ids(items.size());
    std::iota(ids.begin(),ids.end(),std::size_t(0));std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return items[i].first<items[j].first;});
    std::vector<U> ans(items.size());std::priority_queue<std::int32_t,std::vector<std::int32_t>,std::greater<>> top;U total=0;
    for(std::size_t l=0;l<ids.size();){std::size_t r=l;while(r<ids.size()&&items[ids[l]].first==items[ids[r]].first)ans[ids[r++]]=total;
        for(auto i=l;i<r;++i){auto x=items[ids[i]].second;if(x<=0)continue;top.push(x);total+=U(x);if(top.size()>k){total-=U(top.top());top.pop();}}l=r;}
    return ans;
}
} // namespace eez::daily
