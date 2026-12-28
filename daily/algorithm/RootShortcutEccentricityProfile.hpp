#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RootShortcutEccentricityProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RootShortcutEccentricityProfile.hpp.html
#include "detail/TransportRootIndex.hpp"

namespace eez::daily {
struct RootShortcutEccentricityProfile {
    static std::vector<int> profile(const std::vector<int>& p){
        transport_detail::RootIndex q(p);auto& t=q.tree;int n=t.n;
        std::vector<int> radius(n,-1),ans(n);int a=-1,b=-1,d=0,at=n;
        for(int h=n;h-->0;){
            while(at&&t.depth[t.order[at-1]]>h){int v=t.order[--at];if(a<0){a=b=v;continue;}
                int x=q.distance(a,v),y=q.distance(b,v);if(x>=y&&x>d){b=v;d=x;}else if(y>d){a=v;d=y;}}
            if(a>=0)radius[h]=d/2+d%2;
        }
        for(int j=0;j<n;++j){int lo=-1,hi=n-1;while(hi-lo>1){int h=lo+(hi-lo)/2;
            if(radius[h]<0||radius[h]<=h-(j+1))hi=h;else lo=h;}ans[j]=hi;}
        return ans;
    }
};
} // namespace eez::daily
