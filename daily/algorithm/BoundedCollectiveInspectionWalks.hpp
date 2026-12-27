#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedCollectiveInspectionWalks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedCollectiveInspectionWalks.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct BoundedCollectiveInspectionWalks {
    using Road=std::pair<int,int>;
    static std::vector<std::vector<int>> build(int n,std::span<const Road> roads,int k){
        using transport_detail::check;check(1<=k&&k<=n);std::vector<std::vector<int>>g(n);for(auto[u,v]:roads){check(0<=u&&u<n&&0<=v&&v<n);g[u].push_back(v);g[v].push_back(u);}
        std::vector<bool> seen(n);std::vector<std::size_t> next(n);std::vector<int> stack{0},walk{0};seen[0]=true;int visits=1;
        while(!stack.empty()){int u=stack.back();auto& i=next[u];if(i==g[u].size()){stack.pop_back();if(!stack.empty())walk.push_back(stack.back());continue;}
            int v=g[u][i++];if(!seen[v]){seen[v]=true;++visits;walk.push_back(v);stack.push_back(v);}}
        check(visits==n);std::size_t limit=(2*std::size_t(n)+k-1)/k;std::vector<std::vector<int>> out;
        for(std::size_t l=0;l<walk.size();l+=limit)out.emplace_back(walk.begin()+l,walk.begin()+std::min(walk.size(),l+limit));
        while(int(out.size())<k)out.push_back({0});
        return out;
    }
};
} // namespace eez::daily
