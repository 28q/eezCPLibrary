#include "../daily/math/MixedRadixGrayCode.hpp"
#include <cassert>
#include <limits>
#include <random>

using namespace eez::daily;
using U=std::uint64_t;
using V=std::vector<U>;

static std::vector<V> reflected(const V& radices) {
    std::vector<V> result(1);
    for (const auto r:radices) {
        const auto lower=std::move(result);
        result.clear();
        for (U d=0;d<r;++d)
            for (std::size_t i=0;i<lower.size();++i) {
                auto x=lower[d%2?lower.size()-1-i:i];
                x.push_back(d);
                result.push_back(std::move(x));
            }
    }
    return result;
}

int main() {
    std::mt19937 rng(996178);
    U count=0;
    for (unsigned trial=0;trial<2500;++trial) {
        V radices(rng()%7);
        for (auto& x:radices) x=1+rng()%5;
        const MixedRadixGrayCode plan(radices);
        const auto oracle=reflected(radices);
        assert(plan.size()==oracle.size());
        auto cursor=plan.cursor();
        for (U i=0;i<oracle.size();++i) {
            ++count;
            assert(cursor.digits()==oracle[i]);
            assert(plan.kth(i)==oracle[i]&&plan.rank_of(oracle[i])==i);
            const auto next=cursor.next();
            if (i+1==oracle.size()) assert(!next);
            else {
                assert(next&&next->before==oracle[i][next->index]&&next->after==oracle[i+1][next->index]);
                assert(next->before+1==next->after||next->after+1==next->before);
                for (std::size_t j=0;j<radices.size();++j)
                    if (j!=next->index) assert(oracle[i][j]==oracle[i+1][j]);
            }
        }
        assert(!cursor.next()&&!plan.kth(oracle.size()));
    }
    assert(count>300000);
    const auto max=std::numeric_limits<U>::max();
    const MixedRadixGrayCode exact({U{1}<<63,2});
    assert(!exact.size()&&exact.kth(max)==V({0,1})&&exact.rank_of(V{0,1})==max);
    const MixedRadixGrayCode wide({max,max,max,2,3});
    assert(!wide.size()&&wide.kth(max)==V({max-1,1,0,0,0}));
    assert(wide.rank_of(V{max-1,1,0,0,0})==max);
    assert(!wide.rank_of(V{0,0,1,0,0}));
    assert(!wide.rank_of(V{max,0,0,0,0}));
    std::mt19937_64 wide_rng(8267154);
    for (int z=0;z<5000;++z) {
        V radices;
        for (int i=0;i<8;++i) radices.push_back(wide_rng()|1);
        const MixedRadixGrayCode plan(radices);
        const auto k=wide_rng();
        const auto tuple=plan.kth(k);
        assert(tuple&&plan.rank_of(*tuple)==k);
    }
    const MixedRadixGrayCode singleton({1,1,1});
    auto cursor=singleton.cursor();
    assert(cursor.digits()==V(3)&&!cursor.next()&&!cursor.next());
    try { (void)MixedRadixGrayCode({1,0});assert(false); }
    catch (const std::invalid_argument&) {}
}
