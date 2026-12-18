#include "../daily/geometry/SparseMaximumWeightRectangle.hpp"
#include <cassert>
#include <random>
using namespace eez::daily;
using I=std::int64_t;
void check(std::span<const RectangleWeightPoint> p) {
    auto a=sparse_maximum_weight_rectangle(p);
    auto b=sparse_maximum_weight_rectangle(p,RectangleEmptyPolicy::allow_empty);
    if (p.empty()) { assert(!a && !b); return; }
    I best=std::numeric_limits<I>::min();
    for (auto x:p) for (auto X:p) if (x.x<=X.x)
        for (auto y:p) for (auto Y:p) if (y.y<=Y.y) {
            I sum=0;
            bool hit=false;
            for (auto z:p) if (x.x<=z.x && z.x<=X.x && y.y<=z.y && z.y<=Y.y)
                { sum+=z.weight; hit=true; }
            if (hit) best=std::max(best,sum);
        }
    assert(a && a->sum==best);
    assert(bool(b)==(best>=0));
    if (b) assert(b->sum==best);
    I sum=0;
    bool hit=false;
    for (auto z:p) if (a->xmin<=z.x && z.x<=a->xmax && a->ymin<=z.y && z.y<=a->ymax)
        { sum+=z.weight; hit=true; }
    assert(hit && sum==best);
}
int main() {
    std::mt19937 gen(58002);
    for (int t=0;t<3800;++t) {
        std::vector<RectangleWeightPoint> p(gen()%10);
        for (auto& pt:p) pt={int(gen()%(t%2==0 ? 2:7))-2,int(gen()%(t%2==0 ? 7:2))-2,int(gen()%11)-5};
        check(p);
    }
    auto lb=std::numeric_limits<I>::min(),ub=std::numeric_limits<I>::max();
    RectangleWeightPoint wide[]={{lb,ub,lb},{ub,lb,ub},{0,ub,0}};
    check(wide);
    check(std::span(wide,1));
    RectangleWeightPoint overflow[]={{0,0,lb},{1,1,-1}};
    try { sparse_maximum_weight_rectangle(overflow); assert(false); }
    catch (const std::overflow_error&) {}
    overflow[0].weight=ub; overflow[1].weight=1;
    try { sparse_maximum_weight_rectangle(overflow); assert(false); }
    catch (const std::overflow_error&) {}
    std::vector<RectangleWeightPoint> sparse(80000);
    for (int i=0;i<80000;++i) sparse[i]={i,4*(i%4),i%4<2?1:-1};
    auto a=sparse_maximum_weight_rectangle(sparse);
    assert(a && a->sum==40000);
}
