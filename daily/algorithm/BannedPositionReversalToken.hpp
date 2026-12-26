#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BannedPositionReversalToken.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BannedPositionReversalToken.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <set>

namespace eez::daily {
inline std::vector<int> banned_position_reversal_token(int n,int start,int k,const std::vector<int>& banned){
    using namespace transport_detail;check(start>=0 && start<n && k>=1 && k<=n);std::vector<char> blocked(n);for(int x:banned){check(x>=0 && x<n && x!=start);blocked[x]=1;}
    std::array<std::set<int>,2> unseen;
    for(int i=0;i<n;++i)if(i!=start && !blocked[i])unseen[i%2].insert(unseen[i%2].end(),i);
    std::vector<int> d(n,-1),q{start};d[start]=0;
    for(std::size_t i=0;i<q.size();++i){int x=q[i];auto pos=[&](int l){return l+(k-1-(x-l));};
        int low=pos(std::max(0,x-(k-1))),high=pos(std::min(x,n-k));auto& pool=unseen[low%2];
        for(auto it=pool.lower_bound(low);it!=pool.end() && *it<=high;){int y=*it;it=pool.erase(it);d[y]=d[x]+1;q.push_back(y);}
    }
    return d;
}
} // namespace eez::daily
