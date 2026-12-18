#include "../daily/geometry/DiskRangeAddPoints.hpp"
#include <cassert>
#include <functional>
#include <limits>
#include <random>
#include <vector>
using namespace eez::daily;
using I=std::int64_t;

int main() {
    std::mt19937 rng(3885);
    for (int t=0;t<2800;++t) {
        std::vector<IntPoint> points(rng()%85);
        for (auto& p:points) p={int(rng()%23)-11,int(rng()%23)-11};
        DiskRangeAddPoints kd(points,I(0),std::plus<>{});
        std::vector<I> a(points.size(),0);
        for (int q=0;q<55;++q) {
            IntPoint c{int(rng()%31)-15,int(rng()%31)-15};
            const I s = (q%9==0 ? 0 : rng()%222);
            const I w = int(rng()%40)-20;
            kd.add_disk(c,s,w);
            for (std::size_t i=0;i<a.size();++i) {
                const auto x=points[i].x-c.x,y=points[i].y-c.y;
                if (x*x+y*y<=s) a[i]+=w;
            }
            if (!a.empty()) {
                auto i=rng()%a.size();
                assert(kd.value(i)==a[i]);
            }
            if (q%9==0) assert(kd.values()==a);
        }
        assert(kd.values()==a);
    }
    constexpr I b=1000000000;
    const IntPoint p[]={{-b,-b},{b,b},{b,b},{0,0},{-b,b},{b,-b}};
    auto max_op=[](int a,int b) { return a>b?a:b; };
    DiskRangeAddPoints kd(p,0,max_op);
    kd.add_disk({-b,-b},8*b*b-1,3);
    kd.add_disk({b,b},0,2);
    assert(kd.values()==std::vector<int>({3,2,2,3,3,3}));
    kd.add_disk({-b,-b},8*b*b,5);
    assert(kd.values()==std::vector<int>(6,5));
    try {
        kd.add_disk({b+1,0},0,100); assert(false);
    } catch (const std::out_of_range&) {}
    try {
        kd.add_disk({0,0},-1,100); assert(false);
    } catch (const std::invalid_argument&) {}
    assert(kd.values()==std::vector<int>(6,5));
    std::vector<IntPoint> big(200001);
    for (int i=0;i<200001;++i) big[i]={i,0};
    DiskRangeAddPoints all(big,I(0),std::plus<>{});
    for (int q=0;q<100000;++q) {
        all.add_disk({0,0},std::numeric_limits<I>::max(),1);
        all.add_disk({-1,0},0,-5);
    }
    all.add_disk({100000,0},1000000,7);
    const auto answer=all.values();
    for (int i=0;i<200001;++i)
        assert(answer[i]==100000+(99000<=i && i<=101000?7:0));
}
