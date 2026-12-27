#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeLeafTreeRegions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeLeafTreeRegions.hpp.html
#include "detail/TransportRootIndex.hpp"
#include "../tree/VirtualForest.hpp"
#include <map>

namespace eez::daily {
struct MonochromeLeafTreeRegions {
    static int count(std::span<const int> p,std::span<const int> color,int mod=998244353){
        using namespace transport_detail;RootIndex t(p);check(color.size()==p.size()&&mod>0);
        std::map<int,std::vector<int>> groups;for(int i=0;i<t.tree.n;++i)groups[color[i]].push_back(i);
        std::int64_t ans=0;for(const auto &[c,marked]:groups){auto v=make_virtual_forest(t.tree.n,marked,{},[](int){return 0;},
                [&](int u){return t.po.first[u];},[&](int u){return t.po.past[u];},[&](int a,int b){return t.lca(a,b);});
            std::vector<std::int64_t> prod(v.vertices.size(),1%mod),single(v.vertices.size());
            for(auto it=v.order.rbegin();it!=v.order.rend();++it){int x=*it,par=v.parent[x];bool hit=color[v.vertices[x]]==c;
                auto open=(prod[x]+mod-(hit?0:1))%mod;
                auto complete=hit?prod[x]:(open+mod-single[x])%mod;ans=(ans+complete)%mod;
                if(par>=0){prod[par]=prod[par]*(1+open)%mod;single[par]=(single[par]+open)%mod;}}}
        return int(ans);
    }
};
} // namespace eez::daily
