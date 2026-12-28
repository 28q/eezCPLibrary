#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongCycleOrIndependentStations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LongCycleOrIndependentStations.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct LongCycleOrIndependentStations {
    struct Result{bool cycle;std::vector<int> vertices;};
    static Result find(int n,const std::vector<std::pair<int,int>>& edges){
        using transport_detail::check;check(n>=5);std::vector<std::vector<int>> g(n);
        for(auto [u,v]:edges){check(u>=0&&v>=0&&u<n&&v<n&&u!=v);g[u].push_back(v);g[v].push_back(u);}
        for(auto& a:g){std::sort(a.begin(),a.end());check(std::adjacent_find(a.begin(),a.end())==a.end());}
        std::vector<int> p(n,-1),d(n,-1),st{0},post;std::vector<std::size_t> at(n);d[0]=0;
        while(!st.empty()){int u=st.back();if(at[u]==g[u].size()){post.push_back(u);st.pop_back();continue;}
            int v=g[u][at[u]++];if(d[v]>=0)continue;p[v]=u;d[v]=d[u]+1;st.push_back(v);}
        check(post.size()==g.size());int k=1;while(1LL*k*k<n)++k;
        for(int v:post)for(int u:g[v])if(d[v]-d[u]>=k-1){std::vector<int>a{v};
            for(int w=v;w!=u;){w=p[w];a.push_back(w);}return {true,std::move(a)};}
        std::vector<bool> blocked(n);std::vector<int>a;
        for(int v:post)if(!blocked[v]){a.push_back(v);if(int(a.size())==k)break;for(int u:g[v])blocked[u]=true;}
        return {false,std::move(a)};
    }
};
} // namespace eez::daily
