#include "../fast/optimization/ProximityKnapsack.hpp"
#include <cassert>
#include <climits>
#include <random>

namespace K = eez::fast::bounded_knapsack;
using I = long long;
using Wide = __int128_t;
static std::optional<Wide> brute(I cap,const std::vector<K::Item>& a,bool exact) {
    std::optional<Wide> best;
    auto dfs = [&](auto&& self,std::size_t i,I w,Wide v)->void {
        if (i == a.size()) { if ((!exact || w == cap) && (!best || v > *best)) best = v; return; }
        const auto [weight,value,limit] = a[i];
        for (I k = 0; k <= limit && k <= (cap-w)/weight; ++k)
            self(self,i+1,w+k*weight,v+Wide(k)*value);
    };
    dfs(dfs,0,0,0);
    return best;
}
static void witness(I cap,const std::vector<K::Item>& a,bool exact,const K::Solution& z,Wide expect) {
    assert(a.size() == z.take.size() && z.value == expect);
    Wide w = 0, v = 0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        assert(z.take[i] >= 0 && z.take[i] <= a[i].limit);
        w += Wide(a[i].weight)*z.take[i];
        v += Wide(a[i].value)*z.take[i];
    }
    assert(w <= cap && (!exact || w == cap) && v == expect);
}
template<class E,class F> static void rejects(F f) {
    try { f(); } catch (const E&) { return; }
    assert(false);
}
int main() {
    std::mt19937 rng(77725);
    for (int t = 0; t < 3500; ++t) {
        I cap = rng()%37;
        std::vector<K::Item> a;
        int n = int(rng()%8);
        for (int i = 0; i < n; ++i)
            a.push_back({1+int(rng()%13),int(rng()%37)-18,I(rng()%4)});
        for (bool exact : {false,true}) {
            auto best = brute(cap,a,exact);
            auto found = K::solve(cap,a,exact);
            assert(found.has_value() == best.has_value());
            if (found) witness(cap,a,exact,*found,*best);
        }
    }
    {
        std::vector<K::Item> a{{1,LLONG_MAX,LLONG_MAX},{1,LLONG_MIN,LLONG_MAX}};
        auto b = K::solve(LLONG_MAX,a,true,1);
        assert(b);
        witness(LLONG_MAX,a,true,*b,Wide(LLONG_MAX)*LLONG_MAX);
        a = {{1,LLONG_MIN,LLONG_MAX}};
        b = K::solve(LLONG_MAX,a,true);
        assert(b);
        witness(LLONG_MAX,a,true,*b,Wide(LLONG_MAX)*LLONG_MIN);
        b = K::solve(LLONG_MAX,a);
        assert(b);
        witness(LLONG_MAX,a,false,*b,0);
    }
    {
        constexpr I cap = 9223372036854775703LL; // 2+100*k+1
        std::vector<K::Item> a{{2,208,1},{100,10000,LLONG_MAX},{3,288,LLONG_MAX}};
        for (bool exact : {false,true}) {
            auto z = K::solve(cap,a,exact);
            assert(z);
            witness(cap,a,exact,*z,Wide(100)*cap-12);
            assert(z->take[0] == 0 && z->take[2] == 1);
        }
    }
    assert(K::solve(0,{},true,1)->value == 0);
    assert(K::solve(7,{},false,1)->value == 0);
    assert(!K::solve(7,{},true));
    assert(!K::solve(11,{{4,9,100},{6,0,100}},true));
    rejects<std::length_error>([]{K::solve(23,{{7,90,100},{1,1,100}},true,23);});
    rejects<std::invalid_argument>([]{K::solve(-1,{});});
    rejects<std::invalid_argument>([]{K::solve(2,{{0,1,1}});});
    rejects<std::invalid_argument>([]{K::solve(2,{{3,1,-1}});});
    rejects<std::invalid_argument>([]{K::solve(2,{},true,0);});
}
