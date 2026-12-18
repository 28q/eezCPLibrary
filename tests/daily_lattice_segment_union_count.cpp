#include "../daily/geometry/LatticeSegmentUnionCount.hpp"
#include <cassert>
#include <random>
using namespace eez::daily;
using I=std::int64_t;

int main() {
    const LatticeSegment a[]={
        {{0,0},{4,4}},{{-1,5},{4,0}},{{4,0},{4,4}},{{5,2},{11,2}},{{6,1},{6,7}},
        {{5,6},{11,6}},{{10,1},{10,7}},{{7,0},{9,8}},{{10,-1},{11,-1}}};
    const LatticeSegment b[]={
        {{-1,2},{1,2}},{{-1,0},{1,0}},{{-1,0},{0,3}},{{0,3},{1,0}}};
    assert(lattice_segment_union_count(a)==42);
    assert(lattice_segment_union_count(b)==7);
    std::mt19937 rng(482001);
    for (int t=0;t<4300;++t) {
        std::vector<LatticeSegment> p(rng()%24);
        for (auto& s:p) {
            s={{int(rng()%15)-7,int(rng()%15)-7},{int(rng()%15)-7,int(rng()%15)-7}};
            if (rng()%5==0) s.b=s.a;
            if (&s!=p.data() && rng()%6==0) s=p.front();
        }
        std::uint64_t want=0;
        for (I x=-7;x<=7;++x) for (I y=-7;y<=7;++y) {
            bool ok=false;
            for (auto s:p) {
                const auto dx=s.b.x-s.a.x,dy=s.b.y-s.a.y;
                if ((x-s.a.x)*dy==(y-s.a.y)*dx &&
                    std::min(s.a.x,s.b.x)<=x && x<=std::max(s.a.x,s.b.x) &&
                    std::min(s.a.y,s.b.y)<=y && y<=std::max(s.a.y,s.b.y)) { ok=true; break; }
            }
            want+=ok;
        }
        assert(lattice_segment_union_count(p)==want);
    }
    constexpr I c=1000000000;
    const LatticeSegment wide[]={
        {{-c,-c},{c,c}},{{-c,c},{c,-c}},{{0,-c},{0,c}},{{-c,0},{c,0}},
        {{0,0},{c,0}},{{3,0},{3,0}},{{0,0},{0,0}}};
    assert(lattice_segment_union_count(wide)==8000000001ULL);
    const LatticeSegment noninteger[]={{{-c,0},{c,1}},{{0,-c},{0,c}}};
    assert(lattice_segment_union_count(noninteger)==2000000003ULL);
    std::vector<LatticeSegment> grid;
    for (int i=0;i<600;++i) {
        grid.push_back({{0,i},{599,i}});
        grid.push_back({{i,0},{i,599}});
    }
    assert(lattice_segment_union_count(grid)==360000);
}
