#include "../daily/math/PrimeFieldIrreducibility.hpp"
#include "../daily/math/ModInt.hpp"
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace eez::daily;

int ipow(int p, int n) {
    int r = 1;
    while (n--) r *= p;
    return r;
}

template<unsigned P>
void exhaustive(int n, std::size_t& tested) {
    using F = ModInt<P>;
    const int p = static_cast<int>(P);
    auto decode = [](int id, int d) {
        constexpr int base = static_cast<int>(P);
        std::vector<int> a(d + 1, 1);
        for (int i = 0; i < d; ++i) { a[i] = id % base; id /= base; }
        return a;
    };
    // Independent tiny-field oracle: mark products of all pairs of nonconstant
    // monic polynomials of total degree n, with ordinary integer convolution.
    const int total = ipow(p, n);
    std::vector<bool> reducible(total);
    for (int k = 1; k <= n/2; ++k) for (int a = 0; a < ipow(p,k); ++a) {
        const auto u = decode(a,k);
        for (int b = 0; b < ipow(p,n-k); ++b) {
            const auto v = decode(b,n-k);
            std::vector<int> w(n+1);
            for (int i = 0; i <= k; ++i)
                for (int j = 0; j <= n-k; ++j) w[i+j] += u[i]*v[j];
            int id = 0;
            for (int i = n; i-- > 0;) id = id*p + w[i]%p;
            reducible[id] = true;
        }
    }
    for (int i = 0; i < total; ++i) {
        const auto a = decode(i,n);
        const std::vector<F> f(a.begin(),a.end());
        assert(is_irreducible_prime_field(f) == !reducible[i]);
        // Rotation through scalar multiples and extra high zeros must not affect
        // algebra creation. A successful construction stores the monic modulus.
        auto g = f;
        const F scale = 1 + i % (p-1);
        for (auto& z : g) z *= scale;
        g.resize(g.size() + i%3);
        const auto ext = try_make_prime_field_extension(g);
        assert(ext.has_value() == !reducible[i]);
        if (ext) {
            assert(ext->modulus() == f);
            assert(ext->evaluate(f,ext->generator()) == ext->zero());
        }
        ++tested;
    }
}

int main() {
    using M = ModInt<3>;
    assert(!is_irreducible_prime_field<M>({}));
    assert(!is_irreducible_prime_field<M>({0,0,0}));
    assert(!is_irreducible_prime_field<M>({2,0}));
    assert(is_irreducible_prime_field<M>({0,2,0}));
    assert(is_irreducible_prime_field<M>({2,0,2,0}));  // 2(X²+1)
    std::vector<M> padded{1,0,1};
    padded.resize(10000);
    auto compact = try_make_prime_field_extension(std::move(padded));
    assert(compact && compact->modulus().size() == 3);
    assert(!try_make_prime_field_extension<M>({1,2,1})); // (X+1)²
    // F2: irreducible quadratic times irreducible cubic, with no linear root.
    assert(!is_irreducible_prime_field<ModInt<2>>({1,0,0,0,1,1}));
    // F4294967291: p = 3 (mod 4), so x²+1 is irreducible; x²-1 is not.
    using L = ModInt<4294967291u>;
    assert(is_irreducible_prime_field<L>({1,0,1}));
    assert(!is_irreducible_prime_field<L>({-1,0,1}));
    std::size_t tested = 0;
    for (int n = 1; n <= 12; ++n) exhaustive<2>(n,tested);
    for (int n = 1; n <= 7; ++n) exhaustive<3>(n,tested);
    for (int n = 1; n <= 5; ++n) exhaustive<5>(n,tested);
    for (int n = 1; n <= 4; ++n) exhaustive<7>(n,tested);
    std::cout << tested << " monic inputs and their rescalings checked\n";
}
