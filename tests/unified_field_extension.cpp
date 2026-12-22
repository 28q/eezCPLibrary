#include "../daily/math/FieldExtension.hpp"
#include "../daily/math/Rational64.hpp"
#include <cassert>
#include <limits>
#include <set>

namespace {
using namespace eez::daily;
using U = std::uint64_t;

template<class Error, class Func>
void rejects(Func f) {
    try { f(); } catch (const Error&) { return; }
    assert(false);
}

template<class K>
void exhaustive(const K& k) {
    using E = typename K::E;
    const U n = k.group_order() + 1;
    assert(k.is_primitive(k.primitive_element()));
    for (U i = 0; i < n; ++i) {
        const E x = k.at(i);
        assert(k.index(x) == i);
        assert(k.inverse_frobenius(k.frobenius(x)) == x);
        assert(k.horner(k.minimal_polynomial(x), x) == k.zero());
        assert(k.characteristic_polynomial(x).size() == k.degree() + 1);
        assert(k.in_subfield(k.trace(x), 1) && k.in_subfield(k.norm(x), 1));
        if (i) assert(k.is_one(k.mul(k.inverse(x), x)));
        E a = k.zero();
        for (int j = 1; j <= 8; ++j) {
            a = k.add(a, k.pow(x,j));
            assert(k.positive_power_sum(x, j) == a);
        }
        auto y = k.at((i + 1) % n);
        auto roots = k.polynomial_roots(k.polynomial_from_roots({x,x,y}));
        assert(roots.size() == 2 && std::find(roots.begin(),roots.end(),x) != roots.end()
                                 && std::find(roots.begin(),roots.end(),y) != roots.end());
    }
    for (U d = 1; d <= n + 2; ++d) {
        std::vector<std::set<U>> oracle(n);
        for (U i = 0; i < n; ++i) oracle[k.index(k.pow(k.at(i),d))].insert(i);
        for (U i = 0; i < n; ++i) {
            auto x = k.at(i);
            assert(k.root_count(x,d) == oracle[i].size());
            auto roots = k.kth_roots(x,d);
            assert(bool(roots) == !oracle[i].empty());
            if (!roots) continue;
            std::set<U> got;
            U j = 0;
            for (const auto& v : k.list_roots(*roots,n)) {
                assert(v == k.root_at(*roots,j++));
                got.insert(k.index(v));
            }
            assert(got == oracle[i]);
        }
    }
    rejects<std::invalid_argument>([&]{ k.kth_root(k.one(),0); });
    rejects<std::invalid_argument>([&]{ k.polynomial_roots({}); });
    rejects<std::out_of_range>([&]{ k.at(n); });
    rejects<std::length_error>([&]{ k.list_roots(*k.kth_roots(k.one(),n-1),0); });
}

void algebra() {
    using R = Rational64;
    using A = RadicalExtension<R,3,2>;
    auto t = A::generator();
    assert(t.pow(3) == 2 && (1 + t) / (1 + t) == 1);
    assert(t.norm() == R(2) && t.trace() == R(0));
    using B = RadicalExtension<A,2,3>;
    auto u = B::generator();
    assert(u.square() == 3 && (u + B(t)) / (u + B(t)) == 1);
    assert((t.minimal_polynomial() == std::vector<R>{-2,0,0,1}));
    using Q = QuadraticExtension<R,2>;
    auto exact = [](R x) -> std::optional<R> {
        for (int i = 0; i <= 20; ++i) if (x == R(i*i)) return R(i);
        return std::nullopt;
    };
    auto w = Q(3,2).square();
    assert(quadratic_sqrt(w,exact)->square() == w);
    assert(!quadratic_sqrt(Q(0,1),exact));
    assert(sqrt(w)->square() == w);
    using Tower = QuadraticExtension<Q,3>;
    auto z2 = Tower(Q(1,2), Q(3,1)).square();
    assert(sqrt(z2)->square() == z2);
    assert(rational_kth_root(R(-8,27),3) == R(-2,3));
    assert(!rational_kth_root(R(-4),2) && !rational_kth_root(R(4,5),2));
    assert(rational_kth_root(R(std::numeric_limits<std::int64_t>::min()),63) == R(-2));
    assert(rational_kth_root(R(-1),~U(0)) == R(-1));
    assert(!rational_kth_root(R(2),~U(0)));
    assert(rational_kth_root(R(0),64) == R(0));
    rejects<std::invalid_argument>([]{ rational_kth_root(R(1),0); });
    auto k = AlgebraicExtension<R>::radical(2, R(1));
    auto z = k.sub(k.generator(),k.one());
    assert(!k.try_inverse(z) && !k.solve_mul(z,k.one()));
    assert(k.mul(*k.solve_mul(z,z),z) == z);
    assert(k.mul(z,k.add(k.generator(),k.one())) == k.zero());
    assert(!k.batch_inverse(std::vector{k.one(),z}));
    assert(k.pow_signed(k.generator(),std::numeric_limits<std::int64_t>::min()) == k.one());
    auto a = AlgebraicExtension<R>::radical(3,R(0));
    ExtensionBasis<R> standard({a.basis(0),a.basis(1),a.basis(2)});
    assert(!standard.dual(a));
    assert(a.positive_power_sum(a.generator(), 100) == (std::vector<R>{0,1,1}));
}

void maps() {
    using F = ModInt<3>;
    auto k = finite_field<F>({1,0,1});
    auto l = finite_field_of_degree<F>(4);
    auto m = field_embedding(k,l).value();
    auto back = m.preimage_plan();
    assert(!field_embedding(l,k));
    for (U i = 0; i < 9; ++i) {
        const auto x = k.at(i);
        assert(back.preimage(m.apply(x)) == x);
        assert(l.in_subfield(m.apply(x),2));
        assert(l.relative_norm(m.apply(x),2) == m.apply(k.square(x)));
    }
    auto basis = normal_basis(l);
    AlgebraicExtension<F> ring(l.modulus());
    auto dual = basis.dual(ring).value();
    for (U i = 0; i < 4; ++i) for (U j = 0; j < 4; ++j)
        assert(ring.trace_pair(basis.vectors()[i],dual.vectors()[j]) == F(i==j));
    for (U i = 0; i < 81; ++i) {
        auto x = l.at(i);
        assert(basis.expand(basis.coordinates(x)) == x);
        auto y = artin_schreier(l,x);
        assert(bool(y) == l.is_zero(l.trace(x)));
        if (y) assert(l.sub(l.frobenius(*y),*y) == x);
        auto cp = ring.characteristic_polynomial(x);
        auto mp = ring.minimal_polynomial(x);
        assert(ring.norm(x) == l.norm(x)[0] && ring.trace(x) == l.trace(x)[0]);
        auto expected = l.characteristic_polynomial(x);
        for (U j = 0; j < cp.size(); ++j) assert(expected[j] == l.constant(cp[j]));
        assert(ring.evaluate(mp,x) == ring.zero() && mp.size() == l.element_degree(x)+1);
    }
    rejects<std::invalid_argument>([]{ finite_field<F>({-1,0,1}); });
    rejects<std::overflow_error>([]{ finite_field_of_degree<F>(41); });
}

void large() {
    using F = ModInt<998244353>;
    auto k = quadratic_field<F,3>();
    for (int i = 0; i <= 1000; ++i) {
        auto y = sqrt_ext<3>(F(i));
        assert(y.square() == k.constant(i));
        auto z = k.add(k.constant(i),k.generator());
        assert(sqrt(z.square())->square() == z.square());
    }
    for (U e : std::vector<U>{2,3,5,6,7,8,12,17,119,32768,~U(0)}) {
        auto b = k.pow(k.at(123456789012345ULL),e);
        auto r = k.kth_root(b,e);
        assert(r && k.pow(*r,e) == b);
    }
    auto b = binary_field(64, 0x1b);
    assert(b.group_order() == ~U(0) && b.square(*b.sqrt(~U(0))) == ~U(0));
    assert(b.pow(*b.kth_root(7,2),2) == 7);
    rejects<std::invalid_argument>([]{ quadratic_field<F,1>(); });
    rejects<std::invalid_argument>([]{ sqrt_ext<1>(F(5)); });
}

void unified_extensions() {
    exhaustive(prime_field<ModInt<2>>());
    exhaustive(prime_field<ModInt<109>>());
    exhaustive(prime_field<ModInt<101>>());
    exhaustive(quadratic_field<ModInt<7>,3>());
    exhaustive(finite_field<ModInt<3>>({1,0,1}));
    exhaustive(finite_field_of_degree<ModInt<2>>(4));
    exhaustive(binary_field(6,3));
    algebra();
    maps();
    large();
}
} // namespace

int main() { unified_extensions(); }
