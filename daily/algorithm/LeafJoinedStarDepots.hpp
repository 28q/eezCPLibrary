#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeafJoinedStarDepots.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeafJoinedStarDepots.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct LeafJoinedStarDepots {
    struct Plan{std::vector<int> centers,owner;};
    static std::optional<Plan> solve(std::span<const int> p){
        transport_detail::Tree t(p);int n=t.n;if(n<3)return {};
        std::vector<std::vector<int>> g=t.child;for(int i=0;i<n;++i)if(p[i]>=0)g[i].push_back(p[i]);
        int leaf=0;while(g[leaf].size()!=1)++leaf;std::vector<int>d(n,-1),q{leaf};d[leaf]=0;
        for(std::size_t i=0;i<q.size();++i)for(int v:g[q[i]])if(d[v]<0){d[v]=d[q[i]]+1;q.push_back(v);}
        Plan a{{},std::vector<int>(n,-1)};for(int i=0;i<n;++i)if(d[i]%3==1){if(g[i].size()<2)return {};a.centers.push_back(i);a.owner[i]=i;}
        for(int i=0;i<n;++i)if(d[i]%3!=1){if(g[i].size()>2)return {};
            for(int v:g[i])if(d[v]%3==1){if(a.owner[i]>=0)return {};a.owner[i]=v;}
            if(a.owner[i]<0)return {};
        }
        return a;
    }
};
} // namespace eez::daily
