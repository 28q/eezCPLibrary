#include "../daily/math/ModInt.hpp"
#include "../daily/math/PolynomialExtensionMap.hpp"
#include <bit>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace eez::daily;
using B = ModInt<2>;
using K = PolynomialExtensionField<B>;
using Map = PolynomialExtensionMap<B>;

template<class Fn> void expect_invalid(Fn fn) {
    try { fn(); } catch (const std::invalid_argument&) { return; }
    assert(false);
}

// Oracle: packed binary polynomials, carry-free school multiplication, XOR division.
unsigned times(unsigned a, unsigned b, unsigned monic) {
    unsigned z = 0;
    for (; b; a <<= 1, b >>= 1) if (b & 1) z ^= a;
    while (std::bit_width(z) >= std::bit_width(monic))
        z ^= monic << (std::bit_width(z) - std::bit_width(monic));
    return z;
}
unsigned evaluate(unsigned f, unsigned b, unsigned monic) {
    unsigned z = 0;
    for (unsigned i = std::bit_width(f); i; --i)
        z = times(z, b, monic) ^ ((f >> (i-1)) & 1U);
    return z;
}
K::Element unpack(unsigned a, unsigned k) {
    K::Element v(k);
    for (unsigned j = 0; j < k; ++j) v[j] = (a >> j) & 1U;
    return v;
}
unsigned pack(const K::Element& v) {
    unsigned a = 0;
    for (unsigned j = 0; j < v.size(); ++j) a |= v[j].value() << j;
    return a;
}

int main() {
    // All monic moduli of degrees 1..3, including repeated and split ones.
    unsigned plans = 0, rejected = 0, forward = 0, inverse = 0;
    for (unsigned f = 2; f < 16; ++f) for (unsigned g = 2; g < 16; ++g) {
        unsigned s = std::bit_width(f)-1, t = std::bit_width(g)-1;
        unsigned N = 1U << s, M = 1U << t;
        K source(unpack(f, s+1)), target(unpack(g, t+1));
        for (unsigned b = 0; b < M; ++b) {
            if (evaluate(f, b, g)) {
                expect_invalid([&] { Map m(source, target, unpack(b, t)); });
                ++rejected;
                continue;
            }
            ++plans;
            Map m(source, target, unpack(b, t));
            assert(m.source_degree() == s && m.target_degree() == t);
            const auto p = m.preimage_plan();
            std::vector<unsigned> count(M);
            for (unsigned a = 0; a < N; ++a) {
                unsigned y = evaluate(a, b, g);
                assert(pack(m.apply(unpack(a, s))) == y);
                ++count[y]; ++forward;
                // The packed arithmetic is independent of the extension helper.
                for (unsigned c = 0; c < N; ++c) {
                    auto product = m.apply(unpack(times(a, c, f), s));
                    assert(pack(product) == times(y, evaluate(c, b, g), g));
                }
            }
            unsigned image_size = 0;
            for (unsigned y = 0; y < M; ++y) {
                image_size += count[y] != 0;
                auto a = p.preimage(unpack(y, t));
                assert(a.has_value() == (count[y] != 0));
                if (a) assert(evaluate(pack(*a), b, g) == y);
                ++inverse;
            }
            assert((1U << p.rank()) == image_size);
            assert(p.is_injective() == (image_size == N));
            assert(p.is_surjective() == (image_size == M));
            auto kernel = p.kernel_basis();
            assert(kernel.size() == s - p.rank());
            std::vector<int> seen(N);
            for (unsigned mask = 0; mask < (1U << kernel.size()); ++mask) {
                unsigned v = 0;
                for (unsigned j = 0; j < kernel.size(); ++j)
                    if ((mask >> j) & 1U) v ^= pack(kernel[j]);
                assert(!seen[v] && evaluate(v, b, g) == 0);
                seen[v] = 1;
            }
        }
    }

    // F4 -> F16, x -> y^2+y; y itself is not in the image.
    K src({1,1,1}), dst({1,1,0,0,1});
    Map e(src, dst, {0,1,1,0});
    auto p = e.preimage_plan();
    assert(p.rank() == 2 && !p.is_surjective());
    assert(!p.preimage(dst.generator()) && p.preimage(e.apply(src.generator())) == src.generator());
    expect_invalid([&] { Map m(src, dst, {}); });
    expect_invalid([&] { (void)e.apply({1}); });
    expect_invalid([&] { (void)p.preimage({1}); });

    // Odd characteristic, a nontrivial basis change; map and plan own their data.
    using F = ModInt<3>;
    using T = PolynomialExtensionField<F>;
    using M = PolynomialExtensionMap<F>;
    auto m = [] { return M(T({2,1,1}), T({1,0,1}), {1,1}); }();
    auto q = M(T({2,1,1}), T({1,0,1}), {1,1}).preimage_plan();
    for (unsigned a = 0; a < 3; ++a) for (unsigned c = 0; c < 3; ++c) {
        T::Element v{F(a), F(c)}, w{F(a+c), F(c)};
        assert(m.apply(v) == w && q.preimage(w) == v);
    }
    std::cout << plans << " valid, " << rejected << " invalid maps; "
              << forward << " forward, " << inverse << " preimage queries\n";
}
