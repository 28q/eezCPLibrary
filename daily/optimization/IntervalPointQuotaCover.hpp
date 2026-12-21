#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/IntervalPointQuotaCover.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/IntervalPointQuotaCover.hpp.html
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct IntervalPointQuota { std::int64_t left,right;std::uint64_t minimum; };
struct IntervalPointCover {
    std::uint64_t count;
    std::vector<std::pair<std::int64_t,std::int64_t>> ranges;
};

inline std::optional<IntervalPointCover> interval_point_quota_cover(std::span<const IntervalPointQuota> quotas) {
    using I=std::int64_t;using U=std::uint64_t;
    std::vector<IntervalPointQuota> tasks;
    std::vector<I> positions;
    for(auto x:quotas){
        if(x.left>x.right)throw std::invalid_argument("reversed point quota interval");
        if(x.minimum>U(x.right)-U(x.left))return std::nullopt;
        if(x.minimum){
            tasks.push_back(x);positions.push_back(x.left);positions.push_back(x.right);
        }
    }
    if(tasks.empty())return IntervalPointCover{0,{}};
    std::sort(tasks.begin(),tasks.end(),[](auto x,auto y){return x.right<y.right;});
    std::sort(positions.begin(),positions.end());
    positions.erase(std::unique(positions.begin(),positions.end()),positions.end());
    const auto n=positions.size()-1;
    FenwickTree<U> selected(n);
    std::vector<U> amounts(n);
    std::vector<std::size_t> previous(n+1);
    for(std::size_t i=0;i<=n;++i)previous[i]=i;
    const auto find=[&](std::size_t p){
        while(previous[p]!=p){previous[p]=previous[previous[p]];p=previous[p];}
        return p;
    };
    IntervalPointCover ans{0,{}};
    for(auto x:tasks){
        auto l=std::size_t(std::lower_bound(positions.begin(),positions.end(),x.left)-positions.begin());
        auto r=std::size_t(std::lower_bound(positions.begin(),positions.end(),x.right)-positions.begin());
        const auto present=selected.sum(l,r);
        if(present>=x.minimum)continue;
        auto need=x.minimum-present;
        for(auto p=find(r);need;p=find(p)){
            assert(p>l);
            const auto j=p-1;
            const auto length=U(positions[j+1])-U(positions[j]);
            const auto take=std::min(need,length-amounts[j]);
            need-=take;amounts[j]+=take;ans.count+=take;
            selected.add(j,take);
            if(amounts[j]==length)previous[p]=find(p-1);
        }
    }
    for(std::size_t i=0;i<n;++i)if(amounts[i]){
        const auto left=std::bit_cast<I>(U(positions[i+1])-amounts[i]),right=positions[i+1];
        if(!ans.ranges.empty()&&ans.ranges.back().second==left)ans.ranges.back().second=right;
        else ans.ranges.emplace_back(left,right);
    }
    return ans;
}

} // namespace eez::daily
