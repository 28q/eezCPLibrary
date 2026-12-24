#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumSubsetWindowCoupons.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSubsetWindowCoupons.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <queue>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
struct SubsetWindowCoupon{std::size_t left,right;}; // [left,right)
// Coupon j may be used once: add one to any subset of its interval.
inline std::optional<std::vector<std::size_t>> minimum_subset_window_coupons(
        std::span<const int> p,std::span<const int> q,std::span<const SubsetWindowCoupon> coupons){
    const auto n=p.size();if(q.size()!=n)return std::nullopt;
    std::vector<std::pair<std::size_t,std::size_t>> by_left;
    for(std::size_t j=0;j<coupons.size();++j){
        auto [l,r]=coupons[j];if(l>r || r>n)return std::nullopt;by_left.emplace_back(l,j);
    }
    std::sort(by_left.begin(),by_left.end());
    std::priority_queue<std::pair<std::size_t,std::size_t>> unused;
    std::vector<std::size_t>end(n+1),chosen;std::size_t active=0,t=0;
    for(std::size_t i=0;i<n;++i){
        if(q[i]<p[i])return std::nullopt;
        active-=end[i];
        while(t<by_left.size() && by_left[t].first==i){
            const auto j=by_left[t++].second;unused.emplace(coupons[j].right,j);
        }
        const auto need=std::uint64_t(std::int64_t(q[i])-p[i]);
        while(active<need){
            if(unused.empty() || unused.top().first<=i)return std::nullopt;
            auto [r,j]=unused.top();unused.pop();chosen.push_back(j);++end[r];++active;
        }
    }
    return chosen;
}
}  // namespace eez::daily
