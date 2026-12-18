#include "../daily/geometry/PolygonCycleIsometries.hpp"
#include "../daily/geometry/ConvexHull.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using Poly=std::vector<IntPoint>;
using I=std::int64_t;
using Id=std::size_t;

static void verify(const Poly& p) {
    const auto n=p.size();
    const auto got=polygon_cycle_isometries(p);
    std::vector<Id> rotations,reflections;
    for (bool reverse:{false,true})
        for (Id k=0;k<n;++k) {
            const auto f=[&](Id x){return (k+(reverse ? n-x : x))%n;};
            bool ok=true;
            for (Id i=0;i<n && ok;++i)
                for (Id j=i+1;j<n;++j)
                    if (squared_distance(p[i],p[j])!=squared_distance(p[f(i)],p[f(j)])) {
                        ok=false;break;
                    }
            if (ok) (reverse ? reflections : rotations).push_back(k);
        }
    assert(got.rotations==rotations && got.reflections.size()==reflections.size());
    for (Id t=0;t<reflections.size();++t) {
        const auto [k,u,v]=got.reflections[t];
        assert(k==reflections[t] && u<n && v<n && u!=v && v==(k+n-u)%n);
        const auto a=p[u],b=p[v];
        const auto dx=b.x-a.x,dy=b.y-a.y;
        for (Id i=0;i<n;++i) {
            const auto x=p[i],y=p[(k+n-i)%n];
            assert(dx*(x.x+y.x-a.x-b.x)==-dy*(x.y+y.y-a.y-b.y));
            assert(dx*(y.y-x.y)==dy*(y.x-x.x));
        }
    }
}

int main() {
    verify({ {0,0},{4,0},{4,4},{0,4} });
    verify({ {0,0},{7,0},{7,4},{0,4} });
    verify({ {0,0},{4,0},{0,4} });
    verify({ {0,0},{3,0},{0,5} });
    verify({ {0,0},{2,0},{4,0},{4,4},{0,4} }); // asymmetric marking of symmetric region
    verify({ {0,0},{4,0},{4,4},{3,4},{3,1},{1,1},{1,4},{0,4} });
    constexpr I b=1000000000;
    verify({ {-b,-b},{b,-b},{b,b},{-b,b} });
    bool caught=false;
    try { (void)polygon_cycle_isometries(Poly{{0,0},{0,0},{1,1}}); }
    catch (const std::invalid_argument&) {caught=true;}
    assert(caught);

    std::mt19937 rng(73277);
    for (int t=0;t<13600;++t) {
        Poly p;
        if (t%3) {
            p.resize(3+rng()%27);
            for (auto& z:p) z={int(rng()%31)-15,int(rng()%31)-15};
            p=convex_hull(p,t%7==0);
            if (p.size()<3 || !cross(p[0],p[1],p.back())) {
                p=convex_hull(p);
                if (p.size()<3) continue;
            }
        } else {
            const auto w=2+I(rng()%13);
            for (I i=0;i<w;++i) p.push_back({i,-1-I(rng()%8)});
            for (I i=w;i-- >0;) p.push_back({i,1+I(rng()%8)});
        }
        if (t%2) std::reverse(p.begin(),p.end());
        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());
        if (t%4==0) for (auto& z:p) z={z.x-z.y+100,z.x+z.y+29};
        verify(p);
    }
    Poly many;
    constexpr I w=30000;
    for (I i=0;i<w;++i) many.push_back({i,0});
    for (I i=0;i<w;++i) many.push_back({w,i});
    for (I i=w;i>0;--i) many.push_back({i,w});
    for (I i=w;i>0;--i) many.push_back({0,i});
    const auto large=polygon_cycle_isometries(many);
    assert(large.rotations.size()==4 && large.reflections.size()==4);
}
