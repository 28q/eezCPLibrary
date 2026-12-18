#include "../daily/geometry/ConvexHull.hpp"
#include "../daily/geometry/ConvexMaxTriangle.hpp"
#include "../daily/geometry/PolygonClosestPair.hpp"
#include "../daily/geometry/PolygonTriangulation.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <cstdint>
#include <random>
#include <vector>

using namespace eez::daily;

static void triangulation(std::mt19937& rng) {
    for (int rep=0;rep<1600;++rep) {
        int n=2+rng()%14;
        std::vector<IntPoint> p;
        for (int i=0;i<n;++i) p.push_back({3*i,-1-static_cast<int>(rng()%25)});
        for (int i=n;i--;) p.push_back({3*i,1+static_cast<int>(rng()%25)});
        if (rng()%2) std::reverse(p.begin(),p.end());
        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());
        auto t=triangulate_simple_polygon(p);
        assert(t.size()==p.size()-2);
        std::int64_t area=0;
        std::vector<std::vector<int>> edge_count(p.size(),std::vector<int>(p.size()));
        std::vector<std::pair<std::size_t,std::size_t>> edges;
        for(auto tr:t) {
            auto [a,b,c]=tr;
            auto z=cross(p[a],p[b],p[c]);
            assert(z>0);
            area+=z;
            // Use scaled integer coordinates for an exact triangle-centroid check.
            std::vector<IntPoint> scaled;
            for(auto q:p) scaled.push_back({3*q.x,3*q.y});
            assert(polygon_location(scaled,{p[a].x+p[b].x+p[c].x,p[a].y+p[b].y+p[c].y})
                 == PolygonLocation::inside);
            for(auto [u,v]:{std::pair{a,b},std::pair{b,c},std::pair{c,a}}) {
                if(u>v)std::swap(u,v);
                if(!edge_count[u][v]++) edges.emplace_back(u,v);
            }
        }
        assert(area==std::llabs(signed_area_twice(p)));
        for(auto [a,b]:edges)
            assert(edge_count[a][b]==((b==a+1||(a==0&&b+1==p.size()))?1:2));
        for(std::size_t i=0;i<p.size();++i){
            auto j=(i+1)%p.size();
            assert(edge_count[std::min(i,j)][std::max(i,j)]==1);
        }
        for(std::size_t i=0;i<edges.size();++i) for(std::size_t j=i+1;j<edges.size();++j){
            auto [a,b]=edges[i];auto [c,d]=edges[j];
            const bool share=a==c||a==d||b==c||b==d;
            auto what=segment_relation(p[a],p[b],p[c],p[d]);
            assert(share?what==SegmentRelation::touch:what==SegmentRelation::disjoint);
        }
    }
    std::vector<IntPoint> square{{0,0},{1,0},{2,0},{2,2},{1,2},{0,2},{0,1}};
    assert(triangulate_simple_polygon(square).size()==square.size()-2);
}

static void triangle(std::mt19937& rng) {
    for(int z=0;z<6200;++z){
        std::vector<IntPoint> p(rng()%75);
        for(auto& v:p)v={int(rng()%201)-100,int(rng()%201)-100};
        auto q=convex_hull(p);
        if(!q.empty())std::rotate(q.begin(),q.begin()+rng()%q.size(),q.end());
        auto r=convex_max_triangle(q);
        if(q.size()<3){assert(!r);continue;}
        std::int64_t ref=0;
        for(std::size_t i=0;i<q.size();++i)
            for(std::size_t j=i+1;j<q.size();++j)
                for(std::size_t k=j+1;k<q.size();++k)
                    ref=std::max(ref,cross(q[i],q[j],q[k]));
        assert(r && r->area_twice==ref);
        auto [a,b,c]=r->indices;
        assert(a<b&&b<c&&c<q.size()&&cross(q[a],q[b],q[c])==ref);
    }
    // Large strict hull from a sampled parabola, with one closing edge.
    std::vector<IntPoint> p;
    for(std::int64_t x=-1000;x<=1000;++x)p.push_back({x,x*x});
    auto q=convex_max_triangle(p);
    assert(q&&q->area_twice==2'000'000'000LL);
}

static std::vector<IntPoint> rectangle(int l,int r,int b,int t) {
    if(l==r && b==t) return {{l,b}};
    if(l==r || b==t) return {{l,b},{r,t}};
    return {{l,b},{r,b},{r,t},{l,t}};
}

static bool strictly_separated(const std::vector<IntPoint>& a,const std::vector<IntPoint>& b){
    for(std::size_t i=0;i<a.size();++i) {
        bool out=true;
        for(auto p:b) out&=cross(a[i],a[(i+1)%a.size()],p)<0;
        if(out)return true;
    }
    return false;
}

static void closest(std::mt19937& rng) {
    const auto close=[](long double x,long double y){
        return std::abs(x-y)<1e-10L*std::max(1.L,std::abs(y));
    };
    for(int z=0;z<5800;++z){
        int l=int(rng()%121)-60,b=int(rng()%121)-60;
        int l2=int(rng()%121)-60,b2=int(rng()%121)-60;
        int r=l+rng()%26,t=b+rng()%26,r2=l2+rng()%26,t2=b2+rng()%26;
        auto a=rectangle(l,r,b,t),c=rectangle(l2,r2,b2,t2);
        if(rng()%2)std::reverse(a.begin(),a.end());
        if(rng()%2)std::reverse(c.begin(),c.end());
        const auto dx=std::max({l-r2,l2-r,0}),dy=std::max({b-t2,b2-t,0});
        auto check=[&](int mult) {
            auto q=polygon_closest_pair(a,c);
            long double ref=(dx*dx+dy*dy)*mult;
            assert(q && q->intersects==(ref==0) && close(q->distance_squared,ref));
            assert(close(std::norm(q->second-q->first),ref));
        };
        check(1);
        for(auto* p:{&a,&c})for(auto& q:*p)q={q.x-q.y,q.x+q.y};
        check(2);
    }
    for(int z=0;z<2200;++z) {
        auto hull=[&](int shift) {
            std::vector<IntPoint> p(12);
            for(auto& x:p)x={int(rng()%41)-20+shift,int(rng()%41)-20};
            return convex_hull(p);
        };
        auto a=hull(0),b=hull(int(rng()%81)-40);
        if(a.size()<3||b.size()<3)continue;
        bool hit=!strictly_separated(a,b)&&!strictly_separated(b,a);
        auto q=polygon_closest_pair(a,b),r=polygon_closest_pair(b,a);
        assert(q&&r&&q->intersects==hit&&r->intersects==hit);
        assert(close(q->distance_squared,r->distance_squared));
    }
    const std::vector<IntPoint> comb{{0,0},{8,0},{8,2},{2,2},{2,8},{0,8}};
    auto point=rectangle(1,1,3,3),gap=rectangle(4,5,4,5);
    assert(polygon_closest_pair(comb,point)->intersects);
    assert(!polygon_closest_pair(comb,gap)->intersects);
    const std::vector<IntPoint> u{{-1'000'000'000,-1'000'000'000},{1'000'000'000,1'000'000'000}};
    const std::vector<IntPoint> v{{-1'000'000'000,1'000'000'000},{1'000'000'000,-1'000'000'000}};
    const auto p=polygon_closest_pair(u,v);
    assert(p->intersects && std::abs(p->first)==0);
}

int main() {
    std::mt19937 rng(647924);
    triangulation(rng);triangle(rng);closest(rng);
}
