#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRoadRemovalsForTwoZones.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRoadRemovalsForTwoZones.hpp.html
#include "detail/TransportTree.hpp"
#include "../tree/OfflineLCA.hpp"
#include <numeric>
#include <utility>
#include <array>

namespace eez::daily {
struct SingleRoadRemovalsForTwoZones {
    static std::vector<int> solve(int n,std::span<const std::pair<int,int>> e){
        using namespace transport_detail;check(n>=0);int m=size(e.size());std::vector<std::vector<std::pair<int,int>>> g(n);
        for(int i=0;i<m;++i){auto[a,b]=e[i];check(0<=a&&a<n&&0<=b&&b<n);g[a].emplace_back(b,i);g[b].emplace_back(a,i);}
        std::vector<int> p(n,-2),in(n,-1),depth(n),order,which(m,-1);
        for(int s=0;s<n;++s)if(p[s]==-2){std::size_t j=order.size();p[s]=-1;order.push_back(s);
            for(;j<order.size();++j){int u=order[j];for(auto [v,id]:g[u])if(p[v]==-2){p[v]=u;depth[v]=depth[u]+1;in[v]=id;which[id]=v;order.push_back(v);}}}
        auto lca=offline_lca(p,e);std::vector<std::array<long long,2>> count(n);int bad=0;std::vector<char> wrong(m);
        for(int i=0;i<m;++i)if(which[i]<0){auto [u,v]=e[i];int b=((depth[u]^depth[v])&1)==0;bad+=b;wrong[i]=b;
            ++count[u][b];++count[v][b];count[lca[i]][b]-=2;}
        std::vector<int> ans;if(!bad){ans.resize(m);std::iota(ans.begin(),ans.end(),0);return ans;}
        for(auto it=order.rbegin();it!=order.rend();++it){int u=*it;if(p[u]>=0)for(int b=0;b<2;++b)count[p[u]][b]+=count[u][b];}
        for(int i=0;i<m;++i){int v=which[i];if(v<0?(bad==1&&wrong[i]):(count[v][1]==bad&&!count[v][0]))ans.push_back(i);}
        return ans;
    }
};
} // namespace eez::daily
