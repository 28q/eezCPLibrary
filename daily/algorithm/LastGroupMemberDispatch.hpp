#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastGroupMemberDispatch.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LastGroupMemberDispatch.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
struct LastGroupMemberDispatch {
    static std::vector<int> members(int n,const std::vector<std::vector<int>>& groups,std::span<const int> seed){
        using namespace transport_detail;check(n>=0);int m=size(groups.size());std::vector<std::vector<int>>member(n);std::vector<int>last(n,-1),count(m),val(m);
        for(int j=0;j<m;++j){count[j]=size(groups[j].size());check(count[j]>=2);for(int x:groups[j]){check(0<=x&&x<n&&last[x]!=j);last[x]=j;member[x].push_back(j);val[j]^=x;}}
        std::vector<bool> seen(n);std::vector<int>q;auto offer=[&](int x){if(!seen[x]){seen[x]=true;q.push_back(x);}};
        for(int x:seed){check(0<=x&&x<n);offer(x);}for(std::size_t i=0;i<q.size();++i){int x=q[i];for(int j:member[x]){val[j]^=x;if(--count[j]==1)offer(val[j]);}}
        q.clear();for(int x=0;x<n;++x)if(seen[x])q.push_back(x);
        return q;
    }
};
} // namespace eez::daily
