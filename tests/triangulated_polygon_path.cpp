#include "../fast/geometry/TriangulatedPolygonPath.hpp"
#include "../daily/geometry/PolygonTriangulation.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using Index=eez::fast::TriangulatedPolygonPath;
using P=Index::Point;
using T=Index::Triangle;
using Poly=std::vector<P>;
using Tri=std::vector<T>;

struct Rat {
    std::uint64_t x,y;
    // Compare exactly by Euclidean division; no product of two denominators.
    bool operator<(Rat b) const {
        Rat a=*this;
        bool flip=false;
        for (;;) {
            if(a.x/a.y!=b.x/b.y) return flip ? a.x/a.y>b.x/b.y : a.x/a.y<b.x/b.y;
            a.x%=a.y;b.x%=b.y;
            if(!a.x || !b.x) return flip?bool(a.x)&&!b.x:!a.x&&bool(b.x);
            std::swap(a.x,a.y);std::swap(b.x,b.y);flip=!flip;
        }
    }
};
static std::int64_t wedge(P a,P b,P x) {
    return (a.x-x.x)*(b.y-x.y)-(a.y-x.y)*(b.x-x.x);
}
static bool covered(const Poly& p,const Tri& tr,P a,P b) {
    std::vector<std::pair<Rat,Rat>> pieces;
    for(auto face:tr) {
        if(wedge(p[face[0]],p[face[1]],p[face[2]])<0) std::swap(face[1],face[2]);
        Rat l{0,1},r{1,1};
        for(int i=0;i<3;++i) {
            const P u=p[face[i]],v=p[face[(i+1)%3]];
            const auto x=wedge(u,v,a),y=wedge(u,v,b);
            if(x<0 && y<0) {l={1,1};r={0,1};break;}
            if(x<0) {
                const auto neg=static_cast<std::uint64_t>(-x);
                l=std::max(l,Rat{neg,neg+static_cast<std::uint64_t>(y)});
            } else if(y<0) {
                const auto pos=static_cast<std::uint64_t>(x);
                r=std::min(r,Rat{pos,pos+static_cast<std::uint64_t>(-y)});
            }
        }
        if(!(r<l)) pieces.emplace_back(l,r);
    }
    std::sort(pieces.begin(),pieces.end(),[](const auto& x,const auto& y){return x.first<y.first;});
    Rat at{0,1};
    for(auto [l,r]:pieces) {
        if(at<l) return false;
        at=std::max(at,r);if(!(at<Rat{1,1})) return true;
    }
    return false;
}
static bool in_face(const Poly& p,T f,P x) {
    const auto z=wedge(p[f[0]],p[f[1]],p[f[2]]);
    for(int i=0;i<3;++i) {
        const auto w=wedge(p[f[i]],p[f[(i+1)%3]],x);
        if(z>0?w<0:w>0) return false;
    }
    return true;
}
static void validate(const Poly& p,const Tri& tr,const Index::Path& got,P a,P b,long double shortest) {
    assert(!got.points.empty() && got.points.front()==a && got.points.back()==b);
    assert(std::abs(got.length-shortest)<1e-12L*(shortest+1));
    long double measured=0;
    for(std::size_t i=1;i<got.points.size();++i) {
        const P u=got.points[i-1],v=got.points[i];
        assert(u!=v && covered(p,tr,u,v)); // independent exact clipping of every witness segment
        measured+=std::hypot(static_cast<long double>(u.x-v.x),static_cast<long double>(u.y-v.y));
    }
    assert(std::abs(measured-got.length)<1e-12L*(measured+1));
}
template<class E,class F> static void rejects(F check) {
    bool yes=false;try{check();}catch(const E&){yes=true;}assert(yes);
}
int main() {
    const Poly box{{0,0},{4,0},{4,4},{0,4}};const Tri pair{{0,1,2},{0,3,2}};
    const Index rect(box,pair);
    assert(!rect.locate_triangle({9,9}) && !rect.shortest_path({0,0},{9,9}));
    for(std::size_t a=0;a<2;++a) for(std::size_t b=0;b<2;++b)
        validate(box,pair,rect.shortest_path({0,0},{2,2},a,b),{0,0},{2,2},std::sqrt(8.L));
    rejects<std::invalid_argument>([&]{rect.shortest_path({1,3},{2,2},0,1);});
    rejects<std::out_of_range>([&]{rect.shortest_path({0,0},{2,2},2,0);});
    rejects<std::out_of_range>([&]{rect.locate_triangle({1000000001,0});});
    rejects<std::out_of_range>([&]{rect.shortest_path({0,0},{0,-1000000001});});
    rejects<std::invalid_argument>([&]{Index x(box,Tri{{0,1,2}});});
    rejects<std::out_of_range>([&]{Index x(box,Tri{{0,1,4},{0,2,3}});});
    rejects<std::invalid_argument>([&]{Index x(box,Tri{{1,1,2},{0,2,3}});});
    rejects<std::invalid_argument>([&]{Index x(box,Tri{{0,1,2},{0,1,2}});});
    rejects<std::invalid_argument>([&]{Index x(box,Tri{{0,1,2},{1,3,2}});});
    rejects<std::invalid_argument>([&]{Index x(Poly{{0,0},{4,0},{4,4},{0,0}},pair);});
    rejects<std::out_of_range>([&]{Index x(Poly{{0,0},{1000000001,0},{4,4},{0,4}},pair);});
    const auto lo=-1000000000,hi=1000000000;
    const Poly huge{{lo,lo},{hi,lo},{hi,hi},{lo,hi}};
    const Index big(huge,pair);
    validate(huge,pair,big.shortest_path({lo,0},{hi,0}).value(),{lo,0},{hi,0},2000000000.L);
    const Poly collinear{{0,0},{5,0},{10,0},{10,10},{0,10}};
    const Tri refined{{0,1,4},{1,2,3},{1,3,4}};
    const Index line(collinear,refined);
    for(auto a:collinear) for(auto b:collinear) {
        const auto expected=std::hypot(static_cast<long double>(a.x-b.x),static_cast<long double>(a.y-b.y));
        validate(collinear,refined,line.shortest_path(a,b).value(),a,b,expected);
    }

    std::mt19937 rng(8711249);
    for(int rep=0;rep<180;++rep) {
        Poly p;
        const int n=3+static_cast<int>(rng()%19);
        if(rep%4==0) {
            for(int i=0;i<n;++i) {
                const auto th=2*std::acos(-1.L)*i/n;
                const int r=50+static_cast<int>(rng()%200);
                p.push_back({std::llround(r*std::cos(th))*6,std::llround(r*std::sin(th))*6});
            }
        } else {
            std::vector<int> h(n);
            for(auto& x:h)x=static_cast<int>(rng()%30);
            for(int i=0;i<n;++i) p.push_back({6*i,6*h[i]});
            for(int i=n;i--;) p.push_back({6*i,6*(h[i]+1+static_cast<int>(rng()%5))});
        }
        if(rep%2) std::reverse(p.begin(),p.end());
        auto tr=eez::daily::triangulate_simple_polygon(p);std::shuffle(tr.begin(),tr.end(),rng);
        for(auto& f:tr) if(rng()%2) std::swap(f[0],f[1]);
        const Index g(p,tr);
        Poly cand=p;
        for(auto f:tr) {
            for(int j=0;j<3;++j) {
                const auto a=p[f[j]],b=p[f[(j+1)%3]];cand.push_back({(a.x+b.x)/2,(a.y+b.y)/2});
            }
            const auto a=p[f[0]],b=p[f[1]],c=p[f[2]];
            cand.push_back({(a.x+b.x+c.x)/3,(a.y+b.y+c.y)/3});
        }
        for(int i=0;i<14;++i) {
            const P a=cand[rng()%cand.size()],b=cand[rng()%cand.size()];
            const auto want=eez::daily::shortest_path_in_simple_polygon(p,a,b);
            const auto got=g.shortest_path(a,b);
            assert(want && got);
            validate(p,tr,*got,a,b,want->length);
            for(std::size_t j=0;j<tr.size();++j) if(in_face(p,tr[j],a))
                for(std::size_t k=0;k<tr.size();++k) if(in_face(p,tr[k],b))
                    validate(p,tr,g.shortest_path(a,b,j,k),a,b,want->length);
        }
    }
    // Long strip with all boundary vertices, linear storage and no recursive traversal.
    const int n=15000;
    Poly strip;Tri tr;
    for(int i=0;i<n;++i) strip.push_back({i*4,i%2?0:10});
    for(int i=n;i--;) strip.push_back({i*4,(i%2?0:10)+3});
    for(int i=0;i<n-1;++i) {
        const auto a=static_cast<std::size_t>(i),b=static_cast<std::size_t>(2*n-1-i);
        tr.push_back({a,a+1,b});tr.push_back({a+1,b,b-1});
    }
    const Index many(strip,tr);
    const P s=strip.front(),t=strip[n-1];
    const auto ans=many.shortest_path(s,t,0,tr.size()-1);
    assert(ans.points.front()==s && ans.points.back()==t && ans.points.size()>=static_cast<std::size_t>(n-1));
}
