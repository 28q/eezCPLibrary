#include "../daily/geometry/DiskUnionMeasure.hpp"
#include "../daily/geometry/PolygonVisibilityPath.hpp"
#include "../daily/geometry/SphereIntersections.hpp"
#include "../daily/geometry/SphericalPolygonMeasure.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>
#include <numbers>
#include <random>
#include <vector>

using namespace eez::daily;

static bool near(long double a,long double b,long double eps=1e-9L){
    return std::abs(a-b)<=eps*std::max({1.L,std::abs(a),std::abs(b)});
}
static constexpr auto pi=std::numbers::pi_v<long double>;

static void disks(std::mt19937& rng){
    for(int z=0;z<5800;++z){
        long double x=(rng()%361)/5.L,r=(1+rng()%64)/4.L,s=(1+rng()%64)/4.L;
        long double area=pi*(r*r+s*s),per=2*pi*(r+s);
        if(x<=std::abs(r-s)){area=pi*std::max(r,s)*std::max(r,s);per=2*pi*std::max(r,s);}
        else if(x<r+s){
            const auto a=std::acos((r*r+x*x-s*s)/(2*r*x)),b=std::acos((s*s+x*x-r*r)/(2*s*x));
            area-=r*r*(a-std::sin(2*a)/2)+s*s*(b-std::sin(2*b)/2);
            per-=2*(r*a+s*b);
        }
        const auto shift=1e6L;
        std::vector<Circle> c{{{shift,shift-1},r},{{shift+x,shift-1},s}};
        if(rng()%2)std::reverse(c.begin(),c.end());
        auto q=disk_union_measure(c);
        assert(near(q.area,area)&&near(q.perimeter,per));
    }
    const std::vector<Circle> c{{{-1e9L,0},3},{{1e9L,1e9L},4},{{0,-1e9L},1},{{0,-1e9L},1}};
    auto q=disk_union_measure(c);
    assert(near(q.area,26*pi)&&near(q.perimeter,16*pi));
    std::vector<Circle> chain;
    for(int k=0;k<200;++k)chain.push_back({{10000.L+k,0},0.75L});
    q=disk_union_measure(chain);
    auto a=std::acos(2.L/3),r=0.75L;
    assert(near(q.area,200*pi*r*r-199*r*r*(2*a-std::sin(2*a))));
    assert(near(q.perimeter,200*2*pi*r-199*4*r*a));
}

static void spheres(std::mt19937& rng){
    using namespace geo3d;
    using Kind=SphereIntersectionKind;
    for(int z=0;z<4900;++z){
        long double r=rng()%41,s=rng()%41,d=rng()%82;
        Sphere a{{17,-4,8},r},b{{17+d,-4,8},s};
        auto out=intersect_spheres(a,b);
        if(!d){
            assert(out.kind==(r!=s?Kind::none:r==0?Kind::point:Kind::coincident));
        }else if(d>r+s||d<std::abs(r-s)){
            assert(out.kind==Kind::none);
        }else if(d==r+s||d==std::abs(r-s)){
            assert(out.kind==Kind::point);
            assert(near(norm(out.center-a.center),r)&&near(norm(out.center-b.center),s));
        }else {
            assert(out.kind==Kind::circle&&near(norm(out.normal),1)&&out.radius>0);
            Vec q=out.center+Vec{0,out.radius,0};
            assert(near(norm(q-a.center),r)&&near(norm(q-b.center),s));
        }
        auto offset=static_cast<int>(rng()%101)-50;
        auto plane=intersect_sphere_plane(a,{{0,-4.L+offset,1},{0,19,0}});
        auto line=intersect_sphere_line(a,{{0,-4.L+offset,8},{3,0,0}});
        if(std::abs(offset)>r)assert(plane.kind==Kind::none&&line.kind==Kind::none);
        else if(std::abs(offset)==r)assert(plane.kind==Kind::point&&line.kind==Kind::point);
        else{
            assert(plane.kind==Kind::circle&&line.kind==Kind::two_points);
            for(auto p:line.points)assert(near(norm(p-a.center),r)&&p.y==-4+offset&&p.z==8);
            assert(near(plane.radius*plane.radius,r*r-offset*offset));
        }
    }
    auto near_concentric=intersect_spheres({{0,0,0},1e12L},{{1e-12L,0,0},1e12L});
    assert(near_concentric.kind==Kind::circle&&near(near_concentric.radius,1e12L));
}

static bool independent_visibility(const std::vector<IntPoint>& p,IntPoint a,IntPoint b){
    std::vector<IntPoint> critical{a,b},doubled;
    for(std::size_t i=0;i<p.size();++i){
        auto x=p[i],y=p[(i+1)%p.size()];
        if(segment_relation(a,b,x,y)==SegmentRelation::proper_cross)return false;
        if(on_segment(a,b,x))critical.push_back(x);
        doubled.push_back({2*x.x,2*x.y});
    }
    std::sort(critical.begin(),critical.end());
    for(std::size_t i=1;i<critical.size();++i){
        auto x=critical[i-1],y=critical[i];
        if(polygon_location(doubled,{x.x+y.x,x.y+y.y})==PolygonLocation::outside)return false;
    }
    return true;
}
static long double visibility_oracle(const std::vector<IntPoint>& p,IntPoint a,IntPoint b){
    auto q=p;
    q.push_back(a);q.push_back(b);
    auto n=q.size();
    const auto inf=std::numeric_limits<long double>::infinity();
    std::vector<std::vector<long double>> d(n,std::vector<long double>(n,inf));
    for(std::size_t i=0;i<n;++i)for(std::size_t j=0;j<=i;++j)if(independent_visibility(p,q[i],q[j])){
        auto v=std::hypot(static_cast<long double>(q[i].x-q[j].x),static_cast<long double>(q[i].y-q[j].y));
        d[i][j]=d[j][i]=v;
    }
    for(std::size_t k=0;k<n;++k)for(std::size_t i=0;i<n;++i)for(std::size_t j=0;j<n;++j)
        d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
    return d[n-2][n-1];
}

static void paths(std::mt19937& rng){
    for(int rep=0;rep<3600;++rep){
        int n=2+rng()%8;
        std::vector<IntPoint> p;
        for(int i=0;i<n;++i)p.push_back({3*i,-1-int(rng()%8)});
        for(int i=n;i--;)p.push_back({3*i,1+int(rng()%8)});
        if(rng()%2)std::reverse(p.begin(),p.end());
        auto sample=[&](){
            if(rng()%3==0)return p[rng()%p.size()];
            while(true){
                IntPoint q{int(rng()%(3*(n-1)+1)),int(rng()%19)-9};
                if(polygon_location(p,q)!=PolygonLocation::outside)return q;
            }
        };
        auto s=sample(),t=sample();
        auto q=shortest_path_in_simple_polygon(p,s,t);
        assert(q&&q->points.front()==s&&q->points.back()==t);
        assert(near(q->length,visibility_oracle(p,s,t)));
        for(std::size_t i=1;i<q->points.size();++i)
            assert(independent_visibility(p,q->points[i-1],q->points[i]));
    }
    const std::vector<IntPoint> shape{{0,0},{8,0},{8,2},{2,2},{2,8},{0,8}};
    auto q=shortest_path_in_simple_polygon(shape,{7,1},{1,7});
    assert(q&&q->points.size()==3&&(q->points[1]==IntPoint{2,2})&&near(q->length,2*std::sqrt(26.L)));
    assert(!shortest_path_in_simple_polygon(shape,{7,1},{7,7}));
}

static void sphere_polygons(std::mt19937& rng){
    using namespace geo3d;
    using spherical::spherical_polygon_measure;
    const std::vector<Vec> octant{{1,0,0},{0,1,0},{0,0,1}};
    auto basic=spherical_polygon_measure(octant,{1,1,1});
    assert(near(basic.signed_area_steradians,pi/2)&&near(basic.angular_perimeter,3*pi/2));
    for(int z=0;z<3500;++z){
        int n=3+rng()%30;
        long double latitude=(1+rng()%120)/100.L,r=std::cos(latitude),h=std::sin(latitude);
        std::vector<Vec> p;
        for(int j=0;j<n;++j){
            auto angle=2*pi*j/n;
            p.push_back({r*std::cos(angle),r*std::sin(angle),h});
        }
        long double ref=-(n-2)*pi,per=0;
        for(int i=0;i<n;++i){
            auto a=p[(i+n-1)%n],b=p[i],c=p[(i+1)%n];
            auto u=a-b*dot(a,b),v=c-b*dot(c,b);
            ref+=std::atan2(norm(cross(u,v)),dot(u,v));
            per+=std::atan2(norm(cross(b,c)),dot(b,c));
        }
        for(auto& q:p)q=q*static_cast<long double>(1+rng()%9);
        auto q=spherical_polygon_measure(p,{0,0,1});
        assert(near(q.signed_area_steradians,ref)&&near(q.angular_perimeter,per));
        std::reverse(p.begin(),p.end());
        q=spherical_polygon_measure(p,{0,0,1});
        assert(near(q.signed_area_steradians,-ref)&&near(q.angular_perimeter,per));
    }
}

int main(){
    std::mt19937 rng(316097);
    disks(rng);spheres(rng);paths(rng);sphere_polygons(rng);
}
