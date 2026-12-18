#include "../daily/geometry/SimplePolygonVisibility.hpp"
#include <cassert>
#include <cmath>
#include <limits>
#include <numbers>
#include <random>

using namespace eez::daily;
using Id=std::size_t;
using P=std::pair<long double,long double>;
using Ring=std::vector<IntPoint>;

static long double det(P a,P b) {return a.first*b.second-a.second*b.first;}

static long double hit(const std::vector<P>& p,P ray) {
    auto nearest=std::numeric_limits<long double>::infinity();
    for (Id i=0,j=p.size()-1;i<p.size();j=i++) {
        const auto a=p[j],b=p[i];
        const P v{b.first-a.first,b.second-a.second};
        const auto d=det(ray,v);
        if (d==0) continue;
        const auto t=det(a,b)/d,s=det(a,ray)/d;
        if (t>0 && s>=0 && s<=1) nearest=std::min(nearest,t);
    }
    return nearest;
}

static void verify(const Ring& p,IntPoint eye,std::mt19937& rng) {
    const auto vis=simple_polygon_visibility(p,eye);
    assert(vis && vis->origin==eye && vis->boundary.size()>=3);
    std::vector<P> original,returned;
    for (const auto q:p) original.emplace_back(q.x-eye.x,q.y-eye.y);
    for (Id i=0;i<vis->boundary.size();++i) {
        const auto& q=vis->boundary[i];
        const auto z=vis->approximate_point(i);
        P a{z.first-eye.x,z.second-eye.y};
        returned.push_back(a);
        assert(q.denominator>0 && q.numerator>0 && q.edge<p.size());
        assert(std::gcd(q.numerator,q.denominator)==1);
        assert(std::gcd(q.direction.x,q.direction.y)==1);
        const auto e=original[q.edge], f=original[(q.edge+1)%p.size()];
        const P u{a.first-e.first,a.second-e.second},v{a.first-f.first,a.second-f.second};
        assert(std::abs(det(u,v))<1e-10L);
        assert(u.first*v.first+u.second*v.second<=1e-11L);
    }
    const ArgumentLess lt;
    for (Id i=1;i<vis->boundary.size();++i)
        assert(!lt(vis->boundary[i].direction,vis->boundary[i-1].direction) ||
               (i+1==vis->boundary.size() && vis->boundary[i].direction==vis->boundary.front().direction));
    for (int i=0;i<64;++i) {
        const auto t=(rng()+0.371L)*2*std::numbers::pi_v<long double>/4294967296.0L;
        const P ray{std::cos(t),std::sin(t)};
        const auto a=hit(original,ray),b=hit(returned,ray);
        assert(std::isfinite(a) && std::isfinite(b) && std::abs(a-b)<2e-9L);
    }
}

int main() {
    const Ring square{ {0,0},{4,0},{4,4},{0,4} };
    const auto full=simple_polygon_visibility(square,{1,2});
    assert(full && full->boundary.size()==4 && full->approximate_area()==16);
    assert(!simple_polygon_visibility(square,{0,2}));
    assert(!simple_polygon_visibility(square,{-1,2}));
    assert(!simple_polygon_visibility({}, {0,0}));
    constexpr std::int64_t b=500000000;
    const Ring wide{ {-b,-b},{b,-b},{b,b},{-b,b} };
    const auto big=simple_polygon_visibility(wide,{b-1,b-2});
    assert(big && std::abs(big->approximate_area()-1e18L)<1024);
    bool caught=false;
    try { (void)simple_polygon_visibility(square,IntPoint{0,b+1}); }
    catch (const std::invalid_argument&) { caught=true; }
    assert(caught);

    std::mt19937 rng(66272);
    const Ring u{ {0,0},{12,0},{12,12},{8,12},{8,4},{4,4},{4,12},{0,12} };
    verify(u,{2,9},rng);
    verify(u,{2,2},rng);
    verify(u,{6,2},rng);
    const auto side=simple_polygon_visibility(u,{2,9});
    assert(side && side->approximate_area()<112);
    bool jump=false;
    for (Id i=1;i<side->boundary.size();++i)
        jump|=side->boundary[i-1].direction==side->boundary[i].direction;
    assert(jump);

    for (int t=0;t<6200;++t) {
        Ring p;
        const int w=2+rng()%18;
        for (int x=-w;x<=w;++x) p.push_back({x,-1-std::int64_t(rng()%50)});
        for (int x=w;x>=-w;--x) p.push_back({x,1+std::int64_t(rng()%50)});
        IntPoint q{int(rng()%(2*w-1))-w+1,0};
        if (t%3==0) {
            for (auto& z:p) z={-z.y,z.x};
            q={-q.y,q.x};
        }
        if (t%5==0) std::reverse(p.begin(),p.end());
        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());
        verify(p,q,rng);
    }
    Ring dense;
    constexpr std::int64_t k=3000;
    for (std::int64_t i=-k;i<k;++i) dense.push_back({i,-k});
    for (std::int64_t i=-k;i<k;++i) dense.push_back({k,i});
    for (std::int64_t i=k;i>-k;--i) dense.push_back({i,k});
    for (std::int64_t i=k;i>-k;--i) dense.push_back({-k,i});
    const auto all=simple_polygon_visibility(dense,{0,0});
    assert(all && std::abs(all->approximate_area()-4*k*k)<1e-9L);
}
