#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MostBalancedOneWayStations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MostBalancedOneWayStations.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct MostBalancedOneWayStations {
    struct Result{int count;std::vector<std::pair<int,int>> oriented;};
    static Result solve(int n,std::span<const std::pair<int,int>> roads){
        using namespace transport_detail;check(n>=0&&n<std::numeric_limits<int>::max());int m=size(roads.size());
        using Arc=std::pair<int,std::size_t>;std::vector<std::vector<Arc>> g(n+1);
        std::size_t ids=0;auto link=[&](int u,int v){g[u].emplace_back(v,ids);g[v].emplace_back(u,ids++);};
        for(auto [u,v]:roads){check(0<=u&&u<n&&0<=v&&v<n);link(u,v);}
        int count=n;for(int u=0;u<n;++u)if(g[u].size()%2){--count;link(u,n);}
        std::vector<char> used(ids);std::vector<std::pair<int,int>> ans(m);
        for(int root=0;root<=n;++root){std::vector<int> st{root};
            while(!st.empty()){
                int u=st.back();if(g[u].empty()){st.pop_back();continue;}
                auto [v,id]=g[u].back();g[u].pop_back();if(used[id])continue;used[id]=1;
                if(id<roads.size())ans[id]={u,v};
                st.push_back(v);
            }
        }
        return {count,std::move(ans)};
    }
};
} // namespace eez::daily
