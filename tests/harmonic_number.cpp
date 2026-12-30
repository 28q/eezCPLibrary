#include "../fast/math/HarmonicNumber.hpp"
#include <cassert>
#include <cstdint>
#include <random>
#include <stdexcept>

using eez::daily::ModInt;
using eez::fast::HarmonicNumber;
using eez::fast::harmonic_number;

template<unsigned P>
void exhaustive() {
    const HarmonicNumber<P> h;
    ModInt<P> expected = 0;
    assert(h(0) == expected);
    for (unsigned i = 1; i < P; ++i) {
        expected += ModInt<P>(i).pow(P-2);
        assert(h(i) == expected);
    }
    assert(h.sum(1,P) == expected);
    assert(h.sum(P,P) == 0);
}

template<unsigned P>
void large(unsigned m, unsigned expected) {
    using F = ModInt<P>;
    const HarmonicNumber<P> h;
    assert(h(0) == 0 && h(P-1) == 0 && h(P-2) == 1);
    assert(h(100000000) == expected);
    // Every bucket transition, including a nonuniform final bucket.
    for (unsigned j = 1; j < m; ++j) {
        unsigned k = std::uint64_t(P)*j/m;
        assert((h(k)-h(k-1))*k == 1);
        assert((h(k+1)-h(k))*(k+1) == 1);
    }
    F ref = 0;
    for (unsigned i = 1; i <= 100000; ++i) {
        ref += F(i).pow(P-2);
        if (i == 4096 || i == 4097 || i == 100000) assert(h(i) == ref);
    }
    std::mt19937 gen(P);
    for (int t = 0; t < 20; ++t) {
        unsigned n = 1 + gen()%(P-1);
        assert(h(n) == h(P-1-n));
        assert((h(n)-h(n-1))*n == 1);
        unsigned l = 1 + gen()%(P-10000), r = l + gen()%10001;
        F sum = 0;
        for (auto i = l; i < r; ++i) sum += F(i).pow(P-2);
        assert(h.sum(l,r) == sum);
        assert(h(r-1)-h(l-1) == sum);
    }
}

int main() {
    exhaustive<2>();
    exhaustive<3>();
    exhaustive<101>();
    exhaustive<4093>();
    exhaustive<4099>();
    exhaustive<12289>();
    exhaustive<65537>();
    large<998244353>(1024,309527231);
    large<1000000007>(1024,397787437);
    large<4294967291U>(2048,4175093264);
    assert(harmonic_number<>(3)*6 == 11);
    assert(harmonic_number<2>(1) == 1);
    HarmonicNumber<7> h;
    auto throws = [](auto f) {
        try { f(); } catch (const std::out_of_range&) { return true; }
        return false;
    };
    assert(throws([&]{h(7);}));
    assert(throws([&]{h(-1);}));
    assert(throws([&]{h.sum(0,2);}));
    assert(throws([&]{h.sum(3,2);}));
    assert(throws([&]{h.sum(1,8);}));
}
