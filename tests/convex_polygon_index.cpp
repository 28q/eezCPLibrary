#include "../daily/geometry/ConvexPolygonIndex.hpp"

#include <cassert>
#include <climits>
#include <random>

using Index=eez::daily::ConvexPolygonIndex;
using Point=Index::Point;
using Loc=Index::Location;
using W=__int128_t;

static W turn(Point a,Point b,Point c) {
    return (W(b.x)-a.x)*(W(c.y)-a.y)-(W(b.y)-a.y)*(W(c.x)-a.x);
}
static W dist2(Point a,Point b) {
    W x=W(a.x)-b.x,y=W(a.y)-b.y;
    return x*x+y*y;
}
static std::vector<Point> jarvis(std::vector<Point> a) {
    std::sort(a.begin(),a.end());
    a.erase(std::unique(a.begin(),a.end()),a.end());
    if(a.size()<2) return a;
    std::vector<Point> h;
    int i=0;
    do {
        h.push_back(a[i]);
        int j=(i+1)%int(a.size());
        for(int k=0;k<int(a.size());++k) {
            W cross=turn(a[i],a[j],a[k]);
            if(cross<0 || (cross==0 && dist2(a[i],a[j])<dist2(a[i],a[k]))) j=k;
        }
        i=j;
    } while(i!=0);
    return h;
}
static Loc linear(std::span<const Point> h,Point p) {
    if(h.empty())return Loc::outside;
    if(h.size()==1)return h[0]==p?Loc::boundary:Loc::outside;
    if(h.size()==2) {
        bool in=!turn(h[0],h[1],p) && std::min(h[0].x,h[1].x)<=p.x &&
            p.x<=std::max(h[0].x,h[1].x) && std::min(h[0].y,h[1].y)<=p.y &&
            p.y<=std::max(h[0].y,h[1].y);
        return in?Loc::boundary:Loc::outside;
    }
    bool boundary=false;
    for(std::size_t i=0;i<h.size();++i) {
        auto v=turn(h[i],h[(i+1)%h.size()],p);
        if(v<0)return Loc::outside;
        if(v==0)boundary=true;
    }
    return boundary?Loc::boundary:Loc::inside;
}
static void support(const Index& g,Point d) {
    auto a=g.vertices();
    auto face=g.support(d);
    if(a.empty()) {assert(!face);return;}
    assert(face);
    auto [i,j]=*face;
    const int n=int(a.size());
    assert(0<=i && i<n && 0<=j && j<n);
    if(!d.x && !d.y) { assert(i==0 && j==0);return; }
    if(i!=j) assert(j==(i+1)%n);
    auto val=[&](int k){return W(a[k].x)*d.x+W(a[k].y)*d.y;};
    auto best=val(i);
    for(int k=0;k<n;++k) {
        assert(val(k)<=best);
        assert((val(k)==best)==(k==i || k==j));
    }
}
int main() {
    std::mt19937 rng(82053);
    for(int t=0;t<5500;++t) {
        std::vector<Point> p;
        for(unsigned n=rng()%45;n--;) {
            long long x=int(rng()%25)-12,y=int(rng()%25)-12;
            p.push_back({x,t%5==0?2*x:y});
        }
        Index g(p);
        auto h=jarvis(p);
        assert(std::equal(h.begin(),h.end(),g.vertices().begin(),g.vertices().end()));
        for(int i=0;i<28;++i) {
            Point q{int(rng()%51)-25,int(rng()%51)-25};
            assert(g.locate(q)==linear(h,q));
            support(g,{int(rng()%31)-15,int(rng()%31)-15});
        }
        for(std::size_t i=0;i<h.size();++i) {
            auto a=h[i],b=h[(i+1)%h.size()];
            assert(g.locate(a)==Loc::boundary);
            support(g,{b.y-a.y,a.x-b.x});
            Point mid{(a.x+b.x)/2,(a.y+b.y)/2};
            assert(g.locate(mid)==linear(h,mid));
        }
    }
    const auto max=Index::coordinate_limit;
    std::vector<Point> wide{{-max,-max},{max,-max},{max,max},{-max,max}};
    Index g(wide);
    for(auto x:{LLONG_MIN,-(1LL<<60),0LL,1LL<<60,LLONG_MAX})
        for(auto y:{LLONG_MIN,-(1LL<<60),0LL,1LL<<60,LLONG_MAX}) {
            Point p{x,y};
            assert(g.locate(p)==linear(wide,p));
            support(g,p);
        }
    {
        // Every parabola point is a hull vertex. The support identity
        // 2*k*x-x*x=k*k-(x-k)^2 gives a large independent query oracle.
        constexpr long long R=50000;
        std::vector<Point> a;
        for(long long x=-R;x<=R;++x) a.push_back({x,x*x});
        Index curve(std::move(a));
        assert(curve.vertices().size()==2*R+1);
        for(long long k=-R+1;k<R;++k) {
            auto v=curve.support({2*k,-1});
            auto e=curve.support({2*k+1,-1});
            assert(v && v->first==k+R && v->last==k+R);
            assert(e && e->first==k+R && e->last==k+R+1);
            assert(curve.locate({k,k*k})==Loc::boundary);
            assert(curve.locate({k,k*k+1})==Loc::inside);
            assert(curve.locate({k,k*k-1})==Loc::outside);
        }
    }
    bool rejected=false;
    try{Index bad({{LLONG_MIN,0}});}catch(const std::out_of_range&){rejected=true;}
    assert(rejected);
}
