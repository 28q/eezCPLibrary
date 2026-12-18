#include "../daily/geometry/MaximumCocircularPoints.hpp"
#include <array>
#include <cassert>
#include <random>

using namespace eez::daily;
using I=std::int64_t;
using Id=std::size_t;
using Points=std::vector<IntPoint>;

static std::array<I,3> lifted(IntPoint a,IntPoint p) {
    const auto x=p.x-a.x,y=p.y-a.y;
    return {x,y,x*x+y*y};
}
static bool in_circle(IntPoint a,IntPoint b,IntPoint c,IntPoint q) {
    const auto u=lifted(a,b),v=lifted(a,c),w=lifted(a,q);
    const auto s=u[0]*v[1]*w[2]+v[0]*w[1]*u[2]+w[0]*u[1]*v[2];
    const auto t=u[0]*w[1]*v[2]+v[0]*u[1]*w[2]+w[0]*v[1]*u[2];
    return s==t;
}
static Id brute(const Points& p) {
    Id best=0;
    for (const auto a:p) for (const auto b:p) {
        Id two=0;
        for (const auto r:p) two+=r==a||r==b;
        best=std::max(best,two);
    }
    for (Id i=0;i<p.size();++i)
        for (Id j=i+1;j<p.size();++j)
            for (Id k=j+1;k<p.size();++k) {
                const auto a=p[i],b=p[j],c=p[k];
                if (cross(a,b,c)==0) continue;
                Id total=0;
                for (const auto z:p) total+=in_circle(a,b,c,z);
                best=std::max(best,total);
            }
    return best;
}
static void verify(const Points& p) {
    const auto got=maximum_cocircular_points(p);
    assert(got.indices.size()==brute(p));
    if (p.empty()) { assert(!got.circle); return; }
    assert(got.circle);
    const auto [i,j,u,v]=*got.circle;
    assert(i<p.size() && j<p.size() && v>0 && std::gcd(u,v)==1);
    const auto a=p[i],b=p[j];
    const auto D=2*v;
    const auto x=i==j ? (a.x+1)*D : (a.x+b.x)*v-(b.y-a.y)*u;
    const auto y=i==j ? a.y*D : (a.y+b.y)*v+(b.x-a.x)*u;
    const auto sq=[&](IntPoint q) { const auto dx=q.x*D-x,dy=q.y*D-y; return dx*dx+dy*dy; };
    std::vector<Id> want;
    for (Id k=0;k<p.size();++k) if (sq(p[k])==sq(a)) want.push_back(k);
    assert(got.indices==want);
}

int main() {
    verify({});
    verify({ {1,2} });
    verify({ {1,2},{1,2} });
    verify({ {1,2},{2,2},{1,2},{3,2},{3,2} });
    verify({ {1,0},{0,1},{-1,0},{0,-1},{0,0},{1,0} });
    for (unsigned mask=0;mask<(1U<<9);++mask) {
        Points p;
        for (int i=0;i<9;++i) if ((mask>>i)&1) p.push_back({i/3,i%3});
        verify(p);
    }
    std::mt19937 rng(64272);
    for (int t=0;t<7800;++t) {
        Points p(rng()%15);
        if (t%4==0) {
            const IntPoint ring[]{ {0,5},{0,-5},{5,0},{-5,0},{3,4},{3,-4},
                    {-3,4},{-3,-4},{4,3},{4,-3},{-4,3},{-4,-3} };
            for (auto& a:p) a=ring[rng()%12];
            if (!p.empty() && t%8==0) p[0]={1,1};
        } else for (auto& a:p) a={int(rng()%13)-6,int(rng()%13)-6};
        verify(p);
    }
    const Points wide{ {1000000000,-200000000}, {-400000000,-200000000},
        {300000000,500000000}, {300000000,-900000000}, {720000000,360000000},
        {-260000000,-620000000}, {300000000,-200000000}, {1000000000,-200000000} };
    const auto r=maximum_cocircular_points(wide);
    const std::vector<Id> circle{0,1,2,3,4,5,7};
    assert(r.indices==circle);
    const auto [i,j,u,v]=*r.circle;
    const auto a=wide[i],b=wide[j];
    assert((a.x+b.x-600000000)*v==(b.y-a.y)*u);
    assert((a.y+b.y+400000000)*v==-(b.x-a.x)*u);
    Points parabola;
    for (I i=1;i<=180;++i) parabola.push_back({i,i*i});
    assert(maximum_cocircular_points(parabola).indices.size()==3);
    Points same(125000,{-1000000000,1000000000});
    same.back()={1000000000,-1000000000};
    assert(maximum_cocircular_points(same).indices.size()==same.size());
}
