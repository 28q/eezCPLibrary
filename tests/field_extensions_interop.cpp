#include "../daily/math/FiniteExtensionTransforms.hpp"
#include "../daily/math/ModInt.hpp"
#include "../daily/math/PolynomialExtensionMap.hpp"
#include "../daily/math/PrimeFieldIrreducibility.hpp"
#include "../daily/math/QuadraticExtension.hpp"
#include <cassert>
#include <vector>

int main() {
    using F = eez::daily::ModInt<7>;
    using Q = eez::daily::QuadraticExtension<F, 3>;
    using E = std::vector<F>;
    const auto a = eez::daily::try_make_prime_field_extension<F>({-3, 0, 1});
    const auto b = eez::daily::try_make_prime_field_extension<F>({-2, -2, 1});
    assert(a && b);
    eez::daily::FiniteExtensionTransforms tr_a(*a), tr_b(*b);
    const eez::daily::PolynomialExtensionMap xy(*a, *b, b->sub(b->generator(), b->one()));
    const auto inverse = xy.preimage_plan();
    assert(inverse.is_injective() && inverse.is_surjective() && inverse.rank() == 2);
    for (int x = 0; x < 7; ++x) for (int y = 0; y < 7; ++y) {
        const Q z(x, y), conjugate = z.conjugate();
        const E e{x, y};
        const auto image = xy.apply(e);
        assert(inverse.preimage(image) == e);
        assert(tr_a.frobenius(e) == E({conjugate.a, conjugate.b}));
        assert(tr_b.frobenius(image) == xy.apply(tr_a.frobenius(e)));
        assert(tr_a.trace(e) == z.trace() && tr_b.trace(image) == z.trace());
        assert(tr_a.norm(e) == z.norm() && tr_b.norm(image) == z.norm());
        assert(tr_b.minimal_polynomial(image) == tr_a.minimal_polynomial(e));
        assert(a->try_inverse(e).has_value() == z.try_inverse().has_value());
        if (const auto q = z.try_inverse()) assert(a->try_inverse(e) == E({q->a, q->b}));
    }
}
