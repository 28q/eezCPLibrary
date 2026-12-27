#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeEdgeJourneyStationScore.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeEdgeJourneyStationScore.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <optional>
#include <utility>

namespace eez::daily {
struct ThreeEdgeJourneyStationScore {
    struct Result {std::int64_t score;std::array<int,4> stops;};
    static std::optional<Result> best(const std::vector<std::int32_t>& weight,const std::vector<std::pair<int,int>>& roads) {
        using namespace transport_detail;int n=size(weight.size());std::vector<std::array<int,3>> adj(n,{-1,-1,-1});
        auto keep=[&](int u,int v){auto& top=adj[u];if(std::find(top.begin(),top.end(),v)!=top.end())return;
            for(int& x:top)if(x<0||weight[v]>weight[x]){std::swap(x,v);if(v<0)break;}};
        for(auto [a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);keep(a,b);keep(b,a);}
        std::optional<Result> r;for(auto [b,c]:roads)for(int a:adj[b])if(a>=0&&a!=c)
            for(int d:adj[c])if(d>=0&&d!=a&&d!=b){std::int64_t sum=std::int64_t(weight[a])+weight[b]+weight[c]+weight[d];
                if(!r||sum>r->score)r=Result{sum,{a,b,c,d}};}
        return r;
    }
};
} // namespace eez::daily
