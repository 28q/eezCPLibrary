#include "../daily/algorithm/SubarraySumIndex.hpp"
#include "../daily/dp/IntervalSumPartitionCount.hpp"
#include "../daily/dp/RollbackSubsetSum.hpp"
#include "../daily/optimization/BoundedLengthMaxSubarray.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <tuple>
#include <vector>

using namespace eez::daily;
using I = std::int64_t;
using U = std::uint64_t;

int main() {
    std::mt19937 rng(202001);
    for (int z = 0; z < 800; ++z) {
        const auto w = rng()%220;
        RollbackSubsetSum state(w);
        std::vector<std::vector<bool>> past(1, std::vector<bool>(w+1));
        past[0][0] = true;
        for (int i = 0; i < 65; ++i) {
            if (past.size() > 1 && rng()%3 == 0) {
                auto x = rng()%past.size();
                state.rollback(x);
                past.resize(x+1);
            } else {
                auto x = rng()%260;
                state.push(x);
                auto expected = past.back();
                for (std::size_t j = x; j <= w; ++j) expected[j] = expected[j] || past.back()[j-x];
                past.push_back(expected);
            }
            assert(state.snapshot() == past.size()-1);
            for (std::size_t j=0;j<=w;++j) assert(state.contains(j) == past.back()[j]);
            assert(!state.contains(w+1));
        }
    }

    for (int z=0;z<1050;++z) {
        const unsigned n=rng()%12;
        std::vector<I> a(n);
        for (auto& x:a) x=I(rng()%17)-8;
        std::vector<I> expected;
        for (unsigned i=0;i<n;++i) {
            I x=0;
            for (unsigned j=i;j<n;++j) {
                x+=a[j];
                expected.push_back(x);
            }
        }
        std::sort(expected.begin(), expected.end());
        SubarraySumIndex idx(a);
        assert(idx.size()==expected.size());
        for (std::size_t i=0;i<expected.size();++i) assert(idx.kth(i)==expected[i]);
        assert(!idx.kth(expected.size()));
        auto low=I(rng()%27)-13,high=I(rng()%27)-13;
        if (low>high) std::swap(low,high);
        assert(idx.count_between(low,high)==U(std::count_if(expected.begin(),expected.end(),[&](I x){return low<=x&&x<=high;})));
        const unsigned k=rng()%(n+2);
        U ways=(!n && !k);
        if (n && k) for (unsigned mask=0;mask<(1U<<(n-1));++mask) {
            if (unsigned(std::popcount(mask))!=k-1) continue;
            I x=0;
            bool good=true;
            for (unsigned i=0;i<n;++i) {
                x+=a[i];
                if ((mask&(1U<<i)) || i+1==n) {
                    good=good && low<=x && x<=high;
                    x=0;
                }
            }
            ways+=good;
        }
        assert(interval_sum_partition_count(a,k,low,high,U(1))==ways);
        const unsigned lo=1+rng()%(n+2),hi=lo+rng()%(n+1);
        std::optional<std::tuple<I,unsigned,unsigned>> best;
        for (unsigned i=0;i<n;++i) {
            I x=0;
            for (unsigned j=i;j<n;++j) {
                x+=a[j];
                if (lo<=j-i+1&&j-i+1<=hi) {
                    const auto candidate=std::tuple(x,n-i,n-j-1);
                    if (!best || *best<candidate) best=candidate;
                }
            }
        }
        auto got=bounded_length_max_subarray(a,lo,hi);
        assert(bool(got)==bool(best));
        if (got) assert(std::make_tuple(got->sum,n-unsigned(got->left),n-unsigned(got->right))==*best);
    }
    constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();
    const I extreme[]{lo,hi,1}; // the two-element suffix is too large, but its prefixes fit
    assert(interval_sum_partition_count(extreme,2,lo,hi,U(1))==1);
    bool hit=false;
    try { (void)SubarraySumIndex(extreme); } catch(const std::overflow_error&) { hit=true; }
    assert(hit);
    const I good[]{lo,hi,0};
    SubarraySumIndex idx(good);
    assert(idx.kth(0)==lo && idx.kth(idx.size()-1)==hi);
    assert(idx.count_between(lo,hi)==idx.size());
    const I under[]{hi,lo,-hi,hi};
    const auto max=bounded_length_max_subarray(under,2,2);
    assert(max && max->sum==0 && max->left==2 && max->right==4);
    const I zero[]{0,0,0};
    const auto tie=bounded_length_max_subarray(zero,1,3);
    assert(tie && tie->left==0 && tie->right==1);
}
