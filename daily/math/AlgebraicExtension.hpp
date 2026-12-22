#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/AlgebraicExtension.hpp
// https://28q.github.io/eezCPLibrary/daily/math/AlgebraicExtension.hpp.html
#include "PolynomialExtensionField.hpp"
#include <algorithm>
#include <array>
#include <concepts>
#include <limits>
#include <span>
#include <type_traits>

namespace eez::daily {

// Arithmetic shared by quotient rings and fields. Inversion can fail in a ring.
template<class K>
class ExtensionArithmetic : public K {
public:
    using E = typename K::Element;
    explicit ExtensionArithmetic(K field) : K(std::move(field)) {}
    const K& context() const { return *this; }
    bool is_zero(const E& x) const { return this->add(x, this->zero()) == this->zero(); }
    bool is_one(const E& x) const { return this->add(x, this->zero()) == this->one(); }
    E square(const E& x) const { return this->mul(x, x); }
    E inverse(const E& x) const {
        if (auto y = this->try_inverse(x)) return *y;
        throw std::domain_error("nonunit in extension");
    }
    E divide(const E& x, const E& y) const { return this->mul(x, inverse(y)); }
    E pow_signed(const E& x, std::int64_t n) const {
        if (n >= 0) return this->pow(x, n);
        return this->pow(inverse(x), std::uint64_t(0) - std::uint64_t(n));
    }
    // (x^n, 1 + ... + x^(n-1)). Works even when 1-x is a zero divisor.
    std::pair<E,E> pow_sum(const E& x, std::uint64_t n) const {
        E p = this->one(), s = this->zero();
        for (int i = static_cast<int>(std::bit_width(n)) - 1; i >= 0; --i) {
            s = this->add(s, this->mul(p, s));
            p = square(p);
            if ((n >> i) & 1) {
                s = this->add(s, p);
                p = this->mul(p, x);
            }
        }
        return {p, s};
    }
    E geometric_sum(const E& x, std::uint64_t n) const { return pow_sum(x, n).second; }
    E positive_power_sum(const E& x, std::uint64_t n) const {
        return this->mul(x, geometric_sum(x, n));
    }
    std::vector<E> powers(const E& x, std::size_t n) const {
        std::vector<E> out;
        out.reserve(n);
        E p = this->one();
        for (std::size_t i = 0; i < n; ++i) {
            out.push_back(p);
            if (i + 1 < n) p = this->mul(p, x);
        }
        return out;
    }
    E horner(std::span<const E> c, const E& x) const {
        auto y = this->zero();
        for (auto i = c.size(); i; --i) y = this->add(this->mul(y, x), c[i-1]);
        return y;
    }
    std::optional<std::vector<E>> batch_inverse(std::span<const E> a) const {
        std::vector<E> r;
        r.reserve(a.size());
        auto p = this->one();
        for (const auto& x : a) { r.push_back(p); p = this->mul(p, x); }
        auto t = this->try_inverse(p);
        if (!t) return std::nullopt;
        for (auto i = a.size(); i; --i) {
            r[i-1] = this->mul(*t, r[i-1]);
            *t = this->mul(*t, a[i-1]);
        }
        return r;
    }
};

// F can be any exact field, including another extension. Low coefficients first.
template<class F>
class AlgebraicExtension : public ExtensionArithmetic<PolynomialExtensionField<F>> {
    using Base = ExtensionArithmetic<PolynomialExtensionField<F>>;
public:
    using E = std::vector<F>;
    using Matrix = std::vector<E>;
    explicit AlgebraicExtension(E f) : Base(PolynomialExtensionField<F>(std::move(f))) {}
    static AlgebraicExtension radical(std::size_t k, const F& a) {
        if (!k || k >= E().max_size()) throw std::invalid_argument("radical degree");
        E f(k + 1, F(0));
        f[0] = F(0) - a;
        f[k] = F(1);
        return AlgebraicExtension(std::move(f));
    }
    E basis(std::size_t i) const {
        auto v = this->zero();
        v.at(i) = F(1);
        return v;
    }
    std::optional<F> as_base(const E& x) const {
        check(x);
        if (x != this->constant(x[0])) return std::nullopt;
        return x[0];
    }
    E scale(E x, const F& a) const {
        check(x);
        for (auto& t : x) t = t * a;
        return x;
    }
    Matrix multiplication_matrix(const E& a) const {
        auto n = this->degree();
        Matrix m(n, this->zero());
        E col = a;
        check(col);
        for (std::size_t j = 0; j < n; ++j) {
            for (std::size_t i = 0; i < n; ++i) m[i][j] = col[i];
            if (j + 1 != n) {
                col.insert(col.begin(), F(0));
                col = this->reduce(std::move(col));
            }
        }
        return m;
    }
    // Columns need not be independent. Return a particular solution if consistent.
    std::optional<E> coordinates(const Matrix& columns, const E& x) const {
        check(x);
        auto n = this->degree(), m = columns.size();
        Matrix a(n, E(m + 1, F(0)));
        for (std::size_t j = 0; j < m; ++j) {
            check(columns[j]);
            for (std::size_t i = 0; i < n; ++i) a[i][j] = columns[j][i];
        }
        for (std::size_t i = 0; i < n; ++i) a[i][m] = x[i];
        std::vector<std::size_t> piv;
        for (std::size_t j = 0; j < m && piv.size() < n; ++j) {
            auto r = piv.size(), t = r;
            while (t < n && a[t][j] == F(0)) ++t;
            if (t == n) continue;
            std::swap(a[r], a[t]);
            const F inv = F(1) / a[r][j];
            for (auto& z : a[r]) z = z * inv;
            for (std::size_t i = 0; i < n; ++i) if (i != r) {
                const F c = a[i][j];
                if (c != F(0)) for (auto h = j; h <= m; ++h) a[i][h] = a[i][h] - c * a[r][h];
            }
            piv.push_back(j);
        }
        for (auto i = piv.size(); i < n; ++i) if (a[i][m] != F(0)) return std::nullopt;
        E ans(m, F(0));
        for (std::size_t i = 0; i < piv.size(); ++i) ans[piv[i]] = a[i][m];
        return ans;
    }
    std::optional<E> solve_mul(const E& a, const E& b) const {
        Matrix cols = multiplication_matrix(a);
        for (std::size_t i = 0; i < cols.size(); ++i)
            for (std::size_t j = 0; j < i; ++j) std::swap(cols[i][j], cols[j][i]);
        return coordinates(cols, b);
    }
    F trace(const E& a) const {
        auto m = multiplication_matrix(a);
        F t(0);
        for (std::size_t i = 0; i < m.size(); ++i) t = t + m[i][i];
        return t;
    }
    F trace_pair(const E& a, const E& b) const { return trace(this->mul(a, b)); }
    E minimal_polynomial(const E& a) const { return relation(a, true); }
    E characteristic_polynomial(const E& a) const { return relation(a, false); }
    F norm(const E& a) const {
        F c = characteristic_polynomial(a)[0];
        return this->degree() % 2 ? F(0) - c : c;
    }
    std::optional<E> power_coordinates(const E& a, const E& x) const {
        return coordinates(this->powers(a, this->degree()), x);
    }
    bool generates(const E& a) const { return minimal_polynomial(a).size() > this->degree(); }
    bool is_embedding_image(const AlgebraicExtension& source, const E& y) const {
        return this->is_zero(this->evaluate(source.modulus(), y)) &&
               minimal_polynomial(y).size() == source.degree() + 1;
    }
private:
    void check(const E& x) const {
        if (x.size() != this->degree()) throw std::invalid_argument("coordinate length");
    }
    // Grow invariant subspaces by cyclic chains. Each first dependence gives
    // the characteristic polynomial of the new block modulo all earlier blocks.
    E relation(const E& a, bool first) const {
        check(a);
        const auto n = this->degree();
        Matrix rows(n), repr(n);
        E poly{F(1)};
        std::size_t rank = 0;
        for (std::size_t seed = 0; seed < n && rank < n; ++seed) {
            if (!rows[seed].empty()) continue;
            auto v = basis(seed);
            const auto start = rank;
            for (;;) {
                E r = v, coeff(n + 1, F(0));
                coeff[rank] = F(1);
                std::size_t j = 0;
                for (; j < n; ++j) {
                    if (r[j] == F(0)) continue;
                    if (rows[j].empty()) break;
                    const F c = r[j];
                    for (auto i = j; i < n; ++i) r[i] = r[i] - c * rows[j][i];
                    for (std::size_t i = 0; i < rank; ++i) coeff[i] = coeff[i] - c * repr[j][i];
                }
                if (j == n) {
                    E prod(poly.size() + rank - start, F(0));
                    for (std::size_t i = 0; i < poly.size(); ++i)
                        for (auto h = start; h <= rank; ++h)
                            prod[i+h-start] = prod[i+h-start] + poly[i] * coeff[h];
                    poly.swap(prod);
                    if (first) return poly;
                    break;
                }
                const F t = F(1) / r[j];
                for (auto& x : r) x = x * t;
                for (auto& x : coeff) x = x * t;
                rows[j] = std::move(r);
                repr[j] = std::move(coeff);
                ++rank;
                v = this->mul(v, a);
            }
        }
        return poly;
    }
};

// Inline storage for F[T]/(T^N-D). Neither primality nor irreducibility is assumed.
template<class F, std::size_t N, std::int64_t D>
struct RadicalExtension {
    static_assert(N > 0);
    using Scalar = F;
    std::array<F,N> c;
    constexpr RadicalExtension(F x = F(0)) : c{} { c.fill(F(0)); c[0] = x; }
    template<std::integral I> requires (!std::same_as<I, F>)
    constexpr RadicalExtension(I x) : RadicalExtension(F(x)) {}
    static constexpr RadicalExtension generator() {
        RadicalExtension r;
        if constexpr (N == 1) r.c[0] = F(D);
        else r.c[1] = F(1);
        return r;
    }
    static AlgebraicExtension<F> context() { return AlgebraicExtension<F>::radical(N, F(D)); }
    std::vector<F> coefficients() const { return {c.begin(), c.end()}; }
    friend constexpr bool operator==(const RadicalExtension&, const RadicalExtension&) = default;
    constexpr RadicalExtension& operator+=(const RadicalExtension& y) {
        for (std::size_t i = 0; i < N; ++i) c[i] = c[i] + y.c[i];
        return *this;
    }
    constexpr RadicalExtension& operator-=(const RadicalExtension& y) {
        for (std::size_t i = 0; i < N; ++i) c[i] = c[i] - y.c[i];
        return *this;
    }
    constexpr RadicalExtension& operator*=(const RadicalExtension& y) {
        RadicalExtension z;
        for (std::size_t i = 0; i < N; ++i)
            for (std::size_t j = 0; j < N; ++j) {
                F t = c[i] * y.c[j];
                if (i + j >= N) t = t * F(D);
                z.c[(i+j)%N] = z.c[(i+j)%N] + t;
            }
        return *this = z;
    }
    constexpr RadicalExtension operator-() const { return RadicalExtension() - *this; }
    friend constexpr RadicalExtension operator+(RadicalExtension x, const RadicalExtension& y) { return x += y; }
    friend constexpr RadicalExtension operator-(RadicalExtension x, const RadicalExtension& y) { return x -= y; }
    friend constexpr RadicalExtension operator*(RadicalExtension x, const RadicalExtension& y) { return x *= y; }
    constexpr RadicalExtension square() const { return *this * *this; }
    constexpr RadicalExtension pow(std::uint64_t n) const {
        RadicalExtension x = *this, y(1);
        for (; n; n >>= 1) {
            if (n & 1) y *= x;
            if (n > 1) x *= x;
        }
        return y;
    }
    std::optional<RadicalExtension> try_inverse() const {
        auto a = context().try_inverse(coefficients());
        if (!a) return std::nullopt;
        RadicalExtension r;
        std::copy(a->begin(), a->end(), r.c.begin());
        return r;
    }
    RadicalExtension& operator/=(const RadicalExtension& y) {
        if (auto z = y.try_inverse()) return *this *= *z;
        throw std::domain_error("nonunit radical");
    }
    friend RadicalExtension operator/(RadicalExtension x, const RadicalExtension& y) { return x /= y; }
    F trace() const { return context().trace(coefficients()); }
    F norm() const { return context().norm(coefficients()); }
    std::vector<F> minimal_polynomial() const { return context().minimal_polynomial(coefficients()); }
    std::vector<F> characteristic_polynomial() const { return context().characteristic_polynomial(coefficients()); }
};

} // namespace eez::daily
