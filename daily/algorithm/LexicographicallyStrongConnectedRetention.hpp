#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicallyStrongConnectedRetention.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicallyStrongConnectedRetention.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>

namespace eez::daily {
inline std::vector<int> lexicographically_strong_connected_retention(const std::vector<int>& p,int close){
    using namespace transport_detail;Tree t(p);check(close>=0 && close<t.n);int root=t.n-1;std::vector<int> par(t.n,-1),depth(t.n),q{root};par[root]=root;
    for(std::size_t i=0;i<q.size();++i){int v=q[i];auto visit=[&](int u){if(u>=0 && par[u]<0){par[u]=v;depth[u]=depth[v]+1;q.push_back(u);}};
        visit(p[v]);for(int u:t.child[v])visit(u);}
    std::vector<std::vector<int>> up{par};for(std::size_t span=1;span<p.size();span*=2){auto row=up.back();for(int& u:row)u=up.back()[u];up.push_back(std::move(row));}
    std::vector<char> keep(t.n);keep[root]=1;int room=t.n-close-1;
    for(int v=root-1;v>=0 && room;--v)if(!keep[v]){int u=v;for(auto it=up.rbegin();it!=up.rend();++it)if(!keep[(*it)[u]])u=(*it)[u];
        int need=depth[v]-depth[u]+1;if(need<=room){room-=need;for(int w=v;!keep[w];w=par[w])keep[w]=1;}}
    std::vector<int> removed;for(int v=0;v<t.n;++v)if(!keep[v])removed.push_back(v);
    return removed;
}
} // namespace eez::daily
