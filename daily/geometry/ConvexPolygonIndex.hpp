#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexPolygonIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexPolygonIndex.hpp.html

#include <algorithm>
#include <compare>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class ConvexPolygonIndex {
public:
    using Coord=std::int64_t;
    static constexpr Coord coordinate_limit=Coord(1)<<60;
    struct Point { Coord x,y; auto operator<=>(const Point&) const=default; };
    struct Face { int first,last; }; // equal IDs indicate a single vertex
    enum class Location { outside,boundary,inside };

private:
    using Wide=__int128_t;
    struct Vector { Wide x,y; };
    std::vector<Point> hull;
    int rotation=0;

    static Vector diff(Point a,Point b) {
        return {Wide(a.x)-b.x,Wide(a.y)-b.y};
    }
    static Wide cross(Vector a,Vector b) { return a.x*b.y-a.y*b.x; }
    static Wide turn(Point a,Point b,Point p) { return cross(diff(b,a),diff(p,a)); }
    static Wide dot(Point a,Point d) { return Wide(a.x)*d.x+Wide(a.y)*d.y; }
    static bool on_segment(Point a,Point b,Point p) {
        return !turn(a,b,p) && std::min(a.x,b.x)<=p.x && p.x<=std::max(a.x,b.x)
                            && std::min(a.y,b.y)<=p.y && p.y<=std::max(a.y,b.y);
    }
    static bool half(Vector a) { return a.y<0 || (a.y==0 && a.x<0); }
    static bool angle_less(Vector a,Vector b) {
        if(half(a)!=half(b)) return half(a)<half(b);
        return cross(a,b)>0;
    }
    int next(int i) const { return i+1==int(hull.size())?0:i+1; }
    Vector normal(int i) const {
        auto d=diff(hull[next(i)],hull[i]);
        return {d.y,-d.x};
    }
    int edge_at(int i) const {
        int tail=int(hull.size())-rotation;
        return i<tail?rotation+i:i-tail;
    }

public:
    explicit ConvexPolygonIndex(std::vector<Point> points) {
        if(points.size()>=std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many hull points");
        for(auto [x,y]:points)
            if(x < -coordinate_limit || x > coordinate_limit ||
               y < -coordinate_limit || y > coordinate_limit)
                throw std::out_of_range("hull coordinate");
        std::sort(points.begin(),points.end());
        points.erase(std::unique(points.begin(),points.end()),points.end());
        if(points.size()<=1) { hull.assign(points.begin(),points.end()); return; }
        auto append=[&](Point p,std::size_t floor) {
            while(hull.size()>floor && turn(hull[hull.size()-2],hull.back(),p)<=0)
                hull.pop_back();
            hull.push_back(p);
        };
        for(Point p:points) append(p,1);
        auto split=hull.size();
        for(std::size_t i=points.size()-1;i-- > 0;) append(points[i],split);
        hull.pop_back();
        std::vector<Point>(hull).swap(hull);
        if(hull.size()>=3)
            for(int i=1;i<int(hull.size());++i)
                if(angle_less(normal(i),normal(rotation))) rotation=i;
    }

    std::span<const Point> vertices() const { return hull; }

    Location locate(Point p) const {
        const int n=int(hull.size());
        if(!n) return Location::outside;
        if(n==1) return p==hull[0]?Location::boundary:Location::outside;
        if(n==2) return on_segment(hull[0],hull[1],p)?Location::boundary:Location::outside;
        const Point o=hull[0];
        const Wide a=turn(o,hull[1],p),b=turn(o,hull[n-1],p);
        if(a<0 || b>0) return Location::outside;
        if(!a) return on_segment(o,hull[1],p)?Location::boundary:Location::outside;
        if(!b) return on_segment(o,hull[n-1],p)?Location::boundary:Location::outside;
        int l=1,r=n-1;
        while(r-l>1) {
            int m=l+(r-l)/2;
            if(turn(o,hull[m],p)>=0) l=m;
            else r=m;
        }
        auto w=turn(hull[l],hull[r],p);
        return w<0?Location::outside:w==0?Location::boundary:Location::inside;
    }

    std::optional<Face> support(Point direction) const {
        const int n=int(hull.size());
        if(!n) return std::nullopt;
        if(n==1 || (!direction.x && !direction.y)) return Face{0,0};
        if(n==2) {
            auto a=dot(hull[0],direction),b=dot(hull[1],direction);
            return a>b?Face{0,0}:a<b?Face{1,1}:Face{0,1};
        }
        Vector d{direction.x,direction.y};
        int l=0,r=n;
        while(l<r) {
            int m=l+(r-l)/2;
            if(angle_less(normal(edge_at(m)),d)) l=m+1;
            else r=m;
        }
        int i=edge_at(l==n?0:l);
        if(l!=n && !angle_less(d,normal(i))) return Face{i,next(i)};
        return Face{i,i};
    }
};

} // namespace eez::daily
