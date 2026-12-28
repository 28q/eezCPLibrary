#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactLengthRoadOpeningThresholds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactLengthRoadOpeningThresholds.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct ExactLengthRoadOpeningThresholds {
    static std::vector<int> first(int n,const std::vector<std::pair<int,int>>& arcs,int s,std::uint64_t len){
        using transport_detail::check;check(s>=0&&s<n);int m=transport_detail::size(arcs.size());check(m<std::numeric_limits<int>::max());int inf=m+1;
        using Matrix=std::vector<std::vector<int>>;Matrix a(n,std::vector<int>(n,inf));std::vector<int> v(n,inf);v[s]=0;
        for(int i=0;i<m;++i){auto[u,w]=arcs[i];check(u>=0&&u<n&&w>=0&&w<n);a[u][w]=std::min(a[u][w],i+1);}
        while(len){if(len&1){std::vector<int> next(n,inf);for(int i=0;i<n;++i)for(int j=0;j<n;++j)next[j]=std::min(next[j],std::max(v[i],a[i][j]));v.swap(next);}
            len>>=1;if(!len)break;Matrix b(n,std::vector<int>(n,inf));for(int i=0;i<n;++i)for(int k=0;k<n;++k)if(a[i][k]!=inf)
                for(int j=0;j<n;++j)b[i][j]=std::min(b[i][j],std::max(a[i][k],a[k][j]));
            a.swap(b);}
        for(auto&x:v)if(x==inf)x=-1;
        return v;
    }
};
} // namespace eez::daily
