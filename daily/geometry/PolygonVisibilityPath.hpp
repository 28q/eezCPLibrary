#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonVisibilityPath.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonVisibilityPath.hpp.html
#include "SimplePolygon.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct PolygonVisibilityPath {
    long double length;
    std::vector<IntPoint> points;
};

// Closed simple polygon, including travel along its boundary.
inline std::optional<PolygonVisibilityPath> shortest_path_in_simple_polygon(
    std::span<const IntPoint> polygon,IntPoint start,IntPoint goal){
    auto n=polygon.size();
    if(n<3)throw std::invalid_argument("fewer than three polygon vertices");
    auto area=signed_area_twice(polygon);
    if(area==0)throw std::invalid_argument("zero visibility polygon area");
    if(polygon_location(polygon,start)==PolygonLocation::outside||
       polygon_location(polygon,goal)==PolygonLocation::outside)return std::nullopt;
    if(start==goal)return PolygonVisibilityPath{0,{start}};
    std::vector<IntPoint> p(polygon.begin(),polygon.end());
    if(area<0)std::reverse(p.begin(),p.end());
    for(std::size_t i=0;i<n;++i)
        if(p[i]==p[(i+1)%n])throw std::invalid_argument("zero visibility polygon edge");
    const auto insert=[&](IntPoint x){
        auto it=std::find(p.begin(),p.end(),x);
        if(it!=p.end())return static_cast<std::size_t>(it-p.begin());
        p.push_back(x);return p.size()-1;
    };
    const auto src=insert(start),dst=insert(goal);
    const auto wedge=[&](IntPoint prev,IntPoint v,IntPoint next,IntPoint x){
        const bool l=cross(prev,v,x)>=0,r=cross(v,next,x)>=0;
        return cross(prev,v,next)<0 ? (l||r) : (l&&r);
    };
    const auto visible=[&](IntPoint a,IntPoint b){
        for(std::size_t i=0;i<n;++i){
            auto u=p[i],v=p[(i+1)%n],w=p[(i+n-1)%n];
            if(segment_relation(a,b,u,v)==SegmentRelation::proper_cross)return false;
            if(on_segment(a,b,u)&&(!wedge(w,u,v,a)||!wedge(w,u,v,b)))return false;
            if(a!=u&&a!=v&&on_segment(u,v,a)&&cross(u,v,b)<0)return false;
            if(b!=u&&b!=v&&on_segment(u,v,b)&&cross(u,v,a)<0)return false;
        }
        return true;
    };
    const auto total=p.size();
    const auto infinity=std::numeric_limits<long double>::infinity();
    std::vector<long double> d(total,infinity);
    std::vector<std::size_t> prev(total,total);
    std::vector<bool> done(total);
    d[src]=0;
    for(std::size_t it=0;it<total;++it){
        auto u=total;
        for(std::size_t j=0;j<total;++j)if(!done[j]&&(u==total||d[j]<d[u]))u=j;
        if(u==total||d[u]==infinity||u==dst)break;
        done[u]=true;
        for(std::size_t v=0;v<total;++v)if(!done[v]){
            auto value=d[u]+std::hypot(static_cast<long double>(p[u].x-p[v].x),
                                      static_cast<long double>(p[u].y-p[v].y));
            if(value<d[v]&&visible(p[u],p[v])){d[v]=value;prev[v]=u;}
        }
    }
    if(d[dst]==infinity)return std::nullopt;
    PolygonVisibilityPath out{d[dst],{}};
    for(auto v=dst;v!=total;v=prev[v])out.points.push_back(p[v]);
    std::reverse(out.points.begin(),out.points.end());
    return out;
}

} // namespace eez::daily
