#include "../daily/data-structure/DynamicPrefixAverage.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <utility>
#include <vector>

using eez::daily::DynamicPrefixAverage;
using I = std::int64_t;
using U = std::uint64_t;
using P = DynamicPrefixAverage::Prefix;

int fraction(I a,U b,I c,U d) {
    // Continued fractions, independent of the header's limb multiplication.
    if ((a < 0) != (c < 0)) return a < 0 ? -1 : 1;
    const auto abs = [](I x) { return x < 0 ? U(-(x+1))+1 : U(x); };
    U x = abs(a),y = abs(c);
    int sense = a < 0 ? -1 : 1;
    while (true) {
        if (x/b != y/d) return x/b < y/d ? -sense : sense;
        const U r = x%b,s = y%d;
        if (r == 0 || s == 0) return r == s ? 0 : (r == 0 ? -sense : sense);
        x = b; b = r; y = d; d = s;
        sense = -sense;
    }
}

void compare(const std::optional<P>& found,const std::optional<P>& exact) {
    assert(bool(found) == bool(exact));
    if (found) assert(found->end == exact->end && found->sum == exact->sum && found->length == exact->length);
}

void check(const DynamicPrefixAverage& ds,const std::vector<std::int32_t>& a,
           std::size_t l,std::size_t r,std::size_t length,I threshold,std::uint32_t denom) {
    std::optional<P> maximum,minimum,first_hi,first_lo;
    I sum = 0;
    for (auto i = l; i < r; ++i) {
        sum += a[i];
        if (i+1-l < length) continue;
        const P p{i+1,sum,static_cast<std::uint32_t>(i+1-l)};
        if (!maximum || fraction(sum,p.length,maximum->sum,maximum->length) > 0) maximum = p;
        if (!minimum || fraction(sum,p.length,minimum->sum,minimum->length) < 0) minimum = p;
        const int relation = fraction(sum,p.length,threshold,denom);
        if (!first_hi && relation >= 0) first_hi = p;
        if (!first_lo && relation <= 0) first_lo = p;
    }
    auto got = ds.query(l,r,length);
    compare(got ? std::optional<P>(got->maximum) : std::nullopt,maximum);
    compare(got ? std::optional<P>(got->minimum) : std::nullopt,minimum);
    compare(ds.first_at_least(l,r,threshold,denom,length),first_hi);
    compare(ds.first_at_most(l,r,threshold,denom,length),first_lo);
}

int main() {
    for (unsigned code = 0; code < 2187; ++code) {
        std::vector<std::int32_t> a(7);
        unsigned m = code;
        for (auto& x : a) x = static_cast<std::int32_t>(m%3)-1,m/=3;
        const DynamicPrefixAverage ds(a,1+code%10);
        for (std::size_t l = 0; l <= 7; ++l) for (std::size_t r = l; r <= 7; ++r)
            for (std::size_t k = 1; k <= r-l+1; ++k)
                check(ds,a,l,r,k,static_cast<I>(code%11)-5,1+code%5);
    }

    std::mt19937_64 gen(8799621);
    constexpr auto l32 = std::numeric_limits<std::int32_t>::min();
    constexpr auto h32 = std::numeric_limits<std::int32_t>::max();
    const auto value = [&]() -> std::int32_t {
        switch (gen()%7) {
            case 0: return l32;
            case 1: return h32;
            case 2: return l32+static_cast<std::int32_t>(gen()%32);
            case 3: return h32-static_cast<std::int32_t>(gen()%32);
            default: return static_cast<std::int32_t>(gen()%41)-20;
        }
    };
    for (std::size_t t = 0; t < 500; ++t) {
        const auto n = t%130;
        std::vector<std::int32_t> a(n);
        for (auto& x : a) x = value();
        DynamicPrefixAverage ds(a,t%21);
        for (int q = 0; q < 100; ++q) {
            if (n && q%3 == 0) {
                auto i = gen()%n;
                ds.set(i,a[i]=value());
                assert(ds.get(i) == a[i]);
            }
            std::size_t l = gen()%(n+1),r = gen()%(n+1);
            if (l > r) std::swap(l,r);
            if (q%7 == 0) l = 0,r = n;
            I threshold = value();
            if (q%11 == 1) threshold = std::numeric_limits<I>::min();
            if (q%11 == 2) threshold = std::numeric_limits<I>::max();
            const std::uint32_t denom = q%13 == 0 ? std::numeric_limits<std::uint32_t>::max()
                                               : 1+gen()%101;
            check(ds,a,l,r,1+gen()%(r-l+1),threshold,denom);
        }
    }

    const std::size_t n = 180000;
    DynamicPrefixAverage many(std::vector<std::int32_t>(n,h32));
    const auto tied = many.query(7,n,385);
    assert(tied->minimum.end == 392 && tied->maximum.end == 392);
    many.set(n-1,l32);
    const auto ends = many.query(0,n,n-1);
    assert(ends->minimum.end == n && ends->maximum.end == n-1);
    assert(many.first_at_most(7,n,I(h32)-1,1)->end == n);
    assert(!many.first_at_least(0,n,I(h32)+1,1));
    assert(many.first_at_least(n,n,0,1) == std::nullopt);
    try { (void)many.query(0,1,0); assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)many.first_at_least(0,1,0,0); assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)many.query(0,n+1); assert(false); }
    catch (const std::out_of_range&) {}
}
