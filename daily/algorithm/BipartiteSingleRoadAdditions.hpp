#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BipartiteSingleRoadAdditions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BipartiteSingleRoadAdditions.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct BipartiteSingleRoadAdditions {
    using Edge=std::pair<int,int>;using I=std::int64_t;
    static I count(int n,std::span<const Edge> edges){
        using transport_detail::check;check(n>=0);std::vector<std::vector<int>> g(n);std::vector<Edge> e;
        for(auto [a,b]:edges){check(0<=a&&a<n&&0<=b&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);if(a>b)std::swap(a,b);e.emplace_back(a,b);}
        std::sort(e.begin(),e.end());check(std::adjacent_find(e.begin(),e.end())==e.end());std::vector<int> color(n,-1);
        auto pairs=[](I x){return x*(x-1)/2;};I ans=pairs(n)-I(e.size());for(int s=0;s<n;++s)if(color[s]<0){int ct[2]={0,0};color[s]=0;std::vector<int>q{s};
            for(std::size_t j=0;j<q.size();++j){int v=q[j];++ct[color[v]];for(int u:g[v]){if(color[u]==color[v])return 0;if(color[u]<0){color[u]=color[v]^1;q.push_back(u);}}}
            ans-=pairs(ct[0])+pairs(ct[1]);}
        return ans;
    }
};
} // namespace eez::daily
