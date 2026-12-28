#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPassTreePaintingTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPassTreePaintingTour.hpp.html
#include "detail/TransportTreeHops.hpp"

namespace eez::daily {
struct TwoPassTreePaintingTour {
    static std::int64_t minimum(const std::vector<int>& parent,int a,int b) {
        using namespace transport_detail;Tree t(parent);check(b>=0&&b<t.n);auto d=tree_hops(t,parent,a).distance;
        int h=d[b]/2+d[b]%2,c=b;for(int j=0;j<h;++j){int next=parent[c];
            if(next<0||d[next]>=d[c]){next=-1;for(int u:t.child[c])if(d[u]<d[c]){next=u;break;}}
            c=next;}
        auto e=tree_hops(t,parent,c).distance;return 2LL*(t.n-1)+h-*std::max_element(e.begin(),e.end());
    }
};
} // namespace eez::daily
