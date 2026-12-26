#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatableRoadBitAndFares.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatableRoadBitAndFares.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>
#include <optional>

namespace eez::daily {
struct BitAndFareRoad{int u,v;std::uint32_t fare;};
class RepeatableRoadBitAndFares{
    std::vector<int> root_;std::vector<std::uint32_t> fare_;
public:
    RepeatableRoadBitAndFares(int n,const std::vector<BitAndFareRoad>& roads){
        using namespace transport_detail;check(n>=0);root_.resize(n);std::iota(root_.begin(),root_.end(),0);std::vector<int> sz(n,1);
        auto find=[&](int u){while(root_[u]!=u){root_[u]=root_[root_[u]];u=root_[u];}return u;};
        for(auto [x,y,w]:roads){(void)w;check(x>=0 && x<n && y>=0 && y<n);int a=find(x),b=find(y);
            if(a!=b){if(sz[a]<sz[b])std::swap(a,b);root_[b]=a;sz[a]+=sz[b];}}
        for(int i=0;i<n;++i)root_[i]=find(i);
        fare_.assign(n,std::numeric_limits<std::uint32_t>::max());for(auto e:roads)fare_[root_[e.u]]&=e.fare;
    }
    std::optional<std::uint32_t> query(int a,int b)const{
        int n=transport_detail::size(root_.size());transport_detail::check(a>=0 && a<n && b>=0 && b<n);
        if(a==b)return 0;
        if(root_[a]!=root_[b])return std::nullopt;
        return fare_[root_[a]];
    }
};
} // namespace eez::daily
