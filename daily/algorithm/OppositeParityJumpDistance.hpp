#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OppositeParityJumpDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OppositeParityJumpDistance.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>

namespace eez::daily {
inline std::vector<int> opposite_parity_jump_distance(const std::vector<std::uint32_t>& a){
    using namespace transport_detail;int n=size(a.size());std::vector<std::vector<int>>rev(n);
    for(int i=0;i<n;++i){U dx=a[i];if(dx<=U(i))rev[i-static_cast<int>(dx)].push_back(i);
        if(dx&&dx<U(n-i))rev[i+static_cast<int>(dx)].push_back(i);}
    std::vector<int> result(n,-1);
    for(unsigned p:{0u,1u}){std::vector<int>d(n,-1);std::queue<int>q;
        for(int i=0;i<n;++i)if((a[i]&1u)==p){d[i]=0;q.push(i);}
        while(!q.empty()){int v=q.front();q.pop();for(int w:rev[v])if(d[w]<0){d[w]=d[v]+1;q.push(w);}}
        for(int i=0;i<n;++i)if((a[i]&1u)!=p)result[i]=d[i];}
    return result;
}
} // namespace eez::daily
