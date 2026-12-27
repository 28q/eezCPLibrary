#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BottleneckFreightPairing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BottleneckFreightPairing.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <optional>
#include <cstdlib>

namespace eez::daily {
struct BottleneckFreightPairing {
    struct Road{int a,b;std::uint32_t weight;};
    static std::optional<std::uint64_t> minimum(int n,std::span<const Road> edges,std::span<const int> from,std::span<const int> to){
        using namespace transport_detail;check(n>=0&&from.size()==to.size());(void)size(from.size());std::vector<int> bal(n);
        for(int x:from){check(0<=x&&x<n);++bal[x];}for(int x:to){check(0<=x&&x<n);--bal[x];}
        std::vector<Road>e(edges.begin(),edges.end());for(auto r:e)check(0<=r.a&&r.a<n&&0<=r.b&&r.b<n);
        std::sort(e.begin(),e.end(),[](auto a,auto b){return a.weight<b.weight;});UnionFind uf(n);U total=0;
        for(auto[a,b,w]:e){int x=uf.leader(a),y=uf.leader(b);if(x==y)continue;int bx=bal[x],by=bal[y];
            if((bx>0&&by<0)||(bx<0&&by>0))total+=U(std::min(std::abs(bx),std::abs(by)))*w;
            uf.merge(x,y);bal[uf.leader(x)]=bx+by;}
        for(int i=0;i<n;++i)if(uf.leader(i)==i&&bal[i]!=0)return {};
        return total;
    }
};
} // namespace eez::daily
