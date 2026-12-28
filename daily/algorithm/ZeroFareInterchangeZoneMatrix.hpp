#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroFareInterchangeZoneMatrix.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <optional>

namespace eez::daily {
struct ZeroFareInterchangeZoneMatrix {
    struct Road {int u,v;std::uint32_t fare;};
    using Matrix=std::vector<std::vector<std::int64_t>>;
    static std::optional<Matrix> build(const std::vector<int>& zone,int k,const std::vector<Road>& e) {
        using namespace transport_detail;int n=size(zone.size());check(k>0&&k<=n);UnionFind f(n);for(int z:zone)check(0<=z&&z<k);
        for(auto [u,v,w]:e){check(u>=0&&u<n&&v>=0&&v<n);if(!w)f.merge(u,v);}
        std::vector<int> rep(k,-1);bool ok=true;for(int v=0;v<n;++v){int& r=rep[zone[v]];if(r<0)r=v;else if(!f.same(r,v))ok=false;}
        check(std::find(rep.begin(),rep.end(),-1)==rep.end());if(!ok)return std::nullopt;
        Matrix d(k,std::vector<std::int64_t>(k,-1));for(int i=0;i<k;++i)d[i][i]=0;
        for(auto [u,v,w]:e){int a=zone[u],b=zone[v];if(d[a][b]<0||w<d[a][b])d[a][b]=d[b][a]=w;}
        for(int t=0;t<k;++t)for(int i=0;i<k;++i)if(d[i][t]>=0)for(int j=0;j<k;++j)if(d[t][j]>=0){
            U x=static_cast<U>(d[i][t])+static_cast<U>(d[t][j]);if(x<=static_cast<U>(std::numeric_limits<std::int64_t>::max())&&(d[i][j]<0||x<static_cast<U>(d[i][j])))d[i][j]=static_cast<std::int64_t>(x);}
        return d;
    }
};
} // namespace eez::daily
