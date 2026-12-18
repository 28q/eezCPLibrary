#include "../daily/algorithm/SubarraySpreadOrder.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <tuple>
#include <vector>

using Spread = eez::daily::SubarraySpreadOrder;
using V = Spread::Value;
using D = Spread::Spread;
using W = Spread::Witness;
using R = Spread::Range;
static constexpr auto high = std::numeric_limits<V>::max(), low = std::numeric_limits<V>::min();
static constexpr auto max_u = std::numeric_limits<D>::max();

static void compare(const Spread& s,const std::vector<V>& a,std::size_t l1,std::size_t l2,D x,D y,bool all) {
    std::vector<W> expected;
    std::optional<R> longest;
    Spread::Count band = 0, below = 0;
    for (std::size_t l = 0; l < a.size(); ++l) {
        V mn=a[l], mx=a[l];
        for (auto r = l+1; r <= a.size(); ++r) {
            mn=std::min(mn,a[r-1]);
            mx=std::max(mx,a[r-1]);
            if (r-l < l1 || r-l > l2) continue;
            const auto w = D(mx)-D(mn);
            expected.push_back({w,{l,r}});
            if (x <= w && w <= y) ++band;
            if (w <= y) {
                ++below;
                if (!longest || r-l > longest->right-longest->left) longest = R{l,r};
            }
        }
    }
    assert(s.count_band(x,y,l1,l2) == band);
    assert(s.count_at_most(y,l1,l2) == below);
    assert(s.longest_at_most(y,l1,l2) == longest);
    std::sort(expected.begin(),expected.end(),[](auto a,auto b){
        return std::tie(a.spread,a.range.left,a.range.right) < std::tie(b.spread,b.range.left,b.range.right);
    });
    if (all) {
        for (std::size_t k = 0; k < expected.size(); ++k) assert(s.kth(k,l1,l2) == expected[k]);
    } else if (!expected.empty()) {
        const auto k = expected.size()/2;
        assert(s.kth(k,l1,l2) == expected[k]);
    }
    if (!expected.empty()) {
        const auto k = expected.size()/2;
        assert(s.rank_of(expected[k].range.left,expected[k].range.right,l1,l2) == k);
    }
    assert(!s.kth(expected.size(),l1,l2));
}
int main() {
    for (int k = 0; k < 2187; ++k) {
        std::vector<V> a(7);
        int v = k;
        for (auto& x : a) { x = v%3 - 1; v /= 3; }
        const Spread s(a);
        for (std::size_t lo = 1; lo <= 8; ++lo)
            for (auto hi = lo; hi <= 8; ++hi)
                compare(s,a,lo,hi,k%4,(k/4)%4,true);
    }
    std::mt19937_64 rng(91820);
    const V special[] = {low,low+1,-2,0,0,0,1,2,high-1,high};
    const D width[] = {0,1,2,3,D(high),D(high)+1,max_u-1,max_u};
    for (int t = 0; t < 2600; ++t) {
        std::vector<V> a(rng()%31);
        for (auto& x : a) x = special[rng()%10];
        const Spread s(a);
        for (int i = 0; i < 8; ++i) {
            const auto len = 1+rng()%(a.size()+1);
            compare(s,a,len,len+rng()%(a.size()+1),width[rng()%8],width[rng()%8],i%7==0);
        }
    }
    const Spread empty({});
    assert(empty.count_at_most(max_u)==0 && !empty.kth(0) && !empty.longest_at_most(0));
    bool bad = false;
    try { (void)empty.kth(0,0,3); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    assert(!Spread({1,2}).rank_of(0,1,2,2));
    assert((Spread({low,high}).kth(2) == W{max_u,{0,2}}));
    assert((Spread({0,0,0}).kth(3) == W{0,{1,2}}));
    assert(Spread({5,4,2,4}).count_at_most(2) == 8);
    assert(Spread({1,2,3}).count_at_most(2) == 6);
    assert((Spread({8,2,4,7}).longest_at_most(4) == R{1,3}));
    assert((Spread({10,1,2,4,7,2}).longest_at_most(5) == R{2,6}));
    assert((Spread({4,2,2,2,4,4,2,2}).longest_at_most(0) == R{1,4}));

    constexpr std::size_t n = 200000;
    std::vector<V> a(n);
    for (std::size_t i = 0; i < n; ++i) a[i] = i;
    const Spread s(a);
    const D all = D(n)*(n+1)/2;
    assert(s.count_at_most(max_u) == all);
    assert(s.count_band(80,83,1,200) == 4*n-326);
    assert((s.kth(all-1) == W{n-1,{0,n}}));
    assert(s.rank_of(0,n) == all-1);
    assert((s.kth(n-1) == W{0,{n-1,n}}));
}
