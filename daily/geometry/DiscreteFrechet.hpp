#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/DiscreteFrechet.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/DiscreteFrechet.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct DiscreteFrechetResult {
    std::int64_t distance_squared;
    std::vector<std::pair<std::size_t,std::size_t>> correspondence;
};

inline std::optional<DiscreteFrechetResult> discrete_frechet(
    std::span<const IntPoint> a,std::span<const IntPoint> b,bool reconstruct=true) {
    const auto n=a.size(),m=b.size();
    if(!n||!m){
        if(n||m)return std::nullopt;
        return DiscreteFrechetResult{0,{}};
    }
    constexpr auto inf=std::numeric_limits<std::int64_t>::max();
    std::vector<std::int64_t> row(m,inf),next(m,inf);
    std::vector<std::uint8_t> parent;
    if(reconstruct){
        if(n>parent.max_size()/m)throw std::length_error("Fréchet correspondence too large");
        parent.resize(n*m);
    }
    for(std::size_t i=0;i<n;++i){
        for(std::size_t j=0;j<m;++j){
            std::int64_t best=inf;
            std::uint8_t which=0;
            if(i&&j){best=row[j-1];which=1;}
            if(i&&row[j]<best){best=row[j];which=2;}
            if(j&&next[j-1]<best){best=next[j-1];which=3;}
            if(!i&&!j)best=0;
            next[j]=std::max(best,squared_distance(a[i],b[j]));
            if(reconstruct)parent[i*m+j]=which;
        }
        row.swap(next);
    }
    DiscreteFrechetResult out{row.back(),{}};
    if(reconstruct){
        auto i=n-1,j=m-1;
        for(;;){
            out.correspondence.emplace_back(i,j);
            auto k=parent[i*m+j];
            if(!k)break;
            if(k==1||k==2)--i;
            if(k==1||k==3)--j;
        }
        std::reverse(out.correspondence.begin(),out.correspondence.end());
    }
    return out;
}

} // namespace eez::daily
