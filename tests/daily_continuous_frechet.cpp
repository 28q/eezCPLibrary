#include "../daily/geometry/ContinuousFrechet.hpp"
#include <cassert>
#include <limits>
#include <queue>
#include <random>

using namespace eez::daily;
using P=FrechetPoint;
using V=std::vector<P>;

static bool oracle(const V& a,const V& b,long double r) {
    const auto n=a.size()-1,m=b.size()-1;
    const long double eps=1e-12L;
    const auto samples=[&](const V& p,const V& q) {
        std::vector<long double> pos;
        for(std::size_t i=0;i<p.size();++i) pos.push_back(i);
        for(std::size_t i=0;i+1<p.size();++i) for(P c:q) {
            const long double u=p[i+1].x-p[i].x,v=p[i+1].y-p[i].y;
            const long double x=p[i].x-c.x,y=p[i].y-c.y;
            const long double A=u*u+v*v,B=x*u+y*v,C=x*x+y*y-r*r;
            if(A==0 || B*B<A*C) continue;
            for(long double t:{(-B-std::sqrt(B*B-A*C))/A,(-B+std::sqrt(B*B-A*C))/A})
                if(t>0 && t<1) pos.push_back(i+t);
        }
        return pos;
    };
    const auto vx=samples(a,b),vy=samples(b,a);
    const auto point=[](const V& p,long double t) {
        const auto i=std::min(static_cast<std::size_t>(t),p.size()-2);
        t-=i;
        return P{(1-t)*p[i].x+t*p[i+1].x,(1-t)*p[i].y+t*p[i+1].y};
    };
    const auto allowed=[&](long double x,long double y) {
        const auto p=point(a,x),q=point(b,y);
        return (p.x-q.x)*(p.x-q.x)+(p.y-q.y)*(p.y-q.y)<=r*r+eps;
    };
    if(!allowed(0,0)||!allowed(n,m)) return false;
    V portals={ {0,0}, {static_cast<long double>(n),static_cast<long double>(m)} };
    for(long double x:vx) for(long double y:vy)
        if((x==std::floor(x)||y==std::floor(y))&&allowed(x,y)) portals.push_back({x,y});
    std::vector<bool> seen(portals.size());
    std::queue<std::size_t> q;
    seen[0]=true;
    q.push(0);
    while(!q.empty()) {
        const auto p=portals[q.front()];
        q.pop();
        for(std::size_t i=1;i<portals.size();++i) if(!seen[i]) {
            const auto z=portals[i];
            if(p.x>z.x+eps||p.y>z.y+eps) continue;
            if(z.x>std::floor(p.x+eps)+1+eps||z.y>std::floor(p.y+eps)+1+eps) continue;
            seen[i]=true;
            q.push(i);
        }
    }
    return seen[1];
}

int main() {
    const V a={ {0,0}, {8,0} }, b={ {0,0}, {3,0}, {8,0} };
    const V backtrack={ {0,0}, {7,0}, {1,0}, {8,0} };
    assert(continuous_frechet_within(a,b,0));
    assert(continuous_frechet_within(a,backtrack,3));
    assert(!continuous_frechet_within(a,backtrack,2.99L));
    assert(continuous_frechet_within({}, {},0));
    assert(!continuous_frechet_within({},a,10));
    assert(continuous_frechet_within(a,V{ {4,0} },4));
    assert(!continuous_frechet_within(a,V{ {4,0} },3.9L));
    assert(continuous_frechet_within(V{ {0,0}, {0,0}, {8,0}, {8,0} },b,0));
    assert(!continuous_frechet_within(V{ {0,0}, {4,4}, {8,0} },b,3.99L));
    assert(continuous_frechet_within(V{ {0,0}, {4,4}, {8,0} },b,4));
    assert(continuous_frechet_within(V{ {0,0}, {1e99L,0} },V{ {0,0}, {1e99L,0} },0));
    bool threw=false;
    try { (void)continuous_frechet_within({}, {}, std::numeric_limits<long double>::quiet_NaN()); }
    catch(const std::invalid_argument&) { threw=true; }
    assert(threw);
    std::mt19937 rng(171901);
    for(int k=0;k<10500;++k) {
        V p(2+rng()%5),q(2+rng()%5);
        for(auto* w:{&p,&q}) for(auto& z:*w)
            z={static_cast<int>(rng()%11)-5.0L,static_cast<int>(rng()%11)-5.0L};
        if(k%3==0) { q.front()=p.front(); q.back()=p.back(); }
        const long double r=rng()%12+0.387L;
        const bool want=oracle(p,q,r);
        assert(continuous_frechet_within(p,q,r)==want);
        assert(continuous_frechet_within(q,p,r)==want);
    }
}
