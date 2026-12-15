#include "../fast/data-structure/OnlineRectangle.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <map>

using I = std::int64_t;
constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();

template<bool Prune>
struct Min {
    using value_type = I;
    static constexpr bool idempotent = Prune;
    I identity() const { return hi; }
    I combine(I a, I b) const { return std::min(a, b); }
};

struct BitOr {
    using value_type = std::uint64_t;
    static constexpr bool idempotent = true;
    value_type identity() const { return 0; }
    value_type combine(value_type a, value_type b) const { return a | b; }
};

struct Small { // non-default-constructible and deliberately not equality-comparable
    I value;
    explicit Small(I v) : value(v) {}
};
struct Sum {
    using value_type = Small;
    I mod;
    Small identity() const { return Small(0); }
    Small combine(Small a, Small b) const { return Small((a.value + b.value) % mod); }
};

I scalar(I x) { return x; }
I scalar(std::uint64_t x) { return static_cast<I>(x); }
I scalar(Small x) { return x.value; }

template<class M>
void check(M monoid) {
    using T = typename M::value_type;
    std::mt19937_64 rng(23572);
    for (int rep = 0; rep < 100; ++rep) {
        eez::fast::OnlineRectangle d(monoid, rng());
        std::map<std::pair<I,I>, T> oracle;
        for (int k = 0; k < 800; ++k) {
            I x = I(rng()%33)-16, y = I(rng()%33)-16;
            if (k % 7 == 0) x = lo;
            if (k % 11 == 0) x = hi;
            if (k % 13 == 0) y = lo;
            if (k % 17 == 0) y = hi;
            if (rng()%3) {
                const T value = k%5 ? T(I(rng()%101)) : monoid.identity();
                d.assign(x,y,value);
                oracle.insert_or_assign(std::pair{x,y},value);
                const auto got = d.get(x,y);
                assert(got && scalar(*got) == scalar(value));
            } else {
                const bool erased = oracle.erase({x,y}) != 0;
                assert(d.erase(x,y) == erased);
                assert(!d.get(x,y));
                assert(!d.erase(x,y));
            }
            if (k % 12 == 0 && !oracle.empty()) {
                auto it = oracle.begin();
                auto [u,v] = it->first;
                d.assign(u,v,T(11));
                it->second = T(11);
            }
            I xl = I(rng()%50)-25, xr = I(rng()%50)-25, yl = I(rng()%50)-25, yr = I(rng()%50)-25;
            if (k % 3 == 0) xl = lo;
            if (k % 4 == 0) xr = hi;
            if (k % 5 == 0) yl = lo;
            if (k % 6 == 0) yr = hi;
            T expect = monoid.identity();
            for (auto [p,w] : oracle) if (xl <= p.first && p.first <= xr && yl <= p.second && p.second <= yr)
                expect = monoid.combine(expect,w);
            assert(scalar(d.fold(xl,xr,yl,yr)) == scalar(expect));
            assert(d.size() == oracle.size());
        }
        for (auto [p,w] : oracle) assert(d.erase(p.first,p.second));
        assert(d.size() == 0);
        assert(scalar(d.fold(lo,hi,lo,hi)) == scalar(monoid.identity()));
        for (auto [p,w] : oracle) d.assign(p.first,p.second,w);
        assert(d.size() == oracle.size());
        for (auto [p,w] : oracle) {
            const auto got = d.get(p.first,p.second);
            assert(got && scalar(*got) == scalar(w));
        }
    }
}

int main() {
    check(Min<true>());
    check(Min<false>());
    check(Sum{103});
    check(BitOr{});

    // An identity aggregate does not justify pruning in a general monoid:
    // (+4) + (-4) is zero, but the y subset {1} still has a nonzero sum.
    const auto sum = Sum{11};
    eez::fast::OnlineRectangle d(sum, 16);
    d.assign(0,1,Small(4));
    d.assign(0,2,Small(7));
    assert(d.fold(lo,hi,lo,hi).value == 0);
    assert(d.fold(lo,hi,1,1).value == 4);
    d.assign(0,1,Small(0));
    assert(d.size()==2 && d.get(0,1)->value==0);

    eez::fast::OnlineRectangle zeros(Min<true>{});
    zeros.assign(lo,hi,hi);
    assert(zeros.get(lo,hi)==hi && !zeros.get(hi,lo));
    assert(zeros.fold(lo,lo,hi,hi)==hi);
    zeros.assign(hi,lo,23);
    assert(zeros.fold(hi,hi,lo,lo)==23 && zeros.fold(hi,lo,lo,hi)==hi);
    assert(zeros.erase(lo,hi));
    assert(!zeros.get(lo,hi));

    // Dense x clusters, same y, and widely different signed branches.
    for (I x=-512;x<512;++x) zeros.assign(x,42,2*x);
    for (I x=-512;x<512;++x) assert(zeros.fold(x,x+1,42,42)==2*x);
    for (I x=-512;x<512;++x) assert(zeros.erase(x,42));
    assert(zeros.size()==1 && zeros.get(hi,lo)==23);
}
