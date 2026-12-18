#include "../daily/data-structure/DynamicRangePresenceBitmap.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include <vector>

using B = eez::daily::DynamicRangePresenceBitmap;
using V = B::Value;

static void check(const B& d,const std::vector<V>& a,std::size_t l,std::size_t r,
                  std::size_t from,std::size_t to,bool all) {
    const auto u = d.universe();
    std::vector<bool> exists(u);
    for (auto i = l; i < r; ++i)
        if (a[i] >= 0 && std::uint64_t(a[i]) < u) exists[a[i]] = true;
    std::vector<std::size_t> present,absent;
    std::size_t expected = 0;
    for (std::size_t i = 0; i < u; ++i) {
        if (exists[i]) {
            present.push_back(i);
            expected += from <= i && i < to;
        } else absent.push_back(i);
    }
    const auto s = d.snapshot(l,r);
    const auto mex = absent.empty() ? u : absent.front();
    assert(d.mex(l,r) == mex && s.mex() == mex);
    assert(s.universe() == u && s.count_present(from,to) == expected);
    assert(s.count_missing(from,to) == to-from-expected);
    if (all) {
        for (std::size_t i = 0; i < u; ++i) assert(s.contains(i) == exists[i] && d.contains(l,r,i) == exists[i]);
        for (std::size_t i = 0; i < present.size(); ++i) assert(s.kth_present(i) == present[i]);
        for (std::size_t i = 0; i < absent.size(); ++i) assert(s.kth_missing(i) == absent[i]);
    } else {
        if (!present.empty()) assert(s.kth_present(present.size()/2) == present[present.size()/2]);
        if (!absent.empty()) assert(s.kth_missing(absent.size()/2) == absent[absent.size()/2]);
    }
    assert(!s.kth_present(present.size()) && !s.kth_missing(absent.size()));
    assert(!d.contains(l,r,u) && !s.contains(u));
}

int main() {
    check(B({},0),{},0,0,0,0,true);
    check(B({},65),{},0,0,0,65,true);
    bool bad = false;
    try { (void)B({},10,0); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)B({},10).snapshot(0,1); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);

    for (int code = 0; code < 243; ++code) {
        int x = code;
        std::vector<V> a(5);
        for (auto& k : a) { k = x%3 == 2 ? 64 : x%3; x /= 3; }
        for (std::size_t w = 1; w <= 6; ++w) {
            B d(a,65,w);
            for (std::size_t l = 0; l <= a.size(); ++l)
                for (auto r = l; r <= a.size(); ++r) check(d,a,l,r,0,65,true);
            for (std::size_t i = 0; i < a.size(); ++i) {
                const auto before = a[i];
                const auto snapshot = d.snapshot(0,a.size());
                d.set(i,a[i]=-74);
                for (std::size_t l = 0; l <= a.size(); ++l)
                    for (auto r = l; r <= a.size(); ++r) check(d,a,l,r,1,65,true);
                assert(snapshot.contains(std::size_t(before)));
                d.set(i,a[i]=before);
            }
        }
    }
    std::mt19937_64 rng(359203);
    const std::size_t universes[]{0,1,2,63,64,65,127,128,129,1000,4097};
    for (int t = 0; t < 330; ++t) {
        const auto u = universes[t%11], n = 1+rng()%150;
        const auto value = [&] { return rng()%7 == 0 ? std::numeric_limits<V>::max() : V(rng()%(u+10))-5; };
        std::vector<V> a(n);
        for (auto& v : a) v=value();
        B d(a,u,t%5 ? 1+rng()%(n+9) : 256);
        for (int j = 0; j < 170; ++j) {
            const auto i = rng()%n;
            d.set(i,a[i]=value());
            assert(d.get(i) == a[i]);
            auto l = rng()%(n+1),r = rng()%(n+1);
            if (l > r) std::swap(l,r);
            auto x = rng()%(u+1),y = rng()%(u+1);
            if (x > y) std::swap(x,y);
            check(d,a,l,r,x,y,j%31==0);
        }
    }

    B sample({2,0,2,2,1,1,2,5},9);
    const std::vector<std::pair<std::size_t,V>> edits{{3,3},{3,4},{5,3},{7,1000000000},{1,1}};
    const std::vector<std::size_t> expected{4,3,6,5,0};
    for (std::size_t i = 0; i < edits.size(); ++i) {
        sample.set(edits[i].first,edits[i].second);
        assert(sample.mex(0,8) == expected[i]);
    }

    constexpr std::size_t u=5001, n=150000;
    std::vector<V> a(n);
    for (std::size_t i = 0; i < n; ++i) a[i] = i%u;
    B b(a,u,127);
    assert(b.mex(4000,4000+u) == u);
    b.set(4001,-1);
    assert(b.mex(4000,4000+u) == 4001);
    const auto p = b.snapshot(4000,4000+u);
    assert(p.count_missing(0,u) == 1 && p.kth_missing(0) == 4001 && p.kth_present(u-2)==u-1);
    b.set(4001,4001);
    assert(p.mex()==4001 && b.mex(4000,4000+u)==u);
}
