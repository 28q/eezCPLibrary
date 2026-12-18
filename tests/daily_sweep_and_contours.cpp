#include "../daily/geometry/GridRegionBoundary.hpp"
#include "../daily/geometry/PolygonLineSection.hpp"
#include "../daily/geometry/SegmentIntersectionSweep.hpp"
#include "../daily/geometry/SquareCount2D.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <set>
#include <vector>

using namespace eez::daily;
using eez::daily::planar::Point;

static void sweep(std::mt19937& rng){
    const auto compare=[](const std::vector<IntSegment>& a){
        bool expected=false;
        for(std::size_t i=0;i<a.size();++i)for(std::size_t j=i+1;j<a.size();++j)
            expected|=segment_relation(a[i].a,a[i].b,a[j].a,a[j].b)!=SegmentRelation::disjoint;
        auto found=any_segment_intersection(a);
        assert(bool(found)==expected);
        if(found){
            auto [i,j]=*found;
            assert(i<j&&j<a.size());
            assert(segment_relation(a[i].a,a[i].b,a[j].a,a[j].b)!=SegmentRelation::disjoint);
        }
    };
    for(int rep=0;rep<11'000;++rep){
        std::vector<IntSegment> a(rng()%32);
        int band=0;
        for(auto& s:a){
            auto x=static_cast<int>(rng()%45)-22,y=static_cast<int>(rng()%45)-22;
            auto b=static_cast<int>(rng()%13)-6,c=static_cast<int>(rng()%13)-6;
            if(rep%2==0){s={{x,y},{x+b,y+c}};}
            else {band+=1+static_cast<int>(rng()%4);s={{x,8*band+y%3},{x+b,8*band+c%3}};}
            if(rng()%2)std::swap(s.a,s.b);
        }
        if(rep%5==0)a.push_back({{0,-7},{0,160}});
        if(rep%11==0)a.push_back({{-2,80},{9,116}});
        std::shuffle(a.begin(),a.end(),rng);
        compare(a);
    }
    const std::vector<IntSegment> wide{{{-1'000'000,-1'000'000},{1'000'000,-1'000'000}},
                                      {{0,1'000'000},{0,-1'000'000}},
                                      {{1'000'000,1'000'000},{-1'000'000,1'000'000}}};
    compare(wide);
    std::vector<IntSegment> parallel;
    for(int i=0;i<170'000;++i)parallel.push_back({{-1'000'000,i},{1'000'000,i+1000}});
    assert(!any_segment_intersection(parallel));
}

static void boundary(std::mt19937& rng){
    using Edge=std::pair<GridCorner,GridCorner>;
    for(int rep=0;rep<4500;++rep){
        int h=rng()%12,w=rng()%12;
        std::vector<std::vector<bool>> a(h,std::vector<bool>(w));
        auto density=rng()%11;
        std::set<Edge> expected;
        std::int64_t cells=0;
        for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(rng()%11<density){
            a[i][j]=true;++cells;
            std::array<GridCorner,4> corners{{GridCorner(i,j),GridCorner(i,j+1),
                                               GridCorner(i+1,j+1),GridCorner(i+1,j)}};
            for(int d=0;d<4;++d){
                auto x=corners[d],y=corners[(d+1)%4];
                if(!expected.erase({y,x}))expected.emplace(x,y);
            }
        }
        auto lines=grid_region_boundary(a);
        std::int64_t signed_area=0;
        std::set<Edge> got;
        for(const auto& p:lines){
            assert(p.size()>=4);
            for(std::size_t i=0;i<p.size();++i){
                auto x=p[i],y=p[(i+1)%p.size()];
                assert(got.emplace(x,y).second);
                signed_area+=std::int64_t(x.second)*std::int64_t(y.first)-
                             std::int64_t(x.first)*std::int64_t(y.second);
            }
        }
        assert(got==expected&&signed_area==2*cells);
    }
    const std::vector<std::vector<bool>> diagonal{{true,false},{false,true}};
    auto lines=grid_region_boundary(diagonal);
    assert(lines.size()==2 && lines[0].size()==4 && lines[1].size()==4);
    const std::vector<std::vector<bool>> donut{{true,true,true},{true,false,true},{true,true,true}};
    lines=grid_region_boundary(donut);
    assert(lines.size()==2);
    assert((lines[0].size()==12&&lines[1].size()==4)||(lines[1].size()==12&&lines[0].size()==4));
}

static void square(std::mt19937& rng){
    for(int rep=0;rep<3400;++rep){
        std::vector<IntPoint> a(rng()%21);
        for(auto& p:a)p={static_cast<int>(rng()%9)-4,static_cast<int>(rng()%9)-4};
        auto p=a;
        std::sort(p.begin(),p.end());
        p.erase(std::unique(p.begin(),p.end()),p.end());
        std::uint64_t ref=0;
        auto dist=[](IntPoint a,IntPoint b) {
            auto u=a.x-b.x,v=a.y-b.y;return u*u+v*v;
        };
        for(std::size_t i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j)
            for(std::size_t k=j+1;k<p.size();++k)for(std::size_t l=k+1;l<p.size();++l){
                std::array<std::int64_t,6>d{{dist(p[i],p[j]),dist(p[i],p[k]),dist(p[i],p[l]),
                                            dist(p[j],p[k]),dist(p[j],p[l]),dist(p[k],p[l])}};
                std::sort(d.begin(),d.end());
                ref+=d[0]>0&&d[0]==d[3]&&d[4]==d[5]&&d[4]==2*d[0];
            }
        assert(count_point_set_squares(a)==ref);
    }
    const std::vector<IntPoint> p{{-1'000'000'000,0},{0,-1'000'000'000},{1'000'000'000,0},{0,1'000'000'000}};
    assert(count_point_set_squares(p)==1);
}

static void line(std::mt19937& rng){
    constexpr auto eps=1e-10L;
    for(int z=0;z<6200;++z){
        int l=static_cast<int>(rng()%24)-12,b=static_cast<int>(rng()%24)-12;
        int r=l+2+rng()%20,t=b+2+rng()%20,mx=l+1+rng()%(r-l-1),my=b+1+rng()%(t-b-1);
        std::vector<Point> polygon{Point(l,b),Point(r,b),Point(r,my),
                                   Point(mx,my),Point(mx,t),Point(l,t)};
        if(rng()%2)std::reverse(polygon.begin(),polygon.end());
        Point o(static_cast<int>(rng()%41)-20,static_cast<int>(rng()%41)-20);
        Point u(static_cast<int>(rng()%11)-5,static_cast<int>(rng()%11)-5);
        if(u==Point{})u=Point(1,0);
        u/=std::abs(u);
        std::vector<std::pair<long double,long double>> ref;
        auto add=[&](int xa,int xb,int ya,int yb) {
            long double a=-1e9L,c=1e9L;
            const auto slab=[&](int l,int r,long double p,long double d) {
                if(d==0)return l<=p&&p<=r;
                auto x=(l-p)/d,y=(r-p)/d;
                if(x>y)std::swap(x,y);
                a=std::max(a,x);c=std::min(c,y);
                return a<=c+eps;
            };
            if(slab(xa,xb,o.real(),u.real())&&slab(ya,yb,o.imag(),u.imag()))
                ref.emplace_back(a,std::max(a,c));
        };
        add(l,r,b,my);add(l,mx,my,t);
        std::sort(ref.begin(),ref.end());
        if(ref.size()==2&&ref[0].second+eps>=ref[1].first){
            ref[0].second=std::max(ref[0].second,ref[1].second);ref.pop_back();
        }
        auto got=eez::daily::planar::polygon_line_section(polygon,o,u,eps);
        if(got.size()>1&&got[0].second+eps>=got[1].first){
            got[0].second=std::max(got[0].second,got[1].second);got.erase(got.begin()+1);
        }
        assert(got.size()==ref.size());
        for(std::size_t i=0;i<ref.size();++i) {
            assert(std::abs(got[i].first-ref[i].first)<eps);
            assert(std::abs(got[i].second-ref[i].second)<eps);
        }
    }
}

int main(){
    std::mt19937 rng(5283381);
    sweep(rng);boundary(rng);square(rng);line(rng);
}
