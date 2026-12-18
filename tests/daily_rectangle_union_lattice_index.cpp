#include "../daily/geometry/RectangleUnionLatticeIndex.hpp"
#include <cassert>
#include <random>
using R=eez::daily::RectangleUnionLatticeIndex;
using I=R::I;
using U=R::U;
void check(const std::vector<R::Rectangle>& rect) {
    const R index(rect);
    std::vector<R::Point> points;
    for (I x=-7;x<=7;++x) for (I y=-7;y<=7;++y)
        if (std::any_of(rect.begin(),rect.end(),[&](auto b){
                return b.xl<=x && x<b.xr && b.yl<=y && y<b.yr;
            })) points.emplace_back(x,y);
    assert(index.size()==points.size());
    for (U k=0;k<points.size();++k) {
        auto q=index.kth(k);
        assert(q==points[k] && index.rank(q->first,q->second)==k);
    }
    assert(!index.kth(points.size()));
    for (I x=-8;x<=8;++x) for (I y=-8;y<=8;++y) {
        auto p=R::Point{x,y};
        auto it=std::lower_bound(points.begin(),points.end(),p);
        assert(index.contains(x,y)==(it!=points.end() && *it==p));
        assert(index.rank(x,y)==U(it-points.begin()));
    }
}
int main() {
    std::mt19937 rng(9145);
    for (int i=0;i<3850;++i) {
        std::vector<R::Rectangle> r(rng()%18);
        for (auto& b:r) {
            I x=int(rng()%11)-5,y=int(rng()%11)-5;
            b={x,x+int(rng()%4),y,y+int(rng()%4)};
            if (&b!=r.data() && rng()%7==0) b=r.front();
        }
        check(r);
    }
    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    constexpr U max=std::numeric_limits<U>::max();
    const R::Rectangle wide[]={{lo,hi,0,1}};
    const R row(wide);
    assert(row.size()==max && row.kth(0)==R::Point(lo,0) && row.kth(max-1)==R::Point(hi-1,0));
    assert(row.rank(hi,lo)==max && row.contains(hi-1,0) && !row.contains(hi,0));
    const R::Rectangle tall[]={{-1,0,lo,hi}};
    const R column(tall);
    assert(column.size()==max && column.kth(max-1)==R::Point(-1,hi-1) && column.rank(-1,hi)==max);
    const R::Rectangle overflow[]={{lo,hi,0,1},{0,1,10,11}};
    try { R bad(overflow); assert(false); } catch (const std::overflow_error&) {}
    std::vector<R::Rectangle> large(30000);
    for (int i=0;i<30000;++i) large[i]={2*i,2*i+1,i,i+2};
    const R sparse(large);
    assert(sparse.size()==60000 && sparse.kth(59998)==R::Point(59998,29999));
    assert(sparse.rank(59997,0)==59998 && sparse.rank(59998,30000)==59999);
}
