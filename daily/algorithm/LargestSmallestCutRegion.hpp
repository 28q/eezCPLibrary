#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestSmallestCutRegion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestSmallestCutRegion.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct SizedRoadRegionPlan{int minimum_size;std::vector<int> cut_child;};
inline SizedRoadRegionPlan largest_smallest_cut_region(const std::vector<int>& p,int k){
    using namespace transport_detail;Tree t(p);check(k>=0 && k<t.n);
    auto parts=[&](int floor,std::vector<int>*cuts){std::vector<int> sz(t.n,1);int total=0;
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(sz[v]>=floor){++total;
                if(cuts && v!=t.root && size(cuts->size())<k)cuts->push_back(v);}
            else if(v!=t.root)sz[p[v]]+=sz[v];}
        return total;
    };
    int l=1,h=t.n/(k+1);while(l<h){int d=h-l,mid=l+d/2+d%2;if(parts(mid,nullptr)>k)l=mid;else h=mid-1;}
    std::vector<int> cuts;parts(l,&cuts);return {l,cuts};
}
} // namespace eez::daily
