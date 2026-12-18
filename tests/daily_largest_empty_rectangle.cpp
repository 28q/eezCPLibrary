#include "../daily/geometry/LargestEmptyRectangle.hpp"
#include <cassert>
#include <random>
using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;

bool empty(EmptyRectangleBox a,std::span<const EmptyRectanglePoint> p) {
    for (auto [x,y]:p) if (a.xl<x && x<a.xr && a.yl<y && y<a.yr) return false;
    return true;
}
void check(EmptyRectangleBox box,const std::vector<EmptyRectanglePoint>& p) {
    U best=0;
    for (I l=box.xl;l<=box.xr;++l) for (I r=l;r<=box.xr;++r)
        for (I b=box.yl;b<=box.yr;++b) for (I t=b;t<=box.yr;++t)
            if (empty({l,r,b,t},p)) best=std::max(best,U((r-l)*(t-b)));
    const auto sol=largest_empty_rectangle(box,p);
    const auto [l,r,b,t]=sol.box;
    assert(sol.area==best && U((r-l)*(t-b))==best && empty(sol.box,p));
    assert(box.xl<=l && l<=r && r<=box.xr && box.yl<=b && b<=t && t<=box.yr);
}
int main() {
    for (unsigned mask=0;mask<(1U<<9);++mask) {
        std::vector<EmptyRectanglePoint> p;
        for (int k=0;k<9;++k) if ((mask>>k)&1U) p.push_back({k/3+1,k%3+1});
        check({0,4,0,4},p);
    }
    std::mt19937 rng(8997);
    for (int i=0;i<3300;++i) {
        const int w=rng()%10,h=rng()%10;
        std::vector<EmptyRectanglePoint> p(rng()%22);
        for (auto& v:p) v={int(rng()%(w+1))-3,int(rng()%(h+1))-4};
        check({-3,w-3,-4,h-4},p);
    }
    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    const EmptyRectanglePoint boundary[]={{0,1},{hi,0},{lo,1}};
    assert(largest_empty_rectangle({lo,hi,0,1},boundary).area==std::numeric_limits<U>::max());
    try { largest_empty_rectangle({lo,hi,0,2},boundary); assert(false); }
    catch (const std::overflow_error&) {}
    try { largest_empty_rectangle({lo,-1,0,1},boundary); assert(false); }
    catch (const std::invalid_argument&) {}
    std::vector<EmptyRectanglePoint> big(100000);
    for (int i=0;i<100000;++i) big[i]={i+1,10};
    assert(largest_empty_rectangle({0,100001,0,20},big).area==1000010);
}
