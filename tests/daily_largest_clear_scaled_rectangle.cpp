#include "../daily/geometry/LargestClearScaledRectangle.hpp"
#include <cassert>
#include <limits>
#include <random>

using namespace eez::daily;
using I=std::int64_t;
using U=std::uint32_t;
using Boxes=std::vector<ClearRectangleBox>;

static bool clear(ClearRectangleBox box,ClearRectangleBox p,const Boxes& obs) {
    if (p.low.x<box.low.x || p.low.y<box.low.y || p.high.x>box.high.x || p.high.y>box.high.y)
        return false;
    if (p.low.x==p.high.x || p.low.y==p.high.y) return true;
    for (const auto a:obs) {
        const bool x=a.high.x>p.low.x && a.low.x<p.high.x;
        const bool y=a.high.y>p.low.y && a.low.y<p.high.y;
        if (x && y) return false;
    }
    return true;
}

static bool brute(ClearRectangleBox box,const Boxes& obs,I w,I h) {
    for (auto x=box.low.x;x+w<=box.high.x;++x)
        for (auto y=box.low.y;y+h<=box.high.y;++y)
            if (clear(box,{ {x,y},{x+w,y+h} },obs)) return true;
    return false;
}

static void verify(ClearRectangleBox box,const Boxes& obs,U w,U h) {
    U best=0;
    for (U k=1;I(k)*w<=box.high.x-box.low.x && I(k)*h<=box.high.y-box.low.y;++k)
        if (brute(box,obs,I(k)*w,I(k)*h)) best=k;
    const auto got=largest_clear_scaled_rectangle(box,obs,w,h);
    assert(got.scale==best && clear(box,got.rectangle,obs));
    assert(got.rectangle.high.x-got.rectangle.low.x==I(best)*w);
    assert(got.rectangle.high.y-got.rectangle.low.y==I(best)*h);
}
static void fixed(ClearRectangleBox box,const Boxes& obs,U w,U h) {
    const auto got=place_clear_rectangle(box,obs,w,h);
    assert(got.has_value()==brute(box,obs,w,h));
    if (got) {
        assert(clear(box,*got,obs));
        assert(got->high.x-got->low.x==w && got->high.y-got->low.y==h);
    }
}

int main() {
    const ClearRectangleBox small{ {0,0},{4,4} };
    verify(small,{{ {2,2},{2,2} }},1,1);
    verify(small,{{ {2,1},{2,3} }},2,1);
    verify(small,{{ {1,2},{3,2} }},1,2);
    verify(small,{small},1,1);
    verify(small,{{ {-1,0},{0,4} }},1,1);
    for (unsigned mask=0;mask<(1U<<9);++mask) {
        Boxes obs;
        for (int i=0;i<9;++i) if ((mask>>i)&1) obs.push_back({ {i/3+1,i%3+1},{i/3+1,i%3+1} });
        for (U w=1;w<=4;++w) for (U h=1;h<=4;++h) {
            verify(small,obs,w,h);
            fixed(small,obs,w,h);
        }
    }

    std::mt19937 rng(72277);
    for (int i=0;i<17500;++i) {
        const auto r=[&]() {return I(rng()%19)-9;};
        auto a=r(),b=r(),c=r(),d=r();
        const ClearRectangleBox box{ {std::min(a,b),std::min(c,d)},{std::max(a,b),std::max(c,d)} };
        Boxes obs(rng()%14);
        for (auto& z:obs) {
            a=r();b=r();c=r();d=r();
            if (i%4==0) b=a;
            if (i%3==0) d=c;
            z={ {std::min(a,b),std::min(c,d)},{std::max(a,b),std::max(c,d)} };
        }
        verify(box,obs,1+rng()%8,1+rng()%8);
        verify(box,obs,1,1);
        fixed(box,obs,1+rng()%15,1+rng()%15);
    }
    constexpr I v=1000000000;
    const ClearRectangleBox wide{ {-v,-v},{v,v} };
    const auto p=largest_clear_scaled_rectangle(wide,Boxes{{ {0,0},{0,0} }});
    assert(p.scale==v);
    const auto q=largest_clear_scaled_rectangle(wide,Boxes{{ {-v,-1},{v,-1} }});
    assert(q.scale==v+1);
    const auto empty=largest_clear_scaled_rectangle(wide,{});
    assert(empty.scale==2*v);
    assert(!place_clear_rectangle(wide,{},std::numeric_limits<U>::max(),1));
    bool threw=false;
    try { (void)largest_clear_scaled_rectangle(small,{},0,1); }
    catch(const std::invalid_argument&) {threw=true;}
    assert(threw);
}
