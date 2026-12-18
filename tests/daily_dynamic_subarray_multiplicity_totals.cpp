#include "../daily/data-structure/DynamicSubarrayMultiplicityTotals.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

using T = eez::daily::DynamicSubarrayMultiplicityTotals;
using V = T::Key;
using U = T::Count;
constexpr auto low = std::numeric_limits<V>::min(), high = std::numeric_limits<V>::max();

static void check(const T& d,const std::vector<V>& a) {
    const auto k = d.max_threshold();
    std::map<V,std::vector<U>> counts;
    std::vector<U> global(k);
    assert(d.size() == a.size());
    for (std::size_t i = 0; i < a.size(); ++i) assert(d.get(i) == a[i]);
    for (std::size_t l = 0; l < a.size(); ++l) {
        std::map<V,std::size_t> f;
        for (auto r = l; r < a.size(); ++r) {
            ++f[a[r]];
            for (auto [x,m] : f) {
                auto& stats = counts.try_emplace(x,k).first->second;
                ++stats[std::min(m,k)-1];
                ++global[std::min(m,k)-1];
            }
        }
    }
    for (auto [x,v] : counts) {
        for (std::size_t t = 1; t <= k; ++t) {
            const auto at_least = std::accumulate(v.begin()+t-1,v.end(),U{0});
            assert(d.at_least(x,t) == at_least);
            if (t < k) assert(d.exactly(x,t) == v[t-1]);
        }
    }
    for (std::size_t t = 1; t <= k; ++t) {
        assert(d.at_least(t) == std::accumulate(global.begin()+t-1,global.end(),U{0}));
        assert(d.at_least(811,t) == 0);  // excluded key
        if (t < k) assert(d.exactly(t) == global[t-1] && d.exactly(811,t) == 0);
    }
}
int main() {
    check(T({}),{});
    bool bad = false;
    try { (void)T({}).exactly(2); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)T({},0); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    const V all[] = {low,0,high};
    for (int code = 0; code < 729; ++code) {
        int x = code;
        std::vector<V> a(6);
        for (auto& v : a) { v = all[x%3]; x /= 3; }
        for (std::size_t k = 1; k <= 7; ++k) {
            T t(a,k);
            check(t,a);
            for (std::size_t i = 0; i < a.size(); ++i)
                for (auto x : all) {
                    const auto old = a[i];
                    t.set(i,a[i]=x);
                    check(t,a);
                    t.set(i,a[i]=old);
                }
        }
    }
    std::mt19937 rng(45032);
    const V pool[] = {low,low+1,-2,-1,0,0,0,1,2,3,high-1,high};
    for (int t = 0; t < 330; ++t) {
        const auto n = 1+rng()%27;
        std::vector<V> a(n);
        for (auto& v : a) v = pool[rng()%12];
        T d(a,1+rng()%11);
        for (int s = 0; s < 100; ++s) {
            const auto i = rng()%n;
            d.set(i,a[i]=pool[rng()%12]);
            check(d,a);
        }
    }
    assert(T({1,2,2}).at_least(1) == 8);
    assert(T({5,4,2,2,3,2,4,4,1}).at_least(1) == 111);
    constexpr std::size_t n = 200000;
    std::vector<V> a(n,0);
    T z(a,12);
    for (std::size_t t = 1; t <= 12; ++t) {
        const U m = n-t+1;
        assert(z.at_least(t) == m*(m+1)/2);
        if (t < 12) assert(z.exactly(t) == m);
    }
    z.set(0,1);
    z.set(n-1,1);
    for (std::size_t t = 1; t <= 12; ++t) {
        const U m = n-t-1;
        assert(z.at_least(0,t) == m*(m+1)/2+2*m+1);
        assert(z.at_least(1,t) == (t == 1 ? 2*n-1 : t == 2 ? 1 : 0));
    }
}
