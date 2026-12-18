#include "../daily/geometry/FixedRadiusDisk.hpp"
#include "../daily/geometry/PointKdTree.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

using namespace eez::daily;

int main(){
    std::mt19937 rng(381923);
    auto rnd=[&](int n){return static_cast<int>(rng()%n);};
    auto coord=[&]()->std::int64_t {
        if(rnd(5)==0) return rnd(2)?1000000000LL:-1000000000LL;
        return rnd(23)-11;
    };
    auto point=[&]()->IntPoint{return {coord(),coord()};};
    for(int rep=0;rep<1600;++rep){
        std::vector<IntPoint> p(rnd(62));
        for(auto& q:p)q=point();
        if(rep%13==0)for(auto& q:p)q={0,0};
        PointKdTree kd(p);
        assert(kd.size()==p.size());
        for(int q=0;q<20;++q){
            const auto a=point();
            std::vector<std::pair<std::int64_t,std::size_t>> distances;
            for(std::size_t i=0;i<p.size();++i){
                auto x=p[i].x-a.x,y=p[i].y-a.y;
                distances.emplace_back(x*x+y*y,i);
            }
            std::sort(distances.begin(),distances.end());
            std::size_t k=rnd(70);
            auto got=kd.k_nearest(a,k);
            assert(got.size()==std::min(k,p.size()));
            for(std::size_t i=0;i<got.size();++i)
                assert(got[i].distance_squared==distances[i].first&&got[i].id==distances[i].second);
            auto d=kd.nearest(a);
            assert(bool(d)==!p.empty());
            if(d)assert(d->id==distances[0].second&&d->distance_squared==distances[0].first);
            auto b=point();
            auto lo=IntPoint{std::min(a.x,b.x),std::min(a.y,b.y)};
            auto hi=IntPoint{std::max(a.x,b.x),std::max(a.y,b.y)};
            std::vector<std::size_t> expected;
            for(std::size_t i=0;i<p.size();++i)
                if(lo.x<=p[i].x&&p[i].x<=hi.x&&lo.y<=p[i].y&&p[i].y<=hi.y)expected.push_back(i);
            auto ids=kd.report_box(lo,hi);
            std::sort(ids.begin(),ids.end());
            assert(ids==expected&&kd.count_box(lo,hi)==expected.size());
        }
    }
    constexpr std::int64_t offset=999999980;
    for(int rep=0;rep<3100;++rep){
        std::vector<IntPoint> p(rnd(20));
        for(auto& x:p)x={rnd(28)-14,rnd(28)-14};
        auto r=rnd(21)/2.L;
        if(rep%5==0)for(auto& x:p)x={x.x+offset,x.y-offset};
        auto g=max_fixed_radius_disk(p,r);
        assert(bool(g)==!p.empty());
        if(!g)continue;
        auto count=[&](RealPoint c){
            std::size_t n=0;
            for(auto q:p)if(std::hypot(q.x-c.x,q.y-c.y)<=r+1e-6L)++n;
            return n;
        };
        std::size_t expected=0;
        for(auto a:p){
            const auto x=static_cast<long double>(a.x),y=static_cast<long double>(a.y);
            expected=std::max(expected,count({x,y}));
            for(auto b:p){
                auto dx=b.x-a.x,dy=b.y-a.y,d2=dx*dx+dy*dy;
                if(d2==0||d2>4*r*r)continue;
                const auto t=std::sqrt(std::max(0.L,r*r/d2-0.25L));
                const auto p0=x+dx/2.L, p1=y+dy/2.L;
                expected=std::max({expected,count({p0-dy*t,p1+dx*t}),count({p0+dy*t,p1-dx*t})});
            }
        }
        assert(g->covered==expected&&count(g->center)==expected);
    }
    std::vector<IntPoint> adversarial{{-1000000000,-1000000000},{1000000000,1000000000},{0,0},{0,0}};
    assert(max_fixed_radius_disk(adversarial,0)->covered==2);
    assert(max_fixed_radius_disk(adversarial,3000000000.L)->covered==4);
    std::vector<IntPoint> tangent{{-5,0},{5,0},{0,-5},{0,5},{0,0}};
    assert(max_fixed_radius_disk(tangent,5)->covered==5);
}
