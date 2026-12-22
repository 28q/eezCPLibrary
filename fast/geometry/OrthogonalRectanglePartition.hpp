// https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalRectanglePartition.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/OrthogonalRectanglePartition.hpp
#pragma once
#include "OrthogonalSegmentMatching.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::fast {

// Minimum-cardinality rectangular partition of a simple hole-free
// orthogonal polygon. Coordinates are compared without subtraction.
struct OrthogonalRectanglePartition {
    using I64=std::int64_t;
    struct Point {
        I64 x,y;
        bool operator==(const Point&) const = default;
        bool operator<(const Point& a) const {return std::tie(x,y)<std::tie(a.x,a.y);}
    };
    struct Rectangle { I64 l,b,r,t; bool operator==(const Rectangle&) const = default; };
    struct Options {
        std::uint64_t max_direct_ray_pairs=16'384;
        OrthogonalSegmentMatching::Options matching{};
    };

private:
    using H=OrthogonalSegmentMatching::Horizontal;
    using V=OrthogonalSegmentMatching::Vertical;
    struct Segment { Point a,b; };
    struct Ray { I64 start,y; bool positive; };
    using Event=std::tuple<I64,int,int>;

    static int dir(Point a,Point b) {
        if(a==b || (a.x!=b.x && a.y!=b.y))throw std::invalid_argument("non-orthogonal or zero polygon edge");
        if(a.x==b.x)return a.y<b.y?1:3;
        return a.x<b.x?0:2;
    }
    static std::vector<Point> normalize(std::span<const Point> p){
        int n=int(p.size());std::vector<Point> out;out.reserve(p.size());
        if(n<4)throw std::invalid_argument("too few orthogonal polygon vertices");
        for(int i=0;i<n;++i){
            const int a=dir(p[(i+n-1)%n],p[i]),b=dir(p[i],p[(i+1)%n]);
            if((a+2)%4==b)throw std::invalid_argument("orthogonal polygon backtracks");
            if(a!=b)out.push_back(p[i]);
        }
        n=int(out.size());
        if(n<4)throw std::invalid_argument("degenerate orthogonal polygon");
        int k=int(std::min_element(out.begin(),out.end())-out.begin());
        int turn=(dir(out[k],out[(k+1)%n])-dir(out[(k+n-1)%n],out[k])+4)%4;
        if(turn==3)std::reverse(out.begin(),out.end());
        else if(turn!=1)throw std::invalid_argument("invalid extreme polygon vertex");
        return out;
    }
    static void validate_simple(const std::vector<Point>& p) {
        const int n=int(p.size());
        std::vector<Event> events;events.reserve(2*p.size());
        std::vector<std::tuple<I64,I64,I64>> horizontal,vertical;
        for(int i=0;i<n;++i){
            Point a=p[i],b=p[(i+1)%n];
            if(a.x==b.x){
                const auto [lo,hi]=std::minmax(a.y,b.y);
                vertical.emplace_back(a.x,lo,hi);events.emplace_back(a.x,1,i);
            }else{
                const auto [lo,hi]=std::minmax(a.x,b.x);
                horizontal.emplace_back(a.y,lo,hi);
                events.emplace_back(lo,0,i);events.emplace_back(hi,2,i);
            }
        }
        auto check=[](auto& bands){
            std::sort(bands.begin(),bands.end());
            for(std::size_t i=1;i<bands.size();++i)
                if(std::get<0>(bands[i-1])==std::get<0>(bands[i]) &&
                   std::get<2>(bands[i-1])>=std::get<1>(bands[i]))
                    throw std::invalid_argument("orthogonal polygon has touching collinear edges");
        };
        check(horizontal);check(vertical);
        std::sort(events.begin(),events.end());
        std::set<std::pair<I64,int>> active;
        for(auto [x,type,i]:events){
            if(type==0)active.emplace(p[i].y,i);
            else if(type==2)active.erase({p[i].y,i});
            else{
                const auto [lo,hi]=std::minmax(p[i].y,p[(i+1)%n].y);
                const int before=(i+n-1)%n,after=(i+1)%n;
                for(auto it=active.lower_bound({lo,-1});it!=active.end() && it->first<=hi;++it)
                    if(it->second!=before && it->second!=after)
                        throw std::invalid_argument("orthogonal polygon intersects itself");
            }
        }
    }
    static std::vector<I64> shoot(const std::vector<V>& blockers,const std::vector<Ray>& rays,
                                  std::uint64_t direct_limit){
        std::vector<I64> out(rays.size());
        if(rays.empty())return out;
        if(blockers.size()<=direct_limit/rays.size()){
            for(std::size_t i=0;i<rays.size();++i){
                const auto q=rays[i];std::optional<I64> best;
                for(auto v:blockers)if(v.b<=q.y && q.y<=v.t){
                    if(q.positive && q.start<v.x && (!best || v.x<*best))best=v.x;
                    if(!q.positive && q.start>v.x && (!best || v.x>*best))best=v.x;
                }
                if(!best)throw std::logic_error("inward ray did not hit the boundary");
                out[i]=*best;
            }
            return out;
        }
        std::vector<Event> events;events.reserve(2*blockers.size()+rays.size());
        for(int j=0;j<int(blockers.size());++j){
            events.emplace_back(blockers[j].b,0,j);events.emplace_back(blockers[j].t,2,j);
        }
        for(int i=0;i<int(rays.size());++i)events.emplace_back(rays[i].y,1,i);
        std::sort(events.begin(),events.end());
        std::map<I64,int> active;
        for(auto [y,type,i]:events){
            if(type==0){++active[blockers[i].x];}
            else if(type==2){
                auto it=active.find(blockers[i].x);
                if(--it->second==0)active.erase(it);
            }else{
                const auto q=rays[i];
                auto it=q.positive?active.upper_bound(q.start):active.lower_bound(q.start);
                if(!q.positive && it!=active.begin())--it;
                else if(!q.positive || it==active.end())
                    throw std::logic_error("inward ray did not hit the boundary");
                out[i]=it->first;
            }
        }
        return out;
    }
    static std::vector<Rectangle> faces(const std::vector<Segment>& segments) {
        std::vector<Point> pts;pts.reserve(2*segments.size());
        for(auto e:segments){pts.push_back(e.a);pts.push_back(e.b);}
        std::sort(pts.begin(),pts.end());pts.erase(std::unique(pts.begin(),pts.end()),pts.end());
        int n=int(pts.size());
        std::vector<int> xs(n),ys(n);
        std::iota(xs.begin(),xs.end(),0);ys=xs;
        std::sort(ys.begin(),ys.end(),[&](int i,int j){
            return std::tie(pts[i].y,pts[i].x)<std::tie(pts[j].y,pts[j].x);
        });
        std::vector<std::array<int,4>> adj(n,{-1,-1,-1,-1});
        for(auto [a,b]:segments){
            if(a==b || (a.x!=b.x && a.y!=b.y))throw std::logic_error("invalid polygon cut");
            if(b<a)std::swap(a,b);
            bool vertical=a.x==b.x;
            const auto& order=vertical?xs:ys;
            auto less=[&](Point p,Point q){return vertical?p<q:std::tie(p.y,p.x)<std::tie(q.y,q.x);};
            auto first=std::lower_bound(order.begin(),order.end(),a,[&](int i,Point q){return less(pts[i],q);});
            auto last=std::upper_bound(order.begin(),order.end(),b,[&](Point q,int i){return less(q,pts[i]);});
            if(last-first<2 || !(pts[*first]==a) || !(pts[*(last-1)]==b))
                throw std::logic_error("polygon cut endpoints absent from face graph");
            const int direction=vertical?1:0;
            for(auto it=first+1;it!=last;++it){
                int u=*(it-1),v=*it;
                if((adj[u][direction]>=0 && adj[u][direction]!=v) ||
                   (adj[v][direction+2]>=0 && adj[v][direction+2]!=u))
                    throw std::logic_error("invalid adjacency in polygon partition");
                adj[u][direction]=v;adj[v][direction+2]=u;
            }
        }
        int outside=0;
        std::vector<std::array<bool,4>> visited(n);
        std::vector<Rectangle> out;
        for(int s=0;s<n;++s)for(int t=0;t<4;++t)if(adj[s][t]>=0 && !visited[s][t]){
            int u=s,d=t;std::int64_t turns=0,corners=0;
            Rectangle box{pts[s].x,pts[s].y,pts[s].x,pts[s].y};
            do{
                if(visited[u][d])throw std::logic_error("polygon face walk repeats a half-edge");
                visited[u][d]=true;
                const int v=adj[u][d];
                auto [x,y]=pts[v];
                box.l=std::min(box.l,x);box.r=std::max(box.r,x);
                box.b=std::min(box.b,y);box.t=std::max(box.t,y);
                int next=(d+2)%4;do{next=(next+3)%4;}while(adj[v][next]<0);
                int angle=(next-d+4)%4;
                if(angle==2)throw std::logic_error("dangling polygon cut");
                if(angle){++corners;turns+=angle==1?1:-1;}
                u=v;d=next;
            }while(u!=s || d!=t);
            if(turns==-4)++outside;
            else {
                if(turns!=4 || corners!=4 || box.l==box.r || box.b==box.t)
                    throw std::logic_error("nonrectangular interior face");
                out.push_back(box);
            }
        }
        if(outside!=1)throw std::logic_error("polygon partition does not have one exterior face");
        std::sort(out.begin(),out.end(),[](Rectangle a,Rectangle b){
            return std::tie(a.l,a.b,a.r,a.t)<std::tie(b.l,b.b,b.r,b.t);
        });
        return out;
    }

public:
    static std::vector<Rectangle> solve(std::span<const Point> polygon,Options opt) {
        if(polygon.size()>=std::size_t(std::numeric_limits<int>::max()/8))
            throw std::length_error("orthogonal polygon has too many vertices");
        const auto p=normalize(polygon);
        validate_simple(p);
        const int n=int(p.size());
        std::vector<Point> reflex;std::vector<Ray> horizontal,vertical;
        std::vector<V> ver,hor;
        std::vector<Segment> arranged;arranged.reserve(2*p.size());
        for(int i=0;i<n;++i){
            const Point a=p[(i+n-1)%n],b=p[i],c=p[(i+1)%n];
            arranged.push_back({b,c});
            if(b.x==c.x)ver.push_back({b.x,std::min(b.y,c.y),std::max(b.y,c.y)});
            else hor.push_back({b.y,std::min(b.x,c.x),std::max(b.x,c.x)});
            if((dir(b,c)-dir(a,b)+4)%4==3){
                reflex.push_back(b);
                const Point h=a.y==b.y?a:c,v=a.x==b.x?a:c;
                horizontal.push_back({b.x,b.y,h.x<b.x});
                vertical.push_back({b.y,b.x,v.y<b.y});
            }
        }
        if(reflex.empty()){
            auto [min_x,max_x]=std::minmax_element(p.begin(),p.end(),[](Point a,Point b){return a.x<b.x;});
            auto [min_y,max_y]=std::minmax_element(p.begin(),p.end(),[](Point a,Point b){return a.y<b.y;});
            return {{min_x->x,min_y->y,max_x->x,max_y->y}};
        }
        const auto x=shoot(ver,horizontal,opt.max_direct_ray_pairs),y=shoot(hor,vertical,opt.max_direct_ray_pairs);
        std::map<Point,int> ids;
        for(int i=0;i<int(reflex.size());++i)ids.emplace(reflex[i],i);
        std::vector<H> cand_h;
        std::vector<V> cand_v;
        std::vector<std::pair<int,int>> ends_h,ends_v;
        for(int i=0;i<int(reflex.size());++i){
            Point a=reflex[i];
            auto b=ids.find({x[i],a.y});
            if(b!=ids.end() && b->second>i && x[b->second]==a.x){
                ends_h.emplace_back(i,b->second);
                cand_h.push_back({std::min(a.x,x[i]),std::max(a.x,x[i]),a.y});
            }
            b=ids.find({a.x,y[i]});
            if(b!=ids.end() && b->second>i && y[b->second]==a.y){
                ends_v.emplace_back(i,b->second);
                cand_v.push_back({a.x,std::min(a.y,y[i]),std::max(a.y,y[i])});
            }
        }
        auto cover=OrthogonalSegmentMatching::solve(cand_h,cand_v,opt.matching);
        std::vector<bool> skip_h(cand_h.size()),skip_v(cand_v.size()),used(reflex.size());
        for(int u:cover.horizontal_cover)skip_h[u]=true;
        for(int v:cover.vertical_cover)skip_v[v]=true;
        int chords=0;
        auto use=[&](std::pair<int,int> e){
            auto [a,b]=e;
            if(used[a] || used[b])throw std::logic_error("chosen chords share an endpoint");
            used[a]=used[b]=true;++chords;arranged.push_back({reflex[a],reflex[b]});
        };
        for(std::size_t i=0;i<cand_h.size();++i)if(!skip_h[i])use(ends_h[i]);
        for(std::size_t i=0;i<cand_v.size();++i)if(!skip_v[i]){use(ends_v[i]);ver.push_back(cand_v[i]);}
        std::vector<Ray> rest;
        for(std::size_t i=0;i<reflex.size();++i)if(!used[i])rest.push_back(horizontal[i]);
        auto end=shoot(ver,rest,opt.max_direct_ray_pairs);
        for(std::size_t i=0;i<rest.size();++i)arranged.push_back({{rest[i].start,rest[i].y},{end[i],rest[i].y}});
        auto out=faces(arranged);
        if(out.size()!=reflex.size()+1-chords)throw std::logic_error("incorrect number of rectangle faces");
        return out;
    }
    static std::vector<Rectangle> solve(std::span<const Point> polygon){
        return solve(polygon,Options{});
    }
};
} // namespace eez::fast
