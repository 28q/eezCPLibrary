#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedExactTreeJumpDistances.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedExactTreeJumpDistances.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>

namespace eez::daily {
struct RepeatedExactTreeJumpDistances {
    static std::vector<int> minimum(const std::vector<int>& p,int s,int k){
        transport_detail::Tree t(p);int n=t.n;transport_detail::check(s>=0&&s<n&&k>0);
        std::vector<int> ans(n,-1);ans[s]=0;if(k>=n)return ans;
        std::vector<std::vector<int>> g(n);for(int u:t.order)if(p[u]>=0){g[u].push_back(p[u]);g[p[u]].push_back(u);}
        struct State{int v,from,step,jumps;};std::queue<State> q;q.push({s,-1,0,0});
        std::vector<std::vector<int>> first(n,std::vector<int>(k,-2));
        while(!q.empty()){auto [u,from,r,jumps]=q.front();q.pop();int& old=first[u][r];
            auto push=[&](int x){bool end=r+1==k;q.push({x,u,end?0:r+1,jumps+int(end)});};
            if(old==-2){old=(r?from:-3);if(!r)ans[u]=jumps;
                for(int v:g[u])if(!r||v!=from)push(v);}
            else if(old>=0&&old!=from){int v=old;old=-3;push(v);}
        }
        return ans;
    }
};
} // namespace eez::daily
