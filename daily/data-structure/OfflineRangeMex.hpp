#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineRangeMex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineRangeMex.hpp.html
#include "SegmentTree.hpp"
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<std::integral T>
std::vector<std::size_t> offline_range_mex(const std::vector<T>& a,
    std::span<const std::pair<std::size_t,std::size_t>> queries) {
    using S=std::size_t;
    if(a.size()==std::numeric_limits<S>::max())throw std::length_error("offline_range_mex size");
    std::vector<S> order(queries.size()),answer(queries.size());
    std::iota(order.begin(),order.end(),S(0));
    for(const auto& [l,r]:queries)if(l>r||r>a.size())throw std::out_of_range("offline_range_mex range");
    std::sort(order.begin(),order.end(),[&](S u,S v){return queries[u].second<queries[v].second;});
    auto op=[](S a,S b){return std::min(a,b);};
    SegmentTree tree(std::vector<S>(a.size()+1),std::numeric_limits<S>::max(),op);
    S right=0;
    for(S q:order){
        auto [l,r]=queries[q];
        while(right<r){
            const auto x=a[right++];
            if constexpr(std::signed_integral<T>) if(x<0)continue;
            const auto u=static_cast<std::uintmax_t>(x);
            if(u<=a.size())tree.set(static_cast<S>(u),right);
        }
        answer[q]=tree.max_right(0,[&](S last){return last>l;});
    }
    return answer;
}

} // namespace eez::daily
