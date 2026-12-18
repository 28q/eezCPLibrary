#include "../daily/math/WeightedReservoir.hpp"
#include <array>
#include <cassert>
#include <limits>
#include <random>

using namespace eez::daily;
using U=std::uint64_t;
using R=long double;

int main() {
    std::mt19937_64 rng(9698358);
    for (unsigned z=0;z<3500;++z) {
        const unsigned k=rng()%47,n=rng()%96;
        WeightedReservoir single(k),left(k),right(k),third(k);
        std::vector<std::pair<R,U>> priorities;
        for (U i=0;i<n;++i) {
            const R w=rng()%120;
            const R unit=(1+rng()%99999)/100000.L;
            single.consider(i,w,unit);
            (i%3==0?left:i%3==1?right:third).consider(i,w,unit);
            if (w) priorities.emplace_back(-std::log(unit)/w,i);
        }
        std::sort(priorities.begin(),priorities.end());
        std::vector<U> oracle;
        for (unsigned j=0;j<k&&j<priorities.size();++j) oracle.push_back(priorities[j].second);
        left.merge(right);
        left.merge(third);
        assert(left.size()==oracle.size()&&left.ordered_ids()==oracle&&single.ordered_ids()==oracle);
    }
    WeightedReservoir tiny(2);
    const R largest=std::numeric_limits<R>::max(),smallest=std::numeric_limits<R>::denorm_min();
    tiny.consider(7,smallest,0.25L);
    tiny.consider(8,largest,0.25L);
    tiny.consider(9,1,0.25L);
    assert((tiny.ordered_ids()==std::vector<U>{8,9}));
    WeightedReservoir ties(3),part(3);
    ties.consider(5,8,0.5L);ties.consider(3,8,0.5L);ties.consider(4,8,0.5L);
    part.consider(0,8,0.5L);part.consider(7,8,0.5L);
    ties.merge(part);
    assert((ties.ordered_ids()==std::vector<U>{0,3,4}));
    try { ties.merge(ties);assert(false); }
    catch (const std::invalid_argument&) {}
    try { ties.merge(WeightedReservoir(4));assert(false); }
    catch (const std::invalid_argument&) {}
    try { ties.consider(11,3,1);assert(false); }
    catch (const std::invalid_argument&) {}
    try { ties.sample(11,-1,rng);assert(false); }
    catch (const std::invalid_argument&) {}

    // Successive-draw probability for ordered i,j is w_i/W * w_j/(W-w_i).
    std::array<std::array<unsigned,3>,3> counts{};
    const std::array<R,3> w{1,3,6};
    constexpr int trials=160000;
    for (int z=0;z<trials;++z) {
        WeightedReservoir sample(2);
        for (U i=0;i<w.size();++i) sample.sample(i,w[i],rng);
        const auto ids=sample.ordered_ids();
        assert(ids.size()==2&&ids[0]!=ids[1]);
        ++counts[ids[0]][ids[1]];
    }
    for (unsigned i=0;i<3;++i) for (unsigned j=0;j<3;++j) if (i!=j) {
        const auto expected=w[i]*w[j]/(10*(10-w[i]));
        assert(std::abs(static_cast<R>(counts[i][j])/trials-expected)<0.007L);
    }
}
