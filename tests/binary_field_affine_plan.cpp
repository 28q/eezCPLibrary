#include "../daily/math/BinaryFieldAffinePlan.hpp"
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using eez::daily::BinaryExtensionField;
using eez::daily::BinaryFieldAffinePlan;
using U = std::uint64_t;

// Form the full coefficient convolution, then divide by the supplied monic modulus.
static U poly_mul(U a, U b, unsigned d, U lower) {
    using Bits = std::bitset<128>;
    Bits product, mod(lower);
    mod.set(d);
    for (unsigned i = 0; i < d; ++i) if ((a >> i) & 1) product ^= Bits(b) << i;
    for (unsigned i = 2 * d - 1; i-- > d;) if (product[i]) product ^= mod << (i - d);
    return product.to_ullong();
}
static U eval(U x, const std::vector<U>& a, U c, unsigned d, U lower) {
    for (auto v : a) {
        c ^= poly_mul(x, v, d, lower);
        x = poly_mul(x, x, d, lower);
    }
    return c;
}
template<class Error, class Fn> static void expect(Fn fn) {
    bool ok = false;
    try { fn(); } catch (const Error&) { ok = true; }
    assert(ok);
}
int main() {
    std::mt19937_64 rng(0x124ac39);
    for (auto [d, lower] : std::array<std::pair<unsigned, U>, 6>{{
        {1, 0}, {1, 1}, {2, 3}, {3, 3}, {4, 3}, {6, 3}}}) {
        const BinaryExtensionField field(d, lower);
        const U n = U{1} << d;
        for (int round = 0; round < 80; ++round) {
            std::vector<U> a;
            if (round < 3) a = std::vector<U>(std::size_t(round), 1);
            else { a.resize(rng() % (4 * d + 3)); for (auto& v : a) v = rng() % n; }
            const U c = rng() % n;
            const BinaryFieldAffinePlan p(field, a, c);
            assert(p.affine_map().offset() == c);
            std::vector<std::vector<U>> pre(n);
            for (U x = 0; x < n; ++x) {
                auto y = eval(x, a, c, d, lower);
                assert(p.apply(x) == y);
                pre[y].push_back(x);
            }
            assert(p.rank() + p.kernel_basis().size() == d);
            assert((U{1} << p.rank()) == static_cast<U>(std::count_if(pre.begin(), pre.end(), [](const auto& z){return !z.empty();})));
            for (U y = 0; y < n; ++y) {
                auto x0 = p.one_preimage(y);
                assert(x0.has_value() == !pre[y].empty());
                if (!x0) continue;
                std::vector<U> got{*x0};
                for (auto v : p.kernel_basis()) {
                    const auto k = got.size();
                    for (std::size_t i = 0; i < k; ++i) got.push_back(got[i] ^ v);
                }
                std::sort(got.begin(), got.end());
                assert(got == pre[y]);
            }
            const unsigned k = rng() % 20;
            const auto iter = p.affine_map().power(k);
            U x = rng() % n, initial = x;
            for (unsigned i = 0; i < k; ++i) x = eval(x, a, c, d, lower);
            assert(iter.apply(initial) == x);
        }
        // Invalid high bits may not be silently cancelled when folding repeated Frobenius exponents.
        std::vector<U> bad(d + 1); bad[0] = bad[d] = n;
        expect<std::invalid_argument>([&] { BinaryFieldAffinePlan p(field, bad); });
        expect<std::invalid_argument>([&] { BinaryFieldAffinePlan p(field, {}, n); });
        const BinaryFieldAffinePlan p(field, {});
        expect<std::out_of_range>([&] { (void)p.apply(n); });
        expect<std::out_of_range>([&] { (void)p.one_preimage(n); });
    }
    {
        constexpr unsigned d = 64;
        constexpr U lower = 0x1b;
        const BinaryExtensionField field(d, lower);
        const U high = U{1} << 63, all = ~U{0};
        const BinaryFieldAffinePlan zero(field, {}, high);
        assert(zero.rank() == 0 && zero.kernel_basis().size() == 64);
        assert(zero.apply(all) == high && zero.one_preimage(high) == 0 && !zero.one_preimage(all));
        for (unsigned i = 0; i < 64; ++i) assert(zero.kernel_basis()[i] == (U{1} << i));
        std::vector<U> wrap(65); wrap.back() = 1;
        const BinaryFieldAffinePlan id(field, wrap);
        assert(id.rank() == d && id.one_preimage(all) == all);
        for (int it = 0; it < 14; ++it) {
            std::vector<U> a(rng() % 75);
            for (auto& v : a) v = rng();
            const U c = rng();
            const BinaryFieldAffinePlan p(field, a, c);
            for (int j = 0; j < 12; ++j) {
                const U x = j == 0 ? high : rng();
                const U y = eval(x, a, c, d, lower);
                const auto w = p.one_preimage(y);
                assert(p.apply(x) == y && w && eval(*w, a, c, d, lower) == y);
            }
            for (auto k : p.kernel_basis()) assert(k != 0 && eval(k, a, c, d, lower) == c);
        }
    }
}
