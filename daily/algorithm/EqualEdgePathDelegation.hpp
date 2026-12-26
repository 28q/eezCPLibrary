#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualEdgePathDelegation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualEdgePathDelegation.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::vector<bool> equal_edge_path_delegation(const std::vector<int>&parent){
    using namespace transport_detail;if(parent.empty())return {};Tree t(parent);std::vector<bool>ok(t.n);
    std::vector<int>extra(t.n),freq(t.n);for(int k=1;k<t.n;++k){if((t.n-1)%k)continue;
        bool good=true;for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,unpaired=0,value=0;
            for(int w:t.child[v]){int x=extra[w]+1;if(x==k)continue;
                if(freq[k-x]){--freq[k-x];--unpaired;value^=k-x;}else{++freq[x];++unpaired;value^=x;}}
            for(int w:t.child[v]){int x=extra[w]+1;if(x<k)freq[x]=0;}
            if(unpaired>1||(v==t.root&&unpaired)){good=false;break;}extra[v]=unpaired?value:0;}
        ok[k]=good;}
    return ok;
}
} // namespace eez::daily
