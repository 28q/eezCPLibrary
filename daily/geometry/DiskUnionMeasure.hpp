#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/DiskUnionMeasure.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/DiskUnionMeasure.hpp.html
#include "CircleIntersection.hpp"
#include "../data-structure/UnionFind.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numbers>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct DiskUnionMeasure {long double area,perimeter;};

inline DiskUnionMeasure disk_union_measure(std::span<const Circle> circles){
    constexpr auto pi=std::numbers::pi_v<long double>;
    constexpr auto full=2*pi;
    std::vector<Circle> d;
    for(auto c:circles){
        if(!(std::abs(c.center.x)<=1e12L&&std::abs(c.center.y)<=1e12L&&
             0<=c.radius&&c.radius<=1e12L))
            throw std::invalid_argument("invalid disk");
        if(c.radius>0)d.push_back(c);
    }
    if(d.size()>std::size_t(std::numeric_limits<std::int32_t>::max()))
        throw std::length_error("too many disks");
    UnionFind uf(static_cast<std::uint32_t>(d.size()));
    for(std::size_t i=0;i<d.size();++i)for(std::size_t j=0;j<i;++j){
        if(std::hypot(d[i].center.x-d[j].center.x,d[i].center.y-d[j].center.y)
                <d[i].radius+d[j].radius)uf.merge(i,j);
    }
    long double area=0,area_error=0,perimeter=0,length_error=0;
    const auto add=[](long double increment,long double& sum,long double& error){
        auto a=increment-error,b=sum+a;
        error=(b-sum)-a;sum=b;
    };
    std::vector<std::pair<long double,long double>> covered;
    for(std::size_t i=0;i<d.size();++i){
        const auto a=d[i];
        const auto r=a.radius;
        const auto origin=d[uf.leader(i)].center;
        bool hidden=false;
        covered.clear();
        for(std::size_t j=0;j<d.size();++j)if(j!=i){
            const auto b=d[j];
            auto dx=b.center.x-a.center.x,dy=b.center.y-a.center.y;
            auto s=b.radius,len=std::hypot(dx,dy);
            if((r<s&&len<=s-r)||(r==s&&len==0&&j<i)){hidden=true;break;}
            if(len==0||len>=r+s||len<=std::abs(r-s))continue;
            const auto cos_theta=len>=r
                ? ((r/len)+((len-s)/r)*(1+s/len))/2
                : (((r-s)/len)*((r+s)/r)+len/r)/2;
            auto mid=std::atan2(dy,dx), half=std::acos(std::clamp(cos_theta,-1.L,1.L));
            auto l=mid-half,h=mid+half;
            if(l<0){l+=full;h+=full;}
            if(l>=full){l-=full;h-=full;}
            if(h>full){covered.emplace_back(l,full);covered.emplace_back(0,h-full);}
            else covered.emplace_back(l,h);
        }
        if(hidden)continue;
        const auto add_arc=[&](long double l,long double h){
            if(l>=h)return;
            auto delta=h-l,mid=(l+h)/2;
            auto term=r*r*delta;
            if(delta!=full)
                term+=2*r*std::sin(delta/2)*
                    ((a.center.x-origin.x)*std::cos(mid)+(a.center.y-origin.y)*std::sin(mid));
            add(term/2,area,area_error);add(r*delta,perimeter,length_error);
        };
        std::sort(covered.begin(),covered.end());
        long double end=0;
        for(auto [l,h]:covered){add_arc(end,l);end=std::max(end,h);}
        add_arc(end,full);
    }
    return {std::max(0.L,area),perimeter};
}

} // namespace eez::daily
