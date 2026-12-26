#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoExplorerStampThreshold.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoExplorerStampThreshold.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <utility>

namespace eez::daily {
struct StampVisit{int a,b,need;};
inline std::vector<int> two_explorer_thresholds(int n,std::span<const std::pair<int,int>>roads,std::span<const StampVisit>queries){
    using namespace transport_detail;int m=size(roads.size()),q=size(queries.size());check(n>=0&&m<std::numeric_limits<int>::max());
    for(auto [u,v]:roads)check(u>=0&&u<n&&v>=0&&v<n);
    for(auto [u,v,need]:queries)check(u>=0&&u<n&&v>=0&&v<n&&need>=0);
    std::vector<int>lo(q,-1),hi(q,m+1),next(q);for(;;){bool any=false;std::vector<int>head(std::size_t(m)+1,-1);
        for(int i=0;i<q;++i)if(std::int64_t(hi[i])-lo[i]>1){int day=int((std::int64_t(hi[i])+lo[i])/2);next[i]=head[day];head[day]=i;any=true;}
        if(!any)break;
        UnionFind ds(n);for(int day=0;day<=m;++day){if(day>0){auto [u,v]=roads[day-1];ds.merge(u,v);}
            for(int i=head[day];i!=-1;i=next[i]){auto [a,b,k]=queries[i];int cnt=ds.size(a)+(ds.same(a,b)?0:ds.size(b));(cnt>=k?hi[i]:lo[i])=day;}}}
    for(int& x:hi)if(x==m+1)x=-1;
    return hi;
}
} // namespace eez::daily
