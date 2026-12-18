#include "../daily/data-structure/DynamicBoundedSubarraySums.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <stdexcept>
#include <tuple>
#include <vector>

using Index = eez::daily::DynamicBoundedSubarraySums;
using V = Index::Value;
using U = std::uint64_t;
constexpr V low = std::numeric_limits<V>::min(), high = std::numeric_limits<V>::max();

struct OracleSum {
    V upper = 0;
    U lower = 0;
    void append(V x) {
        const auto p = lower+U(x);
        upper += (x<0 ? -1 : 0) + (p<lower);
        lower = p;
    }
    Index::Sum value() const { return {U(upper),lower}; }
    friend auto operator<=>(const OracleSum&,const OracleSum&) = default;
};
static void check(const Index& d,const std::vector<V>& a,std::size_t l,std::size_t r,
                  std::size_t min_len,std::size_t max_len) {
    Index::Result want;
    OracleSum min,max;
    for (auto i = l; i < r; ++i) {
        OracleSum s;
        for (auto j = i; j < r; ++j) {
            s.append(a[j]);
            if (j-i+1 < min_len || j-i+1 > max_len) continue;
            const Index::Witness w{s.value(),i,j+1};
            if (!want.minimum || s < min) { want.minimum=w; min=s; }
            if (!want.maximum || s > max) { want.maximum=w; max=s; }
        }
    }
    assert(d.query(l,r) == want);
}
int main() {
    Index empty({},1,3);
    check(empty,{},0,0,1,3);
    bool bad = false;
    try { (void)Index({},0,3); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { empty.set(0,1); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    const auto all_ranges = [](const Index& d,const std::vector<V>& a,std::size_t lo,std::size_t hi) {
        for (std::size_t l=0;l<=a.size();++l)
            for (auto r=l;r<=a.size();++r) check(d,a,l,r,lo,hi);
    };
    for (int code = 0; code < 243; ++code) {
        int x = code;
        std::vector<V> a(5);
        for (auto& v : a) { v=x%3==0 ? low : x%3==1 ? 0 : high; x/=3; }
        for (std::size_t lo = 1; lo <= 6; ++lo) for (auto hi = lo; hi <= 6; ++hi) {
            Index d(a,lo,hi);
            all_ranges(d,a,lo,hi);
            for (std::size_t i = 0; i < a.size(); ++i) {
                const auto old = a[i];
                d.set(i,a[i]=old==low ? high : low);
                all_ranges(d,a,lo,hi);
                d.set(i,a[i]=old);
            }
        }
    }
    const V vals[]{low,low+1,-2,-1,0,0,1,2,high-1,high};
    std::mt19937_64 rng(561182);
    for (int t = 0; t < 470; ++t) {
        const auto n = 1+rng()%100, lo = 1+rng()%(n+2), hi = lo+rng()%(n+1);
        std::vector<V> a(n);
        for (auto& v : a) v = vals[rng()%10];
        Index d(a,lo,hi);
        for (int j = 0; j < 120; ++j) {
            const auto i = rng()%n;
            d.set(i,a[i]=vals[rng()%10]);
            for (int k = 0; k < 3; ++k) {
                auto l = rng()%(n+1),r = rng()%(n+1);
                if (r < l) std::swap(l,r);
                check(d,a,l,r,lo,hi);
            }
        }
    }
    const std::vector<V> sample{-1,3,-2,5,3,-5,2,2};
    const auto s = Index(sample,1,2).query(0,sample.size());
    assert(s.maximum->sum.as_int64() == 8);
    constexpr std::size_t n = 100000;
    const std::vector<V> pos(n,high),negative(n,low);
    Index d(pos,5,32);
    assert(!d.query(0,n).maximum->sum.as_int64());
    assert(d.query(0,n).maximum->sum.decimal() == "295147905179352825824");
    assert(d.query(0,n).maximum->right == 32 && d.query(0,n).minimum->right == 5);
    d.set(17,low);
    assert(d.query(0,33).minimum->left == 13 && d.query(0,33).minimum->right == 18);
    Index e(negative,5,32);
    assert(!e.query(0,n).minimum->sum.as_int64());
    assert(e.query(0,n).minimum->sum.decimal() == "-295147905179352825856");
    assert(e.query(0,n).minimum->right == 32 && e.query(0,n).maximum->right == 5);
}
