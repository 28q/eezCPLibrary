#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/FieldExtension.hpp
// https://28q.github.io/eezCPLibrary/daily/math/FieldExtension.hpp.html
#include "FiniteExtensionField.hpp"
#include "QuadraticExtensionRoots.hpp"
#include "BinaryExtensionField.hpp"
#include "FiniteExtensionTransforms.hpp"
#include "PolynomialExtensionMap.hpp"
#include "ModInt.hpp"

namespace eez::daily {
namespace field_extension_detail {
using U = std::uint64_t;

template<class F, class T>
struct ScalarModel {
    using Element = T;
    static constexpr U characteristic() { return F::modulus(); }
    static T zero() { return T(F(0)); }
    static T one() { return T(F(1)); }
    static T constant(F a) { return T(a); }
    static T add(T x, T y) { return x + y; }
    static T sub(T x, T y) { return x - y; }
    static T neg(T x) { return -x; }
    static T mul(T x, T y) { return x * y; }
    static T pow(T x, U e) { return x.pow(e); }
    static std::optional<T> try_inverse(T x) {
        if (x == zero()) return std::nullopt;
        return one() / x;
    }
};

template<class F>
struct PrimeModel : ScalarModel<F,F> {
    static constexpr U degree() { return 1; }
    static F from_index(U i) { return F(i); }
    static U index(F x) { return x.value(); }
};

template<class F, std::int64_t D>
struct QuadraticModel : ScalarModel<F,QuadraticExtension<F,D>> {
    using Q = QuadraticExtension<F,D>;
    QuadraticModel() {
        if (F::modulus() == 2 || !is_prime_64(F::modulus()) ||
            F(D).pow((F::modulus() - 1) / 2) != F(-1))
            throw std::invalid_argument("not a quadratic field");
    }
    static constexpr U degree() { return 2; }
    static Q generator() { return Q::generator(); }
    static Q from_index(U i) { return Q(F(i % F::modulus()), F(i / F::modulus())); }
    static U index(Q x) { return x.a.value() + U(x.b.value()) * F::modulus(); }
};

template<class F>
struct PolynomialModel : PolynomialExtensionField<F> {
    using K = PolynomialExtensionField<F>;
    using E = typename K::Element;
    explicit PolynomialModel(K f) : K(std::move(f)) {}
    static U characteristic() { return F::modulus(); }
    E from_index(U i) const {
        auto x = this->zero();
        for (auto& a : x) { a = F(i % characteristic()); i /= characteristic(); }
        return x;
    }
    U index(const E& x) const {
        if (x.size() != this->degree()) throw std::invalid_argument("element length");
        U r = 0;
        for (auto i = x.size(); i; --i) r = r * characteristic() + x[i-1].value();
        return r;
    }
};

struct BinaryModel : BinaryExtensionField {
    using Element = U;
    using BinaryExtensionField::BinaryExtensionField;
    static constexpr U characteristic() { return 2; }
    static constexpr U zero() { return 0; }
    static constexpr U one() { return 1; }
    static constexpr U constant(U n) { return n & 1; }
    U index(U x) const { return add(x, 0); }
    U from_index(U i) const { return index(i); }
    U sub(U x, U y) const { return add(x, y); }
    U neg(U x) const { return index(x); }
    U mul(U x, U y) const { return multiply(x, y); }
    U pow(U x, U n) const { return power(x, n); }
    std::optional<U> try_inverse(U x) const {
        if (!x) return std::nullopt;
        return BinaryExtensionField::inverse(x);
    }
};
} // namespace field_extension_detail

template<class F>
auto prime_field() {
    return FiniteExtensionField(field_extension_detail::PrimeModel<F>{});
}

template<class F, std::int64_t D>
auto quadratic_field() {
    return FiniteExtensionField(field_extension_detail::QuadraticModel<F,D>{});
}

inline auto binary_field(unsigned degree, std::uint64_t lower) {
    return FiniteExtensionField(field_extension_detail::BinaryModel(degree, lower));
}

template<class F>
using PolynomialFiniteField = FiniteExtensionField<field_extension_detail::PolynomialModel<F>>;

template<class F>
PolynomialFiniteField<F> finite_field(std::vector<F> modulus) {
    auto k = try_make_prime_field_extension<F>(std::move(modulus));
    if (!k) throw std::invalid_argument("reducible or constant field modulus");
    return PolynomialFiniteField<F>(field_extension_detail::PolynomialModel<F>(std::move(*k)));
}

// Uniform monic trials, irreducibility checked before returning.
template<class F>
PolynomialFiniteField<F> finite_field_of_degree(std::size_t n, std::uint64_t seed = 42) {
    if (!n) throw std::invalid_argument("zero degree");
    __uint128_t q = 1;
    for (std::size_t i = 0; i < n; ++i) {
        q *= F::modulus();
        if (q > (__uint128_t(1) << 64)) throw std::overflow_error("field cardinality exceeds 2^64");
    }
    std::mt19937_64 gen(seed);
    std::uniform_int_distribution<std::uint64_t> draw(0, F::modulus() - 1);
    std::vector<F> f(n + 1, F(1));
    for (;;) {
        for (std::size_t i = 0; i < n; ++i) f[i] = F(draw(gen));
        if (auto k = try_make_prime_field_extension<F>(f))
            return PolynomialFiniteField<F>(field_extension_detail::PolynomialModel<F>(std::move(*k)));
    }
}

template<class F>
std::optional<PolynomialExtensionMap<F>> field_embedding(
        const PolynomialFiniteField<F>& source, const PolynomialFiniteField<F>& target,
        std::uint64_t seed = 42) {
    if (target.degree() % source.degree()) return std::nullopt;
    typename PolynomialFiniteField<F>::Poly f;
    for (const auto& a : source.modulus()) f.push_back(target.constant(a));
    auto roots = target.polynomial_roots(std::move(f), seed);
    return PolynomialExtensionMap<F>(source, target, roots.at(0));
}

// Solve sum c[i] * X^(p^i) = b as a prime-field linear system.
// Cache the returned plan for multiple b, or ask for its entire kernel.
template<class F>
LinearConsistencyPlan<F> linearized_plan(
        const PolynomialFiniteField<F>& k, const std::vector<std::vector<F>>& c) {
    const auto n = k.degree();
    std::vector<std::vector<F>> a(n, k.zero());
    for (std::size_t j = 0; j < n; ++j) {
        auto v = k.zero(), y = k.zero();
        v[j] = F(1);
        for (const auto& t : c) {
            y = k.add(y, k.mul(t, v));
            v = k.frobenius(v);
        }
        for (std::size_t i = 0; i < n; ++i) a[i][j] = y[i];
    }
    return LinearConsistencyPlan<F>(n, std::move(a));
}

template<class F>
std::optional<std::vector<F>> artin_schreier(
        const PolynomialFiniteField<F>& k, const std::vector<F>& b) {
    auto sol = linearized_plan<F>(k, {k.neg(k.one()), k.one()}).solve(b);
    if (!sol.consistent) return std::nullopt;
    return sol.particular;
}

template<class F>
class ExtensionBasis {
public:
    using E = std::vector<F>;
    using Matrix = std::vector<E>;
private:
    Matrix columns_;
    LinearConsistencyPlan<F> plan_;
    static Matrix transpose(const Matrix& a) {
        Matrix b(a.size(), E(a.size(), F(0)));
        for (std::size_t j = 0; j < a.size(); ++j) {
            if (a[j].size() != a.size()) throw std::invalid_argument("basis shape");
            for (std::size_t i = 0; i < a.size(); ++i) b[i][j] = a[j][i];
        }
        return b;
    }
public:
    explicit ExtensionBasis(Matrix columns)
        : columns_(std::move(columns)), plan_(columns_.size(), transpose(columns_)) {
        if (columns_.empty() || plan_.rank() != columns_.size())
            throw std::invalid_argument("not a basis");
    }
    const Matrix& vectors() const { return columns_; }
    E coordinates(const E& x) const { return plan_.solve(x).particular; }
    E expand(const E& v) const {
        if (v.size() != columns_.size()) throw std::invalid_argument("basis length");
        E x(v.size(), F(0));
        for (std::size_t j = 0; j < v.size(); ++j)
            for (std::size_t i = 0; i < v.size(); ++i) x[i] = x[i] + columns_[j][i] * v[j];
        return x;
    }
    // Dual vectors solve Tr(b_i * x) = delta_ij.
    std::optional<ExtensionBasis> dual(const AlgebraicExtension<F>& k) const {
        const auto n = columns_.size();
        if (k.degree() != n) throw std::invalid_argument("basis degree");
        Matrix a(n, k.zero());
        E tr = k.zero();
        for (std::size_t j = 0; j < n; ++j) tr[j] = k.trace(k.basis(j));
        for (std::size_t i = 0; i < n; ++i) {
            const auto m = k.multiplication_matrix(columns_[i]);
            for (std::size_t j = 0; j < n; ++j)
                for (std::size_t h = 0; h < n; ++h) a[i][j] = a[i][j] + tr[h] * m[h][j];
        }
        LinearConsistencyPlan<F> pairing(n, std::move(a));
        if (pairing.rank() != n) return std::nullopt;
        Matrix d;
        for (std::size_t i = 0; i < n; ++i) d.push_back(pairing.solve(k.basis(i)).particular);
        return ExtensionBasis(std::move(d));
    }
};

template<class F>
bool is_normal(const PolynomialFiniteField<F>& k, const std::vector<F>& x) {
    auto orbit = k.conjugates(x);
    return orbit.size() == k.degree() && LinearConsistencyPlan<F>(k.degree(), orbit).rank() == k.degree();
}

template<class F>
ExtensionBasis<F> normal_basis(const PolynomialFiniteField<F>& k, std::uint64_t seed = 42) {
    std::mt19937_64 gen(seed);
    for (;;) {
        auto x = k.random(gen);
        if (is_normal(k, x)) return ExtensionBasis<F>(k.conjugates(x));
    }
}

} // namespace eez::daily
