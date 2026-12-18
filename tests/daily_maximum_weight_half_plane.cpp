#include "../daily/geometry/MaximumWeightHalfPlane.hpp"
#include <cassert>
#include <numeric>
#include <random>
#include <vector>
using namespace eez::daily;
using I=std::int64_t;

void check(const std::vector<HalfPlaneWeightPoint>& p,const std::vector<IntPoint>& directions) {
    const auto a=maximum_weight_half_plane(p),b=maximum_weight_half_plane(p,HalfPlaneEmptyPolicy::allow_empty);
    if (p.empty()) { assert(!a && !b); return; }
    auto best=std::numeric_limits<I>::min();
    for (auto q:p) for (auto d:directions) {
        I sum=0;
        for (auto z:p) if (d.x*(z.point.y-q.point.y)>=d.y*(z.point.x-q.point.x)) sum+=z.weight;
        best=std::max(best,sum);
    }
    assert(a && a->sum==best && bool(b)==(best>=0));
    if (b) assert(b->sum==best);
    I total=0;
    bool has=false;
    for (auto z:p) {
        // 1/1000 CCW rotation by tan(angle) in the small-grid test domain.
        const auto d=a->direction;
        const I x=z.point.x-a->pivot.x,y=z.point.y-a->pivot.y;
        const I dx=1000*d.x-(a->after?d.y:0),dy=1000*d.y+(a->after?d.x:0);
        const bool in=dx*y>=dy*x;
        assert(a->contains(z.point)==in);
        if (in) { total+=z.weight; has=true; }
    }
    assert(total==best && has);
}
int main() {
    std::vector<IntPoint> dirs;
    for (int x=-12;x<=12;++x) for (int y=-12;y<=12;++y)
        if (std::gcd(x,y)==1) dirs.push_back({x,y});
    std::mt19937 rng(4791);
    for (int t=0;t<1700;++t) {
        std::vector<HalfPlaneWeightPoint> p(rng()%15);
        for (auto& a:p) a={ {int(rng()%7)-3,int(rng()%7)-3},int(rng()%21)-10 };
        check(p,dirs);
    }
    const std::vector<HalfPlaneWeightPoint> opposite={{{0,0},6},{{1,0},-8},
        {{-1,0},-8},{{0,1},7},{{0,-1},-8},{{2,0},4}};
    check(opposite,dirs);
    constexpr I c=1000000000,lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();
    const HalfPlaneWeightPoint extreme[] = { {{-c,-c},lo},{{-c,c},0},{{c,-c},0},{{c,c},hi} };
    const auto high=maximum_weight_half_plane(extreme);
    assert(high && high->sum==hi && high->contains({c,c}) && !high->contains({-c,-c}));
    const HalfPlaneWeightPoint low[] = { {{0,0},lo} };
    assert(maximum_weight_half_plane(low)->sum==lo);
    assert(!maximum_weight_half_plane(low,HalfPlaneEmptyPolicy::allow_empty));
    const HalfPlaneWeightPoint over[] = { {{0,0},lo},{{1,0},-1} };
    try { maximum_weight_half_plane(over); assert(false); } catch (const std::overflow_error&) {}
    std::vector<HalfPlaneWeightPoint> big;
    for (int i=0;i<1500;++i) big.push_back({ {i,i*i},1 });
    assert(maximum_weight_half_plane(big)->sum==1500);
}
