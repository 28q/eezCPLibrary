#include "../daily/geometry/BoxUnionVolume.hpp"
#include "../daily/geometry/DiscreteFrechet.hpp"
#include "../daily/geometry/MovingPointProximity.hpp"
#include "../daily/geometry/OrthogonalPolygonBoolean.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using namespace eez::daily;
using namespace eez::daily::planar;
using I=std::int64_t;

static void frechet(std::mt19937& rng){
    for(int z=0;z<5500;++z){
        std::vector<IntPoint> a(rng()%8),b(rng()%8);
        for(auto* p:{&a,&b})for(auto& q:*p)q={I(rng()%11)-5,I(rng()%11)-5};
        auto r=discrete_frechet(a,b),s=discrete_frechet(a,b,false);
        if(a.empty()||b.empty()){
            assert(bool(r)==(a.empty()&&b.empty()));
            if(r)assert(r->distance_squared==0&&r->correspondence.empty());
            continue;
        }
        I best=std::numeric_limits<I>::max();
        const auto visit=[&](auto&& self,std::size_t i,std::size_t j,I running)->void{
            running=std::max(running,squared_distance(a[i],b[j]));
            if(running>=best)return;
            if(i+1==a.size()&&j+1==b.size())best=running;
            if(i+1<a.size())self(self,i+1,j,running);
            if(j+1<b.size())self(self,i,j+1,running);
            if(i+1<a.size()&&j+1<b.size())self(self,i+1,j+1,running);
        };
        visit(visit,0,0,0);
        assert(r&&s&&r->distance_squared==best&&s->distance_squared==best&&s->correspondence.empty());
        auto& p=r->correspondence;
        assert(p.front().first==0&&p.front().second==0&&p.back().first+1==a.size()&&p.back().second+1==b.size());
        for(std::size_t i=0;i<p.size();++i){
            auto [x,y]=p[i];
            assert(x<a.size()&&y<b.size()&&squared_distance(a[x],b[y])<=best);
            if(i){
                auto [u,v]=p[i-1];
                assert(u<=x&&x-u<=1&&v<=y&&y-v<=1&&(x!=u||y!=v));
            }
        }
    }
    const std::vector<IntPoint> a{{-1'000'000'000,-1'000'000'000}}, b{{1'000'000'000,1'000'000'000}};
    assert(discrete_frechet(a,b)->distance_squared==8'000'000'000'000'000'000LL);
}

static void moving(std::mt19937& rng){
    for(int z=0;z<7400;++z){
        long double x=I(rng()%61)-30,y=I(rng()%31)-15,v=I(rng()%19)-9;
        long double radius=rng()%21,lo=I(rng()%25)-12,hi=lo+rng()%23;
        long double l=lo,h=hi;
        bool expected=true;
        if(v==0)expected=x*x+y*y<=radius*radius;
        else if(y*y>radius*radius)expected=false;
        else{
            auto hw=std::sqrt(radius*radius-y*y);
            auto u=(-hw-x)/v,w=(hw-x)/v;
            if(u>w)std::swap(u,w);
            l=std::max(lo,u);h=std::min(hi,w);
            expected=l<=h;
        }
        // Leave exact tangency and interval-boundary checks unrotated, since they
        // intentionally have no numerical tolerance.
        auto angle=0.L;
        if(expected&&h-l>1e-5L&&std::abs(y)<radius&&v!=0)angle=(rng()%201)/40.L;
        const auto rot=Point(std::cos(angle),std::sin(angle));
        Point shift(11,-8),common(-3,5);
        auto q=moving_point_proximity({Point(x,y)*rot+shift,Point(v,0)*rot+common},{shift,common},radius,lo,hi);
        assert(bool(q)==expected);
        if(q)assert(std::abs(q->first-l)<1e-10L&&std::abs(q->second-h)<1e-10L);
    }
}

static void volume(std::mt19937& rng){
    for(int z=0;z<4400;++z){
        std::vector<AxisAlignedBox3> p(rng()%17);
        for(auto& q:p){
            int a=int(rng()%9)-4,b=int(rng()%9)-4,c=int(rng()%9)-4,d=int(rng()%9)-4;
            int e=int(rng()%9)-4,f=int(rng()%9)-4;
            q={std::min(a,b),std::max(a,b),std::min(c,d),std::max(c,d),std::min(e,f),std::max(e,f)};
        }
        std::uint64_t n=0;
        for(int x=-4;x<4;++x)for(int y=-4;y<4;++y)for(int z=-4;z<4;++z)
            for(auto b:p)if(b.xl<=x&&x<b.xr&&b.yl<=y&&y<b.yr&&b.zl<=z&&z<b.zr){++n;break;}
        assert(box_union_volume(p)==n);
    }
    constexpr auto lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    std::vector<AxisAlignedBox3> p{{lo,hi,0,1,0,1}};
    assert(box_union_volume(p)==std::numeric_limits<std::uint64_t>::max());
    p.push_back({0,1,1,2,0,1});
    try{(void)box_union_volume(p);assert(false);}catch(const std::overflow_error&){}
}

static std::vector<IntPoint> rectangle(int l,int r,int b,int t){
    return {{l,b},{r,b},{r,t},{l,t}};
}
static void boolean(std::mt19937& rng){
    constexpr int sz=16;
    for(int z=0;z<3800;++z){
        std::array<std::vector<std::vector<IntPoint>>,2> p;
        std::array<std::array<unsigned,sz*sz>,2> grid{};
        for(int n=0;n<2;++n){
            const int k=rng()%12;
            for(int i=0;i<k;++i){
                int l=rng()%(sz-1),r=l+1+rng()%(sz-l),b=rng()%(sz-1),t=b+1+rng()%(sz-b);
                auto q=rectangle(l,r,b,t);
                if(rng()%2)std::reverse(q.begin(),q.end());
                p[n].push_back(q);
                for(int x=l;x<r;++x)for(int y=b;y<t;++y)grid[n][y*sz+x]^=1;
            }
        }
        for(auto f:{OrthogonalBoolean::intersection,OrthogonalBoolean::combine,OrthogonalBoolean::difference,
                    OrthogonalBoolean::reverse_difference,OrthogonalBoolean::symmetric_difference}){
            auto got=orthogonal_polygon_boolean(p[0],p[1],f);
            const auto inside=[&](int y,int x){
                if(x<0||y<0||x>=sz||y>=sz)return false;
                auto id=y*sz+x;auto u=static_cast<unsigned>(f);
                return bool((u>>(grid[0][id]+2*grid[1][id]))&1u);
            };
            std::uint64_t area=0,per=0;
            for(int y=0;y<sz;++y)for(int x=0;x<sz;++x)if(inside(y,x)){
                ++area;per+=!inside(y-1,x)+!inside(y+1,x)+!inside(y,x-1)+!inside(y,x+1);
            }
            I signed_area=0;
            for(const auto& ring:got.contours){
                auto prev=ring.back();
                for(auto q:ring){signed_area+=prev.x*q.y-prev.y*q.x;prev=q;}
            }
            assert(got.area==area&&got.perimeter==per&&signed_area==I(2*area));
        }
    }
    const std::vector<std::vector<IntPoint>> l{{{0,0},{8,0},{8,2},{2,2},{2,8},{0,8}}};
    const std::vector<std::vector<IntPoint>> box{rectangle(1,5,1,5)};
    auto hit=orthogonal_polygon_boolean(l,box,OrthogonalBoolean::intersection);
    assert(hit.area==7&&hit.perimeter==16&&hit.contours.size()==1);
    try{(void)orthogonal_polygon_boolean(l,box,OrthogonalBoolean::intersection,1);assert(false);}
    catch(const std::length_error&){}
}
int main(){
    std::mt19937 rng(343500);
    frechet(rng);moving(rng);volume(rng);boolean(rng);
}
