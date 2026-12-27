#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DescendingStopsWithTurnEnergy.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DescendingStopsWithTurnEnergy.hpp.html
#include "detail/TransportTree.hpp"
#include <tuple>

namespace eez::daily {
struct DescendingStopsWithTurnEnergy {
    struct Stop{std::uint32_t x,y,gain;};
    static std::int64_t maximum(std::vector<Stop> p,std::uint32_t turn_cost) {
        using namespace transport_detail;using I=std::int64_t;int n=size(p.size());if(!n)return 0;std::vector<std::uint32_t>xs;for(auto z:p)xs.push_back(z.x);
        std::sort(xs.begin(),xs.end());xs.erase(std::unique(xs.begin(),xs.end()),xs.end());int c=size(xs.size());
        std::sort(p.begin(),p.end(),[](Stop a,Stop b){return a.y!=b.y?a.y>b.y:a.x<b.x;});
        constexpr I neg=std::numeric_limits<I>::min()/2;std::vector<I>r(std::size_t(c)+1,neg),l=r,rv(n),lv(n);std::vector<int>ix(n);
        for(int i=0;i<n;++i)ix[i]=int(std::lower_bound(xs.begin(),xs.end(),p[i].x)-xs.begin())+1;
        auto query=[&](const auto& tree,int k){I v=neg;for(;k;k-=k&-k)v=std::max(v,tree[k]);return v;};
        auto put=[&](auto& tree,int k,I v){for(std::size_t j=static_cast<unsigned>(k);j<tree.size();j+=j&-j)tree[j]=std::max(tree[j],v);};
        I hiR=0,hiL=-I(turn_cost),fee=turn_cost;for(int a=0;a<n;){int b=a+1;while(b<n&&p[b].y==p[a].y)++b;
            I v=std::max({I{0},hiL-fee,hiR-2*fee});for(int j=a;j<b;++j){v=std::max(v,query(r,ix[j]))+p[j].gain;rv[j]=v;}
            v=std::max(hiR-fee,hiL-2*fee);for(int j=b;j-- >a;){v=std::max(v,query(l,c-ix[j]+1))+p[j].gain;lv[j]=v;}
            for(int j=a;j<b;++j){put(r,ix[j],rv[j]);put(l,c-ix[j]+1,lv[j]);hiR=std::max(hiR,rv[j]);hiL=std::max(hiL,lv[j]);}a=b;}
        return std::max(hiR,hiL);
    }
};
} // namespace eez::daily
