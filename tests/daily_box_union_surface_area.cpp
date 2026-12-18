#include "../daily/geometry/BoxUnionSurfaceArea.hpp"
#include <cassert>
#include <random>
#include <set>
using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;
U brute(std::span<const AxisAlignedBox3> boxes) {
    std::set<std::array<I,3>> cells;
    for (auto [xl,xr,yl,yr,zl,zr]:boxes)
        for (I x=xl;x<xr;++x) for (I y=yl;y<yr;++y) for (I z=zl;z<zr;++z) cells.insert({x,y,z});
    U area=0;
    for (auto p:cells) for (int axis=0;axis<3;++axis) for (I d:{-1,1}) {
        auto q=p; q[axis]+=d;
        area+=!cells.contains(q);
    }
    return area;
}
int main() {
    const AxisAlignedBox3 shell[]={
        {0,1,0,3,0,3},{2,3,0,3,0,3},{1,2,0,1,0,3},{1,2,2,3,0,3},{1,2,1,2,0,1},{1,2,1,2,2,3}};
    assert(box_union_surface_area(shell)==60);
    std::mt19937 rng(22931);
    for (int i=0;i<3650;++i) {
        std::vector<AxisAlignedBox3> boxes(rng()%17);
        for (auto& b:boxes) {
            I x=int(rng()%8)-4,y=int(rng()%8)-4,z=int(rng()%8)-4;
            b={x,x+int(rng()%4),y,y+int(rng()%4),z,z+int(rng()%4)};
            if (&b!=boxes.data() && rng()%5==0) b=boxes.front();
        }
        assert(box_union_surface_area(boxes)==brute(boxes));
    }
    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max(),w=(I{1}<<62)-1;
    const AxisAlignedBox3 giant[]={{lo,lo+w,hi-1,hi,lo,lo+1}};
    assert(box_union_surface_area(giant)==std::numeric_limits<U>::max()-1);
    const AxisAlignedBox3 overflow[]={{lo,lo+w+1,hi-1,hi,lo,lo+1}};
    try { box_union_surface_area(overflow); assert(false); } catch (const std::overflow_error&) {}
    const AxisAlignedBox3 invalid[]={{1,0,0,0,0,0}};
    try { box_union_surface_area(invalid); assert(false); } catch (const std::invalid_argument&) {}
    std::vector<AxisAlignedBox3> stacked;
    for (int i=0;i<650;++i) stacked.push_back({0,1,0,1,i,i+1});
    assert(box_union_surface_area(stacked)==2602);
}
