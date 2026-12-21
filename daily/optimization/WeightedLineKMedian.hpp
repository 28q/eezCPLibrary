#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedLineKMedian.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedLineKMedian.hpp.html
#include "../dp/DivideConquerDP.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct WeightedLinePoint { std::int64_t position,weight; };
struct WeightedLineKMedianResult {
    std::int64_t cost;
    std::vector<std::int64_t> centers;
    std::vector<std::size_t> cluster;
};

inline std::optional<WeightedLineKMedianResult> weighted_line_k_median(
    std::span<const WeightedLinePoint> points,std::size_t k) {
    using I=std::int64_t;
    constexpr I bound=1'000'000'000;
    if(points.empty()) return WeightedLineKMedianResult{0,{},{}};
    if(!k) return std::nullopt;
    if(points.size()>1'000'000)throw std::length_error("line k-median point count");
    struct Item {I x,w;std::size_t id;};
    std::vector<Item> a;
    I total=0;
    for(std::size_t i=0;i<points.size();++i){
        auto [x,w]=points[i];
        if(x<-bound || x>bound || w<0 || w>bound-total)
            throw std::out_of_range("line k-median data bound");
        total+=w;a.push_back({x,w,i});
    }
    std::sort(a.begin(),a.end(),[](auto x,auto y){return x.x==y.x?x.id<y.id:x.x<y.x;});
    const int n=static_cast<int>(a.size()),groups=static_cast<int>(std::min(k,a.size()));
    std::vector<I> w(n+1),p(n+1);
    for(int i=0;i<n;++i){w[i+1]=w[i]+a[i].w;p[i+1]=p[i]+a[i].x*a[i].w;}
    const auto median=[&](int l,int r){
        auto mass=w[r]-w[l];
        const auto target=w[l]+(mass+1)/2;
        return static_cast<int>(std::lower_bound(w.begin()+l+1,w.begin()+r+1,target)-w.begin())-1;
    };
    const auto cost=[&](int l,int r){
        auto q=median(l,r);
        auto x=a[q].x;
        return x*(w[q]-w[l])-(p[q]-p[l])+(p[r]-p[q+1])-x*(w[r]-w[q+1]);
    };
    if(groups==n){
        WeightedLineKMedianResult ans{0,{},std::vector<std::size_t>(n)};
        for(int i=0;i<n;++i){ans.centers.push_back(a[i].x);ans.cluster[a[i].id]=i;}
        return ans;
    }
    constexpr I inf=std::numeric_limits<I>::max();
    std::vector<I> old(n+1,inf),next(n+1,inf);
    std::vector<std::vector<int>> cut(groups,std::vector<int>(n+1));
    old[0]=0;
    for(int t=1;t<=groups;++t){
        const auto value=[&](int row,int col){
            int l=col+t-1,r=row+t;
            return l>=r||old[l]==inf?inf:old[l]+cost(l,r);
        };
        const int m=n-t+1;
        auto best=monotone_row_minima(m,m,value);
        for(int i=0;i<m;++i){cut[t-1][i+t]=best[i]+t-1;next[i+t]=value(i,best[i]);}
        old.swap(next);
    }
    WeightedLineKMedianResult ans{old[n],std::vector<I>(groups),std::vector<std::size_t>(n)};
    for(int t=groups,r=n;t--;){
        const int l=cut[t][r];
        ans.centers[t]=a[median(l,r)].x;
        for(int j=l;j<r;++j)ans.cluster[a[j].id]=t;
        r=l;
    }
    return ans;
}

} // namespace eez::daily
