#include "../daily/math/GaussianEuclid.hpp"
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace eez::daily;
using G = GaussianInteger;
using I = std::int64_t;
using W = __int128_t;
using GW = std::pair<W, W>;
constexpr G zero{0, 0};

static GW multiply(G a, G b) {
    return {W(a.real)*b.real - W(a.imag)*b.imag, W(a.imag)*b.real + W(a.real)*b.imag};
}
static W norm(GW a) { return a.first*a.first + a.second*a.second; }
static bool divides(G x, G divisor) {
    if (divisor == zero) return x == zero;
    const auto y = multiply(x, {divisor.real, -divisor.imag});
    const W d = norm({divisor.real, divisor.imag});
    return y.first % d == 0 && y.second % d == 0;
}

static void check(G a, G b, bool tiny) {
    const auto result = gaussian_extended_gcd(a, b);
    const auto g = gaussian_gcd(a, b);
    assert(result.gcd == g);
    assert((a == zero && b == zero) ? g == zero : (g.real > 0 && g.imag >= 0));
    const auto p = multiply(a, result.u), q = multiply(b, result.v);
    assert(p.first + q.first == g.real && p.second + q.second == g.imag);
    assert(divides(a, g) && divides(b, g));
    if (tiny)
        for (I i = -6; i <= 6; ++i)
            for (I j = -6; j <= 6; ++j) {
                const G d{i,j};
                if (divides(a, d) && divides(b, d)) assert(divides(g, d));
            }
    if (b == zero) return;
    const auto [quotient, remainder] = gaussian_divmod(a, b);
    const auto prod = multiply(quotient, b);
    assert(prod.first + remainder.real == a.real && prod.second + remainder.imag == a.imag);
    const W r = norm({remainder.real, remainder.imag});
    assert(r * 2 <= norm({b.real, b.imag}));
    for (I dx = -1; dx <= 1; ++dx)
        for (I dy = -1; dy <= 1; ++dy) {
            const G candidate{quotient.real + dx, quotient.imag + dy};
            const auto p2 = multiply(candidate, b);
            const W distance = norm({W(a.real) - p2.first, W(a.imag) - p2.second});
            assert(distance >= r);
            if (distance == r)
                assert(norm({quotient.real, quotient.imag}) <= norm({candidate.real, candidate.imag}));
        }
}

int main() {
    for (I a = -4; a <= 4; ++a)
        for (I b = -4; b <= 4; ++b)
            for (I c = -4; c <= 4; ++c)
                for (I d = -4; d <= 4; ++d)
                    check({a,b}, {c,d}, true);
    constexpr I H = I(1) << 61;
    const std::vector<G> extremes{{H,H}, {H,-H}, {-H,H}, {-H,-H}, {0,0}, {1,0}, {0,-1},
                                  {H,H-1}, {-H,-H+1}, {H-1,-H}, {1,1}, {0,H}};
    for (G a : extremes) for (G b : extremes) check(a, b, false);
    std::mt19937_64 rng(701128);
    const auto coord = [&]() { return static_cast<I>(rng() % (2*H+1)) - H; };
    for (int i = 0; i < 4600; ++i) check({coord(),coord()}, {coord(),coord()}, false);
    assert((gaussian_divmod({3, -3}, {2, 0}).first == G{1,-1}));
    assert((gaussian_divmod({1, -1}, {2, 0}).first == G{0,0}));
    bool bad = false;
    try { (void)gaussian_divmod({1,2}, zero); } catch (const std::domain_error&) { bad = true; }
    assert(bad);
    for (I p : {std::numeric_limits<I>::min(), -H-1, H+1, std::numeric_limits<I>::max()}) {
        bad = false;
        try { (void)gaussian_extended_gcd({p,0}, zero); } catch (const std::out_of_range&) { bad = true; }
        assert(bad);
    }
}
