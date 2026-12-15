#include "../daily/math/Nimber64.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>

using U = std::uint64_t;
using eez::daily::Nimber64;
using eez::daily::nim_product_64;

// Independent schoolbook multiplication of the degree-one polynomial layers.
template<unsigned W>
static U slow(U a, U b) {
    if (!a || !b) return 0;
    if constexpr (W == 1) return a & b;
    else {
        constexpr unsigned h = W / 2;
        constexpr U mask = (U(1) << h) - 1;
        const U a0 = a & mask, a1 = a >> h, b0 = b & mask, b1 = b >> h;
        const U c2 = slow<h>(a1, b1);
        const U low = slow<h>(a0, b0) ^ slow<h>(c2, U(1) << (h - 1));
        const U high = slow<h>(a0, b1) ^ slow<h>(a1, b0) ^ c2;
        return low | (high << h);
    }
}

int main() {
    std::array<std::array<U, 32>, 32> mex{};
    for (unsigned a = 0; a < 32; ++a)
        for (unsigned b = 0; b < 32; ++b) {
            std::array<bool, 1024> seen{};
            for (unsigned i = 0; i < a; ++i)
                for (unsigned j = 0; j < b; ++j)
                    seen[mex[i][b] ^ mex[a][j] ^ mex[i][j]] = true;
            while (seen[mex[a][b]]) ++mex[a][b];
            assert(nim_product_64(a, b) == mex[a][b]);
        }
    for (unsigned i = 0; i < 64; ++i)
        for (unsigned j = 0; j < 64; ++j)
            assert(nim_product_64(U(1) << i, U(1) << j) == slow<64>(U(1) << i, U(1) << j));

    constexpr Nimber64 zero, one(1);
    constexpr U high = std::numeric_limits<U>::max();
    std::mt19937_64 rng(141227);
    assert(zero.pow(0) == one && zero.pow(high) == zero && one.pow(high) == one);
    for (unsigned i = 0; i < 64; ++i) {
        const Nimber64 x(U(1) << i);
        assert(x.pow(high) == one && x * x.inv() == one);
        assert(x + x == zero && x - x == zero);
    }
    for (unsigned i = 0; i < 3200; ++i) {
        const Nimber64 a(rng()), b(rng()), c(rng());
        assert(a * one == a && a * zero == zero);
        assert(a * b == b * a && (a * b) * c == a * (b * c));
        assert(a * (b + c) == a * b + a * c);
        assert(a * b == Nimber64(slow<64>(a.value(), b.value())));
        if (b != zero) assert((a * b) / b == a && b * b.inv() == one && b.pow(high) == one);
        Nimber64 x = a;
        for (int j = 0; j < 64; ++j) x = x * x;
        assert(x == a);
    }
    bool bad = false;
    try { (void)zero.inv(); } catch (const std::domain_error&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)(one / zero); } catch (const std::domain_error&) { bad = true; }
    assert(bad);
}
