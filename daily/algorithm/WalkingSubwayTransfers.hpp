#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WalkingSubwayTransfers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WalkingSubwayTransfers.hpp.html
#include "detail/TransportTree.hpp"
#include <cmath>
#include <utility>

namespace eez::daily {
struct WalkingSubwayTransfers {
    using Point=std::pair<int,int>;
    static long double time(Point start,Point goal,const std::vector<std::vector<Point>>& lines,
                            long double walk,long double train){
        using transport_detail::check;
        check(walk>0 && train>0 && std::isfinite(walk) && std::isfinite(train));
        std::vector<Point> p{start,goal};std::vector<std::vector<int>> express(2);
        for(const auto& line:lines){int previous=-1;for(auto x:line){
            int v=transport_detail::size(p.size());p.push_back(x);express.emplace_back();
            if(previous>=0){express[v].push_back(previous);express[previous].push_back(v);}previous=v;
        }}
        int n=transport_detail::size(p.size());
        using F=long double;std::vector<F> d(n,std::numeric_limits<F>::infinity());d[0]=0;
        std::vector<bool> done(n);
        auto dist=[&](int u,int v){return std::hypot(static_cast<F>(p[u].first)-p[v].first,static_cast<F>(p[u].second)-p[v].second);};
        for(int step=0;step<n;++step){
            int v=-1;for(int j=0;j<n;++j)if(!done[j]&&(v<0||d[j]<d[v]))v=j;
            if(v==1)break;
            done[v]=true;
            for(int j=0;j<n;++j) if(!done[j])d[j]=std::min(d[j],d[v]+dist(v,j)/walk);
            for(int j:express[v])d[j]=std::min(d[j],d[v]+dist(v,j)/train);
        }
        return d[1];
    }
};
} // namespace eez::daily
