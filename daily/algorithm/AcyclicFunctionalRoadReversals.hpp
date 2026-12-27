#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AcyclicFunctionalRoadReversals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AcyclicFunctionalRoadReversals.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct AcyclicFunctionalRoadReversals {
    static std::uint32_t count(std::span<const int> dest,std::uint32_t mod){
        using namespace transport_detail;check(mod>0);int n=size(dest.size());std::vector<int> deg(n),q;bool self=false;
        for(int i=0;i<n;++i){int v=dest[i];check(0<=v&&v<n);self|=v==i;++deg[v];}
        if(self)return 0;
        for(int i=0;i<n;++i)if(!deg[i])q.push_back(i);
        U ans=1%mod;for(std::size_t i=0;i<q.size();++i){ans=2*ans%mod;if(!--deg[dest[q[i]]])q.push_back(dest[q[i]]);}
        for(int i=0;i<n;++i)if(deg[i]){U x=1%mod;int v=i;do{deg[v]=0;x=2*x%mod;v=dest[v];}while(v!=i);
            ans=ans*((x+2ULL*mod-2)%mod)%mod;}
        return static_cast<std::uint32_t>(ans);
    }
};
} // namespace eez::daily
