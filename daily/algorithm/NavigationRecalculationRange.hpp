#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NavigationRecalculationRange.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NavigationRecalculationRange.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <utility>

namespace eez::daily {
inline std::pair<int,int> navigation_recalculation_range(int n,const std::vector<std::pair<int,int>>&arc,const std::vector<int>&path){
    using namespace transport_detail;check(n>0&&!path.empty());std::vector<std::vector<int>>out(n),rev(n);for(auto[a,b]:arc){
        check(a>=0&&a<n&&b>=0&&b<n);out[a].push_back(b);rev[b].push_back(a);}
    std::vector<bool>used(n);for(int v:path){check(v>=0&&v<n&&!used[v]);used[v]=true;}
    std::vector<int>d(n,-1);std::queue<int>q;d[path.back()]=0;q.push(path.back());while(!q.empty()){int v=q.front();q.pop();
        for(int u:rev[v])if(d[u]<0){d[u]=d[v]+1;q.push(u);}}
    int lo=0,hi=0;for(std::size_t i=1;i<path.size();++i){int a=path[i-1],b=path[i];bool actual=false,alternative=false;
        for(int v:out[a]){actual|=v==b;alternative|=v!=b&&d[v]>=0&&d[a]-1==d[v];}check(actual);
        if(d[a]-1!=d[b]){++lo;++hi;}else if(alternative)++hi;}
    return {lo,hi};
}
} // namespace eez::daily
