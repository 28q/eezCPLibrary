#include "../daily/data-structure/DynamicRangeHeavyHitters.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <map>
#include <random>
#include <vector>

using H = eez::daily::DynamicRangeHeavyHitters;
using M = H::Mass;
using K = H::Key;
using Item = H::Item;
static constexpr auto low = std::numeric_limits<K>::min(), high = std::numeric_limits<K>::max();
static constexpr auto max_m = std::numeric_limits<M>::max();

static void check(const H& h,const std::vector<Item>& a,std::size_t l,std::size_t r,std::size_t d) {
    std::map<K,M> f;
    M total = 0;
    for (auto i = l; i < r; ++i) { f[a[i].key] += a[i].weight; total += a[i].weight; }
    std::vector<Item> want;
    for (auto [k,m] : f) {
        assert(h.frequency(l,r,k) == m);
        if (m > total/d) want.push_back({k,m});
    }
    assert(h.frequency(l,r,8174) == 0 && h.total(l,r) == total);
    assert(h.frequent(l,r,d) == want);
}
int main() {
    const H empty({});
    assert(empty.frequent(0,0).empty() && empty.total(0,0) == 0);

    const std::vector<H::Registration> allow{{0,3},{1,3},{2,3}};
    H extreme({{low,max_m-10},{high,5},{high,5}},5,allow);
    assert(extreme.total(0,3) == max_m);
    const std::vector<Item> original{{low,max_m-10},{high,5},{high,5}};
    check(extreme,original,0,3,5);
    assert(!extreme.set(1,{3,6}) && !extreme.set(1,{7,0}) && extreme.get(1) == original[1]);
    assert(extreme.set(0,{low,0}) && extreme.set(1,{3,max_m-5}));
    check(extreme,{{low,0},{3,max_m-5},{high,5}},0,3,5);
    bool bad = false;
    try { (void)H({{0,max_m},{1,1}}); } catch (const std::overflow_error&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)extreme.frequent(0,3,6); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)extreme.total(0,4); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);

    std::vector<H::Registration> all;
    for (std::size_t i = 0; i < 5; ++i) for (K k : {low,K{0},high}) all.emplace_back(i,k);
    for (int code = 0; code < 1024; ++code) {
        int x = code;
        std::vector<Item> a(5);
        for (auto& v : a) {
            v = x%4 == 0 ? Item{low,0} : x%4 == 1 ? Item{low,1} :
                x%4 == 2 ? Item{0,1} : Item{high,2};
            x /= 4;
        }
        H h(a,4,all);
        for (std::size_t l = 0; l <= a.size(); ++l)
            for (auto r = l; r <= a.size(); ++r)
                for (std::size_t d = 2; d <= 4; ++d) check(h,a,l,r,d);
    }

    std::mt19937_64 rng(49128);
    const K keys[] = {low,low+1,-17,-2,0,0,1,2,8,16,high-1,high};
    for (int t = 0; t < 420; ++t) {
        const auto n = 1+rng()%105, dmax = 2+rng()%14;
        std::vector<Item> a(n);
        for (auto& v : a) v = {keys[rng()%12],rng()%111};
        std::vector<H::Registration> registered;
        for (int i = 0; i < 190; ++i) registered.emplace_back(rng()%n,keys[rng()%12]);
        H h(a,dmax,registered);
        assert(!h.set(0,{8174,2}));
        for (auto [p,k] : registered) {
            const Item x{k,rng()%114};
            assert(h.set(p,x));
            a[p] = x;
            for (int j = 0; j < 3; ++j) {
                auto l = rng()%(n+1),r = rng()%(n+1);
                if (r < l) std::swap(l,r);
                check(h,a,l,r,2+rng()%(dmax-1));
            }
        }
    }

    const H sample({{1},{1},{2},{2},{1},{1}});
    const auto major = [&](std::size_t l,std::size_t r,M threshold) {
        const auto v = sample.frequent(l,r);
        return !v.empty() && v[0].weight >= threshold ? v[0].key : -1;
    };
    assert(major(0,6,4) == 1 && major(0,4,3) == -1 && major(2,4,2) == 2);

    const std::size_t n = 100001;
    std::vector<Item> a(n);
    for (std::size_t i = 0; i < n; ++i) a[i] = {i%2 ? 2 : 1,M(1+(i%3==0))};
    H h(a,5);
    assert(h.frequent(0,n,5).size() == 2);
    for (std::size_t i = 0; i < n; i += 1000) assert(h.set(i,{1,50000}));
    assert(h.frequent(1,n-1,5).size() == 1 && h.frequent(1,n-1,5)[0].key == 1);
}
