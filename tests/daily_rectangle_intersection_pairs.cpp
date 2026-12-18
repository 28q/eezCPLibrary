#include "../daily/geometry/RectangleIntersectionPairs.hpp"
#include <cassert>
#include <limits>
#include <random>
#include <vector>

using namespace eez::daily;
using P=std::pair<std::size_t,std::size_t>;
void check(const std::vector<IntersectionRectangle>& r,bool strict) {
    std::vector<P> want, got;
    for (std::size_t i=0;i<r.size();++i) for (auto j=i+1;j<r.size();++j) {
        auto xl=std::max(r[i].xl,r[j].xl), xr=std::min(r[i].xr,r[j].xr);
        auto yl=std::max(r[i].yl,r[j].yl), yr=std::min(r[i].yr,r[j].yr);
        if (strict ? (xl<xr && yl<yr) : (xl<=xr && yl<=yr)) want.emplace_back(i,j);
    }
    const auto mode=strict?RectangleIntersectionMode::positive_area:RectangleIntersectionMode::closed;
    assert(enumerate_rectangle_intersections(r,[&](auto i,auto j){got.emplace_back(i,j);},mode));
    std::sort(got.begin(),got.end());
    assert(got==want);
    if (!want.empty()) {
        int calls=0;
        assert(!enumerate_rectangle_intersections(r,[&](auto i,auto j) {
            assert(std::binary_search(want.begin(),want.end(),P(i,j)));
            ++calls;
            return false;
        },mode));
        assert(calls==1);
    }
}
int main() {
    std::mt19937 rng(641);
    for (int t=0;t<4600;++t) {
        std::vector<IntersectionRectangle> boxes(rng()%40);
        for (auto& b:boxes) {
            int x=int(rng()%15)-7,y=int(rng()%15)-7;
            b={x,x+int(rng()%7),y,y+int(rng()%7)};
        }
        check(boxes,false); check(boxes,true);
    }
    const auto lo=std::numeric_limits<std::int64_t>::min(),hi=std::numeric_limits<std::int64_t>::max();
    const std::vector<IntersectionRectangle> extreme={
        {lo,lo,lo,lo},{lo,hi,lo,hi},{lo,hi,lo,hi},{hi,hi,hi,hi},{lo,lo,hi,hi},
        {lo,hi,lo,lo},{lo,hi,hi,hi},{hi,hi,lo,hi},{lo,hi,-1,1}};
    check(extreme,false); check(extreme,true);
    std::vector<IntersectionRectangle> disjoint(200000);
    for (int i=0;i<200000;++i) disjoint[i]={0,1,i*2,i*2+1};
    assert(enumerate_rectangle_intersections(disjoint,[](auto,auto){assert(false);}));
    const std::vector<IntersectionRectangle> dense(200000,{0,1,0,1});
    int seen=0;
    assert(!enumerate_rectangle_intersections(dense,[&](auto,auto){return ++seen<2000;}));
    assert(seen==2000);
    const std::vector<IntersectionRectangle> bad={{1,0,0,1}};
    try { enumerate_rectangle_intersections(bad,[](auto,auto){}); assert(false); }
    catch (const std::invalid_argument&) {}
}
