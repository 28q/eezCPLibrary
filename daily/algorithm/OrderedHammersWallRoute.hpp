#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedHammersWallRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedHammersWallRoute.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <optional>

namespace eez::daily {
inline std::optional<std::uint64_t> ordered_hammers_wall_route(std::int32_t goal,const std::vector<std::int32_t>&wall,const std::vector<std::int32_t>&hammer){
    using namespace transport_detail;check(wall.size()==hammer.size()&&goal!=0);int k=size(wall.size());
    if(k>(std::numeric_limits<int>::max()-2)/2)throw std::length_error("wall count");
    std::vector<std::int32_t>x{0,goal};x.insert(x.end(),wall.begin(),wall.end());x.insert(x.end(),hammer.begin(),hammer.end());std::sort(x.begin(),x.end());
    check(std::adjacent_find(x.begin(),x.end())==x.end());int n=size(x.size());
    auto index=[&](std::int32_t p){return static_cast<int>(std::lower_bound(x.begin(),x.end(),p)-x.begin());};
    std::vector<int>key(n,-1);for(int i=0;i<k;++i)key[index(wall[i])]=index(hammer[i]);int start=index(0),dest=index(goal);
    constexpr U hi=std::numeric_limits<U>::max();std::vector<std::array<U,2>>now(n,{hi,hi}),later(n,{hi,hi});now[start]={0,0};U ans=hi;
    auto gap=[&](int a,int b){return U(std::int64_t(x[b])-x[a]);};
    for(int length=1;length<=n;++length){std::fill(later.begin(),later.end(),std::array<U,2>{hi,hi});
        for(int l=std::max(0,start-length+1);l<=std::min(start,n-length);++l){int r=l+length-1;auto cur=now[l];
            if(l==dest)ans=std::min(ans,cur[0]);
            if(r==dest)ans=std::min(ans,cur[1]);
            auto open=[&](int v){return key[v]<0||(key[v]>=l&&key[v]<=r);};
            for(int side:{0,1})if(cur[side]!=hi){int p=side?r:l;
                if(l&&open(l-1))later[l-1][0]=std::min(later[l-1][0],cur[side]+gap(l-1,p));
                if(r+1<n&&open(r+1))later[l][1]=std::min(later[l][1],cur[side]+gap(p,r+1));}}
        now.swap(later);}
    if(ans==hi)return std::nullopt;
    return ans;
}
} // namespace eez::daily
