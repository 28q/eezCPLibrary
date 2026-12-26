#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OverlappingProductionStreams.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OverlappingProductionStreams.hpp.html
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
inline std::optional<std::uint64_t> earliest_overlapping_production(std::span<const std::pair<std::uint32_t,std::uint32_t>> types,std::uint64_t goal){
    using U=std::uint64_t;if(!goal)return 0;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a;for(auto [t,d]:types)if(t&&d)a.emplace_back(t,d);if(a.empty())return std::nullopt;
    std::sort(a.begin(),a.end());std::vector<U> suffix(a.size()+1);for(std::size_t i=a.size();i--;)suffix[i]=std::max<U>(a[i].second,suffix[i+1]);
    const auto mul=[&](U x,U y){return y && x>goal/y?goal:x*y;};
    const auto plus=[&](U x,U y){return x>=goal-y?goal:x+y;};
    U left=1,fixed=0,remaining=goal;
    auto chunk=[&](U r,U slope){U split=slope?std::min(r,fixed/slope):r;
        U nflat=split>=left?split-left+1:0;U sum=mul(fixed,nflat);
        if(split<r){U lo=std::max(left,split+1),count=r-lo+1;
            U x=count,y=count-1;if(x%2)y/=2;else x/=2;
            sum=plus(sum,mul(slope,plus(mul(lo,count),mul(x,y))));}
        return sum;};
    for(std::size_t i=0;i<a.size();){U right=std::min<U>(a[i].first,goal),slope=suffix[i];U produced=chunk(right,slope);
        if(produced>=remaining){U l=left,r=right;while(l<r){U m=l+(r-l)/2;if(chunk(m,slope)>=remaining)r=m;else l=m+1;}return l;}
        remaining-=produced;U stop=a[i].first;while(i<a.size()&&a[i].first==stop){fixed=std::max(fixed,U(a[i].first)*a[i].second);++i;}left=right+1;}
    return left-1+(remaining-1)/fixed+1;
}
} // namespace eez::daily
