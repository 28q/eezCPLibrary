#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TransitTransferStationMedian.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TransitTransferStationMedian.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"

namespace eez::daily {
struct TransitTransferStationMedian {
    struct Result{int station;std::int64_t sum;};
    static std::optional<Result> best(int n,const std::vector<std::vector<int>>& lines){
        using transport_detail::check;check(n>=0);
        std::vector<std::vector<int>> g(n);std::vector<int> last(n,-1),count(n),hub;
        for(int i=0,k=transport_detail::size(lines.size());i<k;++i){
            int p=-1;
            for(int x:lines[i]){check(x>=0&&x<n);if(last[x]!=i){last[x]=i;++count[x];}
                if(p!=-1){g[p].push_back(x);g[x].push_back(p);}p=x;}
        }
        for(int i=0;i<n;++i) if(count[i]>=2)hub.push_back(i);
        std::optional<Result> r;
        for(int h:hub){
            auto d=bfs(g,h);std::int64_t sum=0;
            for(int j:hub){if(!d.dist[j])return std::nullopt;sum+=*d.dist[j];}
            if(!r||sum<r->sum)r=Result{h,sum};
        }
        return r;
    }
};
} // namespace eez::daily
