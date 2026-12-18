#include "../daily/data-structure/StaticRangeDistinctValueIndex.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

using Tree = eez::daily::StaticRangeDistinctValueIndex;
using Key = Tree::Key;
constexpr auto low = std::numeric_limits<Key>::min(), high = std::numeric_limits<Key>::max();

static void check(const Tree& d,const std::vector<Key>& a,std::size_t l,std::size_t r,
                  Key x,Key y,bool all) {
    std::map<Key,std::size_t> v;
    for (auto i = l; i < r; ++i) v.try_emplace(a[i],i);
    assert(d.count(l,r) == v.size());
    std::size_t less = 0,band = 0,k = 0;
    for (auto [key,first] : v) {
        less += key < x;
        band += x <= key && key <= y;
        if (all || k == v.size()/2) assert((d.kth(l,r,k) == Tree::Hit{key,first}));
        ++k;
    }
    assert(!d.kth(l,r,v.size()) && !d.kth(l,r,std::numeric_limits<std::size_t>::max()));
    assert(d.count_less(l,r,x) == less && d.count_band(l,r,x,y) == band);
}
int main() {
    const Tree empty({});
    check(empty,{},0,0,low,high,true);
    bool bad = false;
    try { (void)empty.count(0,1); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    for (int code = 0; code < 2187; ++code) {
        int x = code;
        std::vector<Key> a(7);
        for (auto& v : a) { v = x%3 == 0 ? low : x%3 == 1 ? 0 : high; x /= 3; }
        const Tree d(a);
        for (std::size_t l = 0; l <= a.size(); ++l)
            for (auto r = l; r <= a.size(); ++r)
                for (auto x : {low,Key{0},Key{1},high}) check(d,a,l,r,x,0,true);
    }
    std::mt19937_64 rng(18943);
    const Key vals[] = {low,low+1,-2,-1,0,0,1,2,high-1,high};
    for (int t = 0; t < 470; ++t) {
        std::vector<Key> a(1+rng()%900);
        for (auto& x : a) x = t%4 == 0 ? vals[rng()%10] : Key(rng()%(t%4 == 1 ? 4 : 209));
        const Tree d(a);
        for (int s = 0; s < 160; ++s) {
            auto l = rng()%(a.size()+1), r = rng()%(a.size()+1);
            if (r < l) std::swap(l,r);
            check(d,a,l,r,vals[rng()%10],Key(rng()%209),s%27==0);
        }
    }
    constexpr std::size_t n = 200000;
    std::vector<Key> a(n);
    for (std::size_t i = 0; i < n; ++i) a[i] = Key(n-i);
    const Tree distinct(a);
    assert(distinct.count(0,n) == n);
    assert(distinct.count_band(5000,120000,1,120000) == 40000);
    assert((distinct.kth(40000,70000,111) == Tree::Hit{130112,69888}));

    for (std::size_t i = 0; i < n; ++i) a[i] = i%17;
    const Tree periodic(a);
    for (std::size_t l = 0; l < n-17; l += 21) {
        assert(periodic.count(l,l+17) == 17);
        assert(periodic.count_band(l,l+17,5,8) == 4);
        assert((periodic.kth(l,l+17,3) == Tree::Hit{3,l+(20-l%17)%17}));
    }
}
