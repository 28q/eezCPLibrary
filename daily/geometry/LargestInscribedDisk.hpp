#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LargestInscribedDisk.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/LargestInscribedDisk.hpp.html
#include "PlanarProjection.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <queue>
#include <span>
#include <stdexcept>

namespace eez::daily::planar {

struct InscribedDiskEstimate {
    Point center;
    long double radius,upper_estimate;
    std::size_t evaluated_cells;
    bool converged;
};

inline InscribedDiskEstimate largest_inscribed_disk(std::span<const Point> polygon,
    long double radius_gap,std::size_t max_cells=100'000){
    if(polygon.size()<3||!std::isfinite(radius_gap)||radius_gap<=0||!max_cells)
        throw std::invalid_argument("invalid inscribed disk arguments");
    long double minx=1e12L,miny=1e12L,maxx=-1e12L,maxy=-1e12L;
    for(auto p:polygon){
        auto x=p.real(),y=p.imag();
        if(!(std::abs(x)<=1e12L&&std::abs(y)<=1e12L))throw std::invalid_argument("invalid polygon vertex");
        minx=std::min(minx,x);maxx=std::max(maxx,x);
        miny=std::min(miny,y);maxy=std::max(maxy,y);
    }
    if(minx==maxx||miny==maxy)throw std::invalid_argument("degenerate inscribed polygon");
    const auto signed_distance=[&](Point p){
        long double d=4e12L;bool inside=false;
        auto a=polygon.back();
        for(auto b:polygon){
            d=std::min(d,distance_segment(p,a,b));
            auto u=a,v=b;
            if(u.imag()>v.imag())std::swap(u,v);
            if(u.imag()<=p.imag()&&p.imag()<v.imag()&&cross(v-u,p-u)>0)inside=!inside;
            a=b;
        }
        return inside?d:-d;
    };
    struct Cell{long double l,r,b,t,upper;};
    std::priority_queue<Cell,std::vector<Cell>,decltype([](Cell a,Cell b){return a.upper<b.upper;})> q;
    InscribedDiskEstimate out{polygon.front(),0,0,0,false};
    const auto eval=[&](long double l,long double r,long double b,long double t){
        auto x=std::midpoint(l,r),y=std::midpoint(b,t);
        const Point p(x,y);
        const auto d=signed_distance(p);
        if(d>out.radius){out.radius=d;out.center=p;}
        // Distances to both edges protect the bound if midpoint rounds to one side.
        const auto dx=std::max(x-l,r-x),dy=std::max(y-b,t-y);
        ++out.evaluated_cells;
        q.push({l,r,b,t,d+std::hypot(dx,dy)});
    };
    eval(minx,maxx,miny,maxy);
    while(!q.empty()&&q.top().upper-out.radius>radius_gap&&max_cells-out.evaluated_cells>=2){
        auto top=q.top();
        auto [l,r,b,t,u]=top;
        (void)u;
        auto x=std::midpoint(l,r),y=std::midpoint(b,t);
        const bool can_x=l<x&&x<r,can_y=b<y&&y<t;
        if(!can_x&&!can_y)break;
        q.pop();
        if(can_x&&(!can_y||r-l>=t-b)){eval(l,x,b,t);eval(x,r,b,t);}
        else{eval(l,r,b,y);eval(l,r,y,t);}
    }
    out.upper_estimate=q.empty()?out.radius:std::max(out.radius,q.top().upper);
    out.converged=out.upper_estimate-out.radius<=radius_gap;
    return out;
}

} // namespace eez::daily::planar
