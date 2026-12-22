#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/TriangulatedPolygonPath.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/TriangulatedPolygonPath.hpp.html
#include "../../daily/geometry/PolygonVisibilityPath.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Requires a non-overlapping triangulation of a simple hole-free polygon,
// using only its boundary vertices in cyclic order (no added vertices).
class TriangulatedPolygonPath {
public:
    using Point=eez::daily::IntPoint;
    using Triangle=std::array<std::size_t,3>;
    using Path=eez::daily::PolygonVisibilityPath;
private:
    using Id=std::size_t;
    static constexpr Id none=std::numeric_limits<Id>::max();
    struct Portal { Id left=0,right=0; };
    struct Neighbor { Id id=none; Portal gate; };
    struct Face { Id parent=none,depth=0; Portal upward; };
    struct Side { Id lo,hi,face; int slot; };
    std::vector<Point> polygon_;
    std::vector<Triangle> triangles_; // normalized CCW
    std::vector<Face> dual_;

    static void check_point(Point x) {
        constexpr std::int64_t cap=1000000000;
        if (x.x<-cap || x.x>cap || x.y<-cap || x.y>cap)
            throw std::out_of_range("funnel coordinate exceeds absolute 10^9");
    }
    bool contains(Id f,Point x) const {
        const auto& t=triangles_[f];
        for (int j=0;j<3;++j)
            if(eez::daily::cross(polygon_[t[j]],polygon_[t[(j+1)%3]],x)<0) return false;
        return true;
    }
    std::vector<Portal> route(Id a,Id b) const {
        std::vector<Portal> p,q;
        while(a!=b) {
            if(dual_[a].depth>=dual_[b].depth) {
                p.push_back(dual_[a].upward);a=dual_[a].parent;
            } else {
                const auto edge=dual_[b].upward;
                q.push_back({edge.right,edge.left});b=dual_[b].parent;
            }
        }
        p.insert(p.end(),q.rbegin(),q.rend());return p;
    }
    static Path result(std::vector<Point> points) {
        long double length=0;
        for(Id i=1;i<points.size();++i)
            length+=std::hypot(static_cast<long double>(points[i].x-points[i-1].x),
                               static_cast<long double>(points[i].y-points[i-1].y));
        return {length,std::move(points)};
    }
    Path solve(Point s,Point t,Id a,Id b) const {
        if(s==t) return {0,{s}};
        const auto portals=route(a,b);
        auto first=portals.begin();
        while(first!=portals.end() &&
              eez::daily::on_segment(polygon_[first->left],polygon_[first->right],s)) ++first;
        if(first==portals.end()) return result({s,t});

        // The deque is both convex walls, sharing a single apex. Every portal
        // after the first changes only one wall, since the two portals bound a triangle.
        std::deque<Point> walls{s};
        Id apex=0;
        std::vector<Point> points;
        const auto append=[&](Point x) {
            if(points.empty() || points.back()!=x) points.push_back(x);
        };
        const auto extend=[&](bool left,Point x) {
            const auto at=[&](Id i){return walls[left?i:walls.size()-1-i];};
            const auto end_is_apex=[&](){return apex==(left?0:walls.size()-1);};
            if(at(0)==x) return;
            while(walls.size()>=2) {
                const int turn=eez::daily::orientation(at(0),at(1),x)*(left?1:-1);
                if(end_is_apex()) {
                    if(turn>=0) break;
                    append(at(0)); // apex moves across onto the opposite wall
                    apex=left?1:walls.size()-2;
                } else if(turn<0) break;
                if(left) {walls.pop_front();--apex;}
                else walls.pop_back();
            }
            if(left) {walls.push_front(x);++apex;}
            else walls.push_back(x);
        };
        extend(true,polygon_[first->left]);extend(false,polygon_[first->right]);
        for(auto it=first+1;it!=portals.end();++it) {
            if(it->left==(it-1)->left) extend(false,polygon_[it->right]);
            else extend(true,polygon_[it->left]);
        }
        extend(true,t);
        for(Id i=apex+1;i>0;) append(walls[--i]);
        return result(std::move(points));
    }

public:
    TriangulatedPolygonPath(std::span<const Point> polygon,std::span<const Triangle> triangles) {
        const Id n=polygon.size(),m=triangles.size();
        if(n<3 || m!=n-2) throw std::invalid_argument("expected N-2 triangulation faces");
        for(Point p:polygon) check_point(p);
        {
            auto points=std::vector<Point>(polygon.begin(),polygon.end());
            std::sort(points.begin(),points.end());
            if(std::adjacent_find(points.begin(),points.end())!=points.end())
                throw std::invalid_argument("repeated polygon vertex");
        }
        polygon_.assign(polygon.begin(),polygon.end());
        triangles_.assign(triangles.begin(),triangles.end());dual_.resize(m);
        std::vector<Side> sides;
        if(m>sides.max_size()/3) throw std::length_error("too many triangulation faces");
        sides.reserve(3*m);
        for(Id i=0;i<m;++i) {
            auto& t=triangles_[i];
            for(Id v:t) if(v>=n) throw std::out_of_range("triangle vertex id");
            int sign=eez::daily::orientation(polygon_[t[0]],polygon_[t[1]],polygon_[t[2]]);
            if(!sign) throw std::invalid_argument("degenerate triangle");
            if(sign<0) std::swap(t[1],t[2]);
            for(int j=0;j<3;++j) {
                const Id a=t[j],b=t[(j+1)%3];
                sides.push_back({std::min(a,b),std::max(a,b),i,j});
            }
        }
        std::sort(sides.begin(),sides.end(),[](const Side& a,const Side& b) {
            return a.lo!=b.lo?a.lo<b.lo:a.hi<b.hi;
        });
        std::vector<std::array<Neighbor,3>> adj(m);
        Id boundary_count=0;
        for(Id i=0,j;i<sides.size();i=j) {
            const auto [lo,hi,a,k]=sides[i];
            for(j=i+1;j<sides.size() && sides[j].lo==lo && sides[j].hi==hi;++j) {}
            if(hi-lo==1 || (lo==0 && hi==n-1)) {
                if(j-i!=1) throw std::invalid_argument("invalid triangulation boundary incidence");
                ++boundary_count;continue;
            }
            if(j-i!=2) throw std::invalid_argument("invalid triangulation diagonal incidence");
            const Id b=sides[i+1].face;const int l=sides[i+1].slot;
            const Id u=triangles_[a][k],v=triangles_[a][(k+1)%3];
            if(triangles_[b][l]!=v) throw std::invalid_argument("triangles share the same edge direction");
            adj[a][k]={b,{v,u}};adj[b][l]={a,{u,v}};
        }
        if(boundary_count!=n) throw std::invalid_argument("missing polygon boundary edges");
        dual_[0].parent=0;
        std::vector<Id> queue{0};
        for(Id i=0;i<queue.size();++i) {
            const Id a=queue[i];
            for(auto [b,gate]:adj[a]) if(b!=none && dual_[b].parent==none) {
                dual_[b]={a,dual_[a].depth+1,{gate.right,gate.left}};queue.push_back(b);
            }
        }
        // Given N-2 faces and N singly used edges, there are exactly N-3
        // diagonals. With connectivity this also certifies the dual is a tree.
        if(queue.size()!=m) throw std::invalid_argument("disconnected triangulation dual");
    }

    std::optional<Id> locate_triangle(Point p) const {
        check_point(p);
        for(Id f=0;f<triangles_.size();++f) if(contains(f,p)) return f;
        return std::nullopt;
    }
    std::optional<Path> shortest_path(Point s,Point t) const {
        const auto a=locate_triangle(s),b=locate_triangle(t);
        if(!a || !b) return std::nullopt;
        return solve(s,t,*a,*b);
    }
    Path shortest_path(Point s,Point t,Id source_triangle,Id target_triangle) const {
        check_point(s);check_point(t);
        if(source_triangle>=triangles_.size() || target_triangle>=triangles_.size())
            throw std::out_of_range("funnel query triangle id");
        if(!contains(source_triangle,s) || !contains(target_triangle,t))
            throw std::invalid_argument("point outside supplied triangle");
        return solve(s,t,source_triangle,target_triangle);
    }
};

} // namespace eez::fast
