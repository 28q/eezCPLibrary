#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonshorteningRoadAdditions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NonshorteningRoadAdditions.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct NonshorteningRoadAdditions {
    static std::uint64_t count(int n,std::span<const std::pair<int,int>> edges,int s,int t) {
        using namespace transport_detail;check(0<=s&&s<n&&0<=t&&t<n);
        std::vector<std::vector<int>> g(n);for(auto [u,v]:edges){
            check(0<=u&&u<n&&0<=v&&v<n&&u!=v);g[u].push_back(v);g[v].push_back(u);}
        auto bfs=[&](int x){std::vector<int>d(n,-1),q{x};d[x]=0;
            for(std::size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}
            check(size(q.size())==n);return d;};
        auto a=bfs(s),b=bfs(t);std::vector<int> tag(n,-1);U ans=0;
        for(int u=0;u<n;++u){for(int v:g[u]){check(tag[v]!=u);tag[v]=u;}
            for(int v=u+1;v<n;++v)if(tag[v]!=u&&1LL+a[u]+b[v]>=a[t]&&1LL+a[v]+b[u]>=a[t])++ans;
        }
        return ans;
    }
};
} // namespace eez::daily
