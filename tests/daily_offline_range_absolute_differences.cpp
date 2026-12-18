#include "../daily/algorithm/OfflineRangeAbsoluteDifferences.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <limits>
#include <random>
#include <vector>

using I = std::int64_t;
using U = std::uint64_t;
using namespace eez::daily;
constexpr I low = std::numeric_limits<I>::min(), high = std::numeric_limits<I>::max();
struct Big {
    std::array<std::uint32_t,4> a{};
    void add(U x) {
        for (std::size_t i = 0; i < a.size(); ++i) {
            const U v = U(a[i])+std::uint32_t(x);
            a[i] = std::uint32_t(v);
            x = (x>>32)+(v>>32);
        }
        assert(x == 0);
    }
    RangeAbsoluteCost get() const {
        return {(U(a[3])<<32)|a[2],(U(a[1])<<32)|a[0]};
    }
};
static U distance(I a,I b) { return a<b ? U(b)-U(a) : U(a)-U(b); }

static RangeAbsoluteDifferences direct(std::vector<I> a,const std::vector<MoPointAssignment<I>>& e,TimedRange q) {
    for (std::size_t t = 0; t < q.time; ++t) a[e[t].index] = e[t].value;
    const auto n = q.r-q.l;
    if (!n) return {};
    std::vector<I> b(a.begin()+q.l,a.begin()+q.r);
    std::sort(b.begin(),b.end());
    const auto median = b[(n-1)/2];
    Big pairs,cost;
    for (int i = 0; i < n; ++i) {
        cost.add(distance(b[i],median));
        for (int j = 0; j < i; ++j) pairs.add(distance(b[i],b[j]));
    }
    return {pairs.get(),cost.get(),median,b[n/2]};
}
static void check(const std::vector<I>& a,const std::vector<MoPointAssignment<I>>& e,
                  const std::vector<TimedRange>& q) {
    const auto got = offline_range_absolute_differences(a,e,q);
    assert(got.size() == q.size());
    for (std::size_t i = 0; i < q.size(); ++i) assert(got[i] == direct(a,e,q[i]));
}
int main() {
    check({}, {}, {{0,0,0}});
    bool bad = false;
    const std::vector<TimedRange> invalid{{0,0,1}};
    try { (void)offline_range_absolute_differences({}, {}, invalid); }
    catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    const I vals[]{low,low+1,-2,-1,0,0,1,2,high-1,high};
    for (int code = 0; code < 729; ++code) {
        std::vector<I> a(6);
        int v = code;
        for (auto& x : a) { x = v%3 == 0 ? low : v%3 == 1 ? 0 : high; v /= 3; }
        std::vector<TimedRange> q;
        const std::vector<MoPointAssignment<I>> e{{1,-1},{5,low+1},{4,high},{0,high}};
        for (std::size_t t = 0; t <= e.size(); ++t)
            for (int l = 0; l <= 6; ++l)
                for (int r = l; r <= 6; ++r) q.push_back({l,r,t});
        check(a,e,q);
    }
    std::mt19937 rng(6219952);
    for (int t = 0; t < 850; ++t) {
        const int n = 1+rng()%72;
        std::vector<I> a(n);
        for (auto& x : a) x = vals[rng()%10];
        std::vector<MoPointAssignment<I>> e;
        if (t%4 != 0) for (int i = 0; i < 100; ++i) e.push_back({int(rng()%n),vals[rng()%10]});
        std::vector<TimedRange> q;
        for (int i = 0; i < 130; ++i) {
            int l = rng()%(n+1),r = rng()%(n+1);
            if (l > r) std::swap(l,r);
            q.push_back({l,r,rng()%(e.size()+1)});
        }
        check(a,e,q);
    }
    const std::vector<I> small1{5,1,2};
    auto one = offline_range_absolute_differences(small1,{},std::vector<TimedRange>{{0,3,0}});
    assert(one[0].pair_sum.decimal() == "8");
    const std::vector<I> abc2{31,41,59,26,53};
    assert(offline_range_absolute_differences(abc2,{},std::vector<TimedRange>{{0,5,0}})[0].pair_sum.lo == 176);
    const std::vector<I> small2{2,4,3,5,8,1,2,1};
    std::vector<TimedRange> q2;
    for (int i = 0; i < 6; ++i) q2.push_back({i,i+3,0});
    const auto got2 = offline_range_absolute_differences(small2,{},q2);
    const std::vector<U> cost2{2,2,5,7,7,1};
    for (std::size_t i = 0; i < cost2.size(); ++i) assert(got2[i].minimum_l1.lo == cost2[i]);

    constexpr int n = 200000;
    std::vector<I> a(n,low);
    std::fill(a.begin()+n/2,a.end(),high);
    const std::vector<TimedRange> q{{0,n,0},{0,n,1}};
    const auto got = offline_range_absolute_differences(a,std::vector<MoPointAssignment<I>>{{0,high}},q);
    assert(got[0].lower_median == low && got[0].upper_median == high);
    assert(got[1].lower_median == high && got[1].upper_median == high);
    assert(got[0].pair_sum.decimal() == "184467440737095516150000000000");
    assert(got[0].minimum_l1.decimal() == "1844674407370955161500000");
}
