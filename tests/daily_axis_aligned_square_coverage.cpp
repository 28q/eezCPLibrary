#include "../daily/geometry/AxisAlignedSquareCoverage.hpp"
#include <cassert>
#include <random>
#include <vector>
using S=eez::daily::AxisAlignedSquareCoverage;

std::size_t inside(const std::vector<S::Point>& p,S::Square s) {
    std::size_t cnt=0;
    for (auto z:p) if (z.x>=s.x && z.y>=s.y &&
        S::U(z.x)-S::U(s.x)<=s.side && S::U(z.y)-S::U(s.y)<=s.side) ++cnt;
    return cnt;
}
std::size_t brute(const std::vector<S::Point>& p,S::U d) {
    std::size_t best=0;
    for (auto x:p) for (auto y:p) best=std::max(best,inside(p,{x.x,y.y,d,0}));
    return best;
}
int main() {
    std::mt19937 rnd(721);
    for (int t=0;t<3000;++t) {
        std::vector<S::Point> p(rnd()%14);
        for (auto& z:p) z={int(rnd()%13)-6,int(rnd()%13)-6};
        const S index(p);
        std::vector<std::size_t> expected;
        for (S::U d=0;d<=12;++d) {
            const auto got=index.max_covered(d);
            expected.push_back(brute(p,d));
            assert(got.side==d && got.count==expected.back() && inside(p,got)==got.count);
        }
        for (std::size_t k=0;k<=p.size();++k) {
            const auto ans=index.minimum_cover(k);
            const auto d=std::lower_bound(expected.begin(),expected.end(),k)-expected.begin();
            assert(ans && ans->side==S::U(d) && ans->count==expected[d]);
            assert(inside(p,*ans)==ans->count);
        }
        assert(!index.minimum_cover(p.size()+1));
    }
    constexpr auto lo=std::numeric_limits<S::I>::min(),hi=std::numeric_limits<S::I>::max();
    const std::vector<S::Point> wide={{lo,lo},{hi,hi},{hi,hi},{lo,hi},{0,0}};
    const S w(wide);
    const auto greatest=std::numeric_limits<S::U>::max();
    assert(w.minimum_cover(2)->side==0);
    assert(w.max_covered(greatest-1).count==3);
    const auto all=w.minimum_cover(wide.size());
    assert(all && all->side==greatest && inside(wide,*all)==wide.size());
    std::vector<S::Point> line(200000);
    for (int i=0;i<200000;++i) line[i]={i,2*i};
    const S big(line);
    const auto q=big.minimum_cover(88889);
    assert(q && q->side==177776 && q->count==88889 && inside(line,*q)==q->count);
}
