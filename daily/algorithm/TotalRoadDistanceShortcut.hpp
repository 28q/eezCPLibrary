#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TotalRoadDistanceShortcut.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TotalRoadDistanceShortcut.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <cmath>
#include <utility>

namespace eez::daily {
struct TotalRoadDistanceShortcut {
    using Point=std::pair<int,int>;struct Result{int u,v;long double saving,length;};
    static std::optional<Result> choose(const std::vector<Point>& p,const std::vector<std::pair<int,int>>& roads,
                                        long double minimum_saving=1,long double eps=1e-12L){
        using transport_detail::check;check(std::isfinite(minimum_saving)&&minimum_saving>=0&&std::isfinite(eps)&&eps>=0);
        int n=transport_detail::size(p.size());using F=long double;
        std::vector<std::vector<F>> d(n,std::vector<F>(n,std::numeric_limits<F>::infinity()));
        std::vector<std::vector<bool>> adj(n,std::vector<bool>(n));
        auto length=[&](int u,int v){return std::hypot(static_cast<F>(p[u].first)-p[v].first,static_cast<F>(p[u].second)-p[v].second);};
        for(int i=0;i<n;++i)d[i][i]=0;
        for(auto [u,v]:roads){check(u>=0&&v>=0&&u<n&&v<n);d[u][v]=d[v][u]=length(u,v);adj[u][v]=adj[v][u]=true;}
        for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
        if(n)for(F x:d[0])check(std::isfinite(x));
        std::optional<Result> best;
        for(int u=0;u<n;++u)for(int v=u+1;v<n;++v)if(!adj[u][v]){
            F l=length(u,v),save=0;
            for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){
                F via=l+std::min(d[i][u]+d[v][j],d[i][v]+d[u][j]);save+=std::max(F(0),d[i][j]-via);
            }
            if(save>minimum_saving+eps && (!best || save>best->saving+eps ||
               (std::abs(save-best->saving)<=eps && l+eps<best->length)))best=Result{u,v,save,l};
        }
        return best;
    }
};
} // namespace eez::daily
