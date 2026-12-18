#include "../daily/algorithm/OfflineSubarrayAggregateBands.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

using namespace eez::daily;
using U = std::uint64_t;
using Query = SubarrayAggregateBand<U>;
static constexpr U max_u = std::numeric_limits<U>::max();

template<class Op,class Less = std::less<>>
static void check(const std::vector<U>& a,Op op,const std::vector<Query>& q,Less less = {}) {
    const auto ans = offline_subarray_aggregate_bands<U>(a,op,q,less);
    std::vector<U> expected(q.size());
    for (std::size_t l = 0; l < a.size(); ++l) {
        auto v = a[l];
        for (std::size_t r = l+1; r <= a.size(); ++r) {
            if (r > l+1) v = op(v,a[r-1]);
            for (std::size_t i = 0; i < q.size(); ++i)
                expected[i] += q[i].min_length <= r-l && r-l <= q[i].max_length &&
                    !less(v,q[i].low) && !less(q[i].high,v);
        }
    }
    assert(ans == expected);
}
int main() {
    const auto bit_or = [](U a,U b){return a|b;};
    const auto bit_and = [](U a,U b){return a&b;};
    const auto gcd = [](U a,U b){return std::gcd(a,b);};
    const auto compose = [](U a,U b) {
        const auto f = [=](U x,U y) { for (;y;--y) x /= 3; return x%3; };
        return f(b,f(a,0))+3*f(b,f(a,1))+9*f(b,f(a,2));
    };
    check({},bit_or,{{1,1,0,max_u}});
    bool bad = false;
    try { (void)offline_subarray_aggregate_bands<U>({},bit_or,std::vector<Query>{{0,9,0,3}}); }
    catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    std::vector<Query> all;
    for (std::size_t lo = 1; lo <= 6; ++lo)
        for (auto hi = lo; hi <= 6; ++hi)
            for (U x = 0; x <= 4; ++x)
                for (U y = 0; y <= 4; ++y) all.push_back({lo,hi,x,y});
    for (int code = 0; code < 243; ++code) {
        int x = code;
        std::vector<U> a(5);
        for (auto& v : a) { v = x%3; x /= 3; }
        check(a,bit_or,all);
        check(a,bit_and,all);
        check(a,gcd,all);
        check(a,compose,all,std::greater<>{});
    }
    std::mt19937_64 rng(94538);
    const U special[]{0,0,1,2,3,4,7,U(1)<<63,max_u-1,max_u};
    for (int test = 0; test < 1200; ++test) {
        std::vector<U> a(rng()%42);
        for (auto& x : a) x = test%3 ? special[rng()%10] : rng()%27;
        std::vector<Query> q;
        for (int j = 0; j < 50; ++j) {
            const auto len = 1+rng()%(a.size()+1);
            q.push_back({len,len+rng()%(a.size()+1),special[rng()%10],special[rng()%10]});
        }
        if (test%4 == 0) check(a,bit_or,q);
        if (test%4 == 1) check(a,bit_and,q);
        if (test%4 == 2) check(a,gcd,q);
        if (test%4 == 3) {
            for (auto& x : a) x %= 27;
            check(a,compose,q,std::greater<>{});
        }
    }
    const auto sample = [](const auto& a,auto op,const std::vector<U>& target,const std::vector<U>& answer) {
        std::vector<Query> q;
        for (auto x : target) q.push_back({1,a.size(),x,x});
        assert(offline_subarray_aggregate_bands<U>(a,op,q) == answer);
    };
    sample(std::vector<U>{2,6,3},gcd,{1,2,3,4,6},{1,2,2,0,1});
    sample(std::vector<U>{10,20,3,15,1000,60,16},gcd,{1,2,3,4,5,6,10,20,60,1000},
        {14,0,2,2,2,0,2,2,1,1});
    sample(std::vector<U>{1,1,1},bit_and,{1},{6});
    sample(std::vector<U>{1,1,2},bit_and,{1},{3});
    sample(std::vector<U>{1,2,3},bit_and,{2},{2});

    constexpr U n = 200000;
    std::vector<U> full(n,max_u);
    const std::vector<Query> q{{1,n,max_u,max_u},{444,444,max_u,max_u},
                              {5,200,0,max_u-1},{n+1,n+5,0,max_u}};
    const auto a = offline_subarray_aggregate_bands<U>(full,bit_or,q);
    assert((a == std::vector<U>{n*(n+1)/2,n-443,0,0}));
}
