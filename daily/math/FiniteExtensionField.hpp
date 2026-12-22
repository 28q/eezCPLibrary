#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/FiniteExtensionField.hpp
// https://28q.github.io/eezCPLibrary/daily/math/FiniteExtensionField.hpp.html
#include "AlgebraicExtension.hpp"
#include "Factor64.hpp"
#include <numeric>
#include <random>

namespace eez::daily {

// Model supplies arithmetic, characteristic(), degree(), index(x), from_index(i).
// The field may have 2^64 elements. Only its group order is stored.
template<class Model>
class FiniteExtensionField : public ExtensionArithmetic<Model> {
    using Base = ExtensionArithmetic<Model>;
    using U = std::uint64_t;
    using W = __uint128_t;
public:
    using E = typename Model::Element;
    using Poly = std::vector<E>;
    struct RootSet { E first, ratio; U count; };

    explicit FiniteExtensionField(Model k) : Base(std::move(k)) {
        const U p = this->characteristic();
        if (!is_prime_64(p) || !this->degree()) throw std::invalid_argument("finite field shape");
        W size = 1;
        for (std::size_t i = 0; i < this->degree(); ++i) {
            size *= p;
            if (size > (W(1) << 64)) throw std::overflow_error("field cardinality exceeds 2^64");
        }
        order_ = static_cast<U>(size - 1);
    }
    U group_order() const { return order_; }
    W cardinality() const { return W(order_) + 1; }
    E at(U i) const {
        if (i > order_) throw std::out_of_range("finite field index");
        return this->from_index(i);
    }
    template<class RNG>
    E random(RNG& gen) const { return at(std::uniform_int_distribution<U>(0, order_)(gen)); }
    E frobenius(E a, U s = 1) const {
        s %= this->degree();
        while (s--) a = this->pow(a, this->characteristic());
        return a;
    }
    E inverse_frobenius(const E& a, U s = 1) const {
        return frobenius(a, this->degree() - s % this->degree());
    }
    bool in_subfield(const E& a, U s) const {
        check_degree(s);
        return frobenius(a, s) == a;
    }
    Poly conjugates(const E& a, U s = 1) const {
        check_degree(s);
        Poly r{a};
        for (auto x = frobenius(a, s); x != a; x = frobenius(x, s)) r.push_back(x);
        return r;
    }
    std::size_t element_degree(const E& x) const { return conjugates(x).size(); }
    E relative_trace(const E& a, U s) const { return relative(a, s, false); }
    E relative_norm(const E& a, U s) const { return relative(a, s, true); }
    E trace(const E& a) const { return relative_trace(a, 1); }
    E norm(const E& a) const { return relative_norm(a, 1); }
    Poly minimal_polynomial(const E& x, U s = 1) const {
        return polynomial_from_roots(conjugates(x, s));
    }
    Poly characteristic_polynomial(const E& x, U s = 1) const {
        check_degree(s);
        auto v = conjugates(x, s);
        const auto n = v.size();
        while (v.size() < this->degree() / s) {
            auto a = v[v.size() % n];
            v.push_back(a);
        }
        return polynomial_from_roots(v);
    }
    Poly polynomial_from_roots(const Poly& roots) const {
        Poly f{this->one()};
        for (const auto& x : roots) {
            f.push_back(this->zero());
            for (auto j = f.size() - 1; j; --j)
                f[j] = this->sub(f[j-1], this->mul(x, f[j]));
            f[0] = this->neg(this->mul(x, f[0]));
        }
        return f;
    }

    U multiplicative_order(const E& x) const {
        if (this->is_zero(x)) throw std::domain_error("order of zero");
        U n = order_;
        for (auto p : factorize_64(order_))
            if (this->is_one(this->pow(x, n / p))) n /= p;
        return n;
    }
    bool is_primitive(const E& x) const {
        return !this->is_zero(x) && multiplicative_order(x) == order_;
    }
    E root_of_unity(U n, U seed = 42) const {
        if (!n || order_ % n) throw std::invalid_argument("unity order");
        if (n == 1) return this->one();
        if (n == 2) return this->neg(this->one());
        auto primes = factorize_64(n);
        primes.erase(std::unique(primes.begin(), primes.end()), primes.end());
        std::mt19937_64 gen(seed);
        for (;;) {
            auto y = this->pow(random(gen), order_ / n);
            if (this->is_zero(y)) continue;
            bool ok = true;
            for (auto p : primes) if (this->is_one(this->pow(y, n / p))) { ok = false; break; }
            if (ok) return y;
        }
    }
    E primitive_element(U seed = 42) const { return root_of_unity(order_, seed); }
    bool is_kth_power(const E& x, U k) const {
        return root_count(x, k) != 0;
    }
    U root_count(const E& x, U k) const {
        if (!k) throw std::invalid_argument("positive root exponent required");
        if (this->is_zero(x)) return 1;
        const U d = std::gcd(order_, k);
        return this->is_one(this->pow(x, order_ / d)) ? d : 0;
    }
    bool is_square(const E& x) const { return is_kth_power(x, 2); }
    int quadratic_character(const E& x) const {
        if (this->is_zero(x)) return 0;
        return is_square(x) ? 1 : -1;
    }
    std::optional<E> sqrt(const E& x, U seed = 42) const {
        if (this->is_zero(x)) return x;
        if (this->characteristic() == 2) return inverse_frobenius(x);
        if (!is_square(x)) return std::nullopt;
        unsigned s = std::countr_zero(order_);
        const U q = order_ >> s;
        E r = this->pow(x, q / 2 + 1);
        if (s == 1) return r;
        E t = this->pow(x, q);
        if (this->is_one(t)) return r;
        E c = root_of_unity(U(1) << s, seed);
        while (!this->is_one(t)) {
            auto v = t;
            unsigned i = 0;
            while (!this->is_one(v)) { v = this->square(v); ++i; }
            E b = this->pow(c, U(1) << (s-i-1));
            c = this->square(b);
            r = this->mul(r, b);
            t = this->mul(t, c);
            s = i;
        }
        return r;
    }

    // Distinct roots only, even if f is inseparable. gcd(f,T^q-T) is split.
    Poly polynomial_roots(Poly f, U seed = 42) const {
        trim(f);
        if (f.empty()) throw std::invalid_argument("zero polynomial");
        if (f.size() == 1) return {};
        monic(f);
        Poly x{this->zero(), this->one()};
        auto h = multiply_mod(power_mod(x, order_, f), x, f);
        subtract(h, x);
        auto g = gcd_poly(std::move(f), std::move(h));
        return split(std::move(g), seed);
    }
    Poly solve_quadratic(const E& a, const E& b, const E& c) const {
        return polynomial_roots({c,b,a});
    }
    std::optional<E> kth_root(const E& x, U k, U seed = 42) const {
        if (k == 2) return sqrt(x, seed);
        const U d = root_count(x, k);
        if (!d) return std::nullopt;
        if (this->is_zero(x) || this->is_one(x)) return x;
        // y^k=x iff y^d=x^((k/d)^-1 mod M), M=(q-1)/d.
        U m = order_ / d;
        E b = this->pow(x, inverse_mod(k / d, m));
        for (U p : factorize_64(d)) {
            // b^m=1. Every p-th root of b lies in the subgroup of order m*p,
            // so no backtracking is needed, even with repeated prime factors.
            if (m % p) b = this->pow(b, inverse_mod(p, m));
            else if (p == 2) b = sqrt(b, seed).value();
            else b = odd_prime_root(b, p, seed);
            m *= p;
        }
        return b;
    }
    std::optional<RootSet> kth_roots(const E& x, U k, U seed = 42) const {
        auto y = kth_root(x, k, seed);
        if (!y) return std::nullopt;
        U d = this->is_zero(x) ? 1 : std::gcd(k, order_);
        return RootSet{*y, root_of_unity(d, seed), d};
    }
    E root_at(const RootSet& roots, U i) const {
        if (i >= roots.count) throw std::out_of_range("root index");
        return this->mul(roots.first, this->pow(roots.ratio, i));
    }
    Poly list_roots(const RootSet& roots, U limit) const {
        if (roots.count > limit || roots.count > Poly().max_size()) throw std::length_error("root limit");
        Poly out;
        out.reserve(roots.count);
        auto x = roots.first;
        for (U i = 0; i < roots.count; ++i) {
            out.push_back(x);
            x = this->mul(x, roots.ratio);
        }
        return out;
    }
private:
    U order_ = 0;
    // Adleman-Manders-Miller for a known p-th power (odd prime p | order).
    // At each step r^p / b has order dividing h. Correct it to order h/p.
    E odd_prime_root(const E& b, U p, U seed) const {
        U t = order_;
        while (t % p == 0) t /= p;
        U h = order_ / t;
        E c = root_of_unity(h, seed);
        E r = this->pow(b, inverse_mod(p, t));
        E e = this->divide(this->pow(r, p), b);
        h /= p;
        const E omega = this->pow(c, h);
        while (h > 1 && !this->is_one(e)) {
            h /= p;
            auto v = this->pow(e, h);
            U i = 0;
            while (!this->is_one(v)) {
                v = this->mul(v, omega);
                ++i;
            }
            r = this->mul(r, this->pow(c, i));
            c = this->pow(c, p);
            e = this->mul(e, this->pow(c, i));
        }
        return r;
    }
    static U inverse_mod(U a, U m) {
        U r = m, t = a % m, x = 0, y = 1;
        while (t) {
            U q = r / t, h = r % t;
            U z = static_cast<U>((W(x) + m - W(q) * y % m) % m);
            r = t; t = h; x = y; y = z;
        }
        return x;
    }
    void check_degree(U s) const {
        if (!s || this->degree() % s) throw std::invalid_argument("subfield degree");
    }
    E relative(E x, U s, bool product) const {
        check_degree(s);
        E ans = x;
        for (U i = s; i < this->degree(); i += s) {
            x = frobenius(x, s);
            ans = product ? this->mul(ans, x) : this->add(ans, x);
        }
        return ans;
    }
    void trim(Poly& f) const {
        while (!f.empty() && f.back() == this->zero()) f.pop_back();
    }
    void monic(Poly& f) const {
        if (f.empty() || f.back() == this->one()) return;
        E c = this->inverse(f.back());
        for (auto& x : f) x = this->mul(x, c);
    }
    void subtract(Poly& f, const Poly& g) const {
        if (g.size() > f.size()) f.resize(g.size(), this->zero());
        for (std::size_t i = 0; i < g.size(); ++i) f[i] = this->sub(f[i], g[i]);
        trim(f);
    }
    // Monic divisor. Optionally record the quotient during long division.
    void reduce_poly(Poly& a, const Poly& b, Poly* quotient = nullptr) const {
        if (quotient && a.size() >= b.size()) quotient->resize(a.size()-b.size()+1, this->zero());
        while (a.size() >= b.size()) {
            auto i = a.size() - b.size();
            E c = a.back();
            if (quotient) (*quotient)[i] = c;
            a.pop_back();
            if (c == this->zero()) continue;
            for (std::size_t j = 0; j + 1 < b.size(); ++j)
                a[i+j] = this->sub(a[i+j], this->mul(c, b[j]));
        }
        trim(a);
    }
    Poly gcd_poly(Poly a, Poly b) const {
        while (!b.empty()) {
            monic(b);
            reduce_poly(a, b);
            a.swap(b);
        }
        monic(a);
        return a;
    }
    Poly multiply_mod(const Poly& a, const Poly& b, const Poly& f) const {
        if (a.empty() || b.empty()) return {};
        Poly c(a.size() + b.size() - 1, this->zero());
        for (std::size_t i = 0; i < a.size(); ++i)
            for (std::size_t j = 0; j < b.size(); ++j)
                c[i+j] = this->add(c[i+j], this->mul(a[i], b[j]));
        reduce_poly(c, f);
        return c;
    }
    Poly power_mod(Poly a, U n, const Poly& f) const {
        Poly b{this->one()};
        for (; n; n >>= 1) {
            if (n & 1) b = multiply_mod(a, b, f);
            if (n > 1) a = multiply_mod(a, a, f);
        }
        return b;
    }
    // Cantor-Zassenhaus on a product of distinct linear factors.
    Poly split(Poly f, U seed) const {
        std::mt19937_64 gen(seed);
        std::vector<Poly> todo;
        todo.push_back(std::move(f));
        Poly result;
        while (!todo.empty()) {
            auto a = std::move(todo.back());
            todo.pop_back();
            if (a.size() <= 1) continue;
            if (a.size() == 2) {
                result.push_back(this->neg(a[0]));
                continue;
            }
            for (;;) {
                Poly h(a.size()-1, this->zero());
                for (auto& c : h) c = random(gen);
                trim(h);
                if (this->characteristic() == 2) {
                    auto v = h;
                    for (std::size_t j = 1; j < this->degree(); ++j) {
                        v = multiply_mod(v, v, a);
                        subtract(h, v);
                    }
                } else {
                    h = power_mod(std::move(h), order_ / 2, a);
                    subtract(h, Poly{this->one()});
                }
                auto g = gcd_poly(a, std::move(h));
                if (g.size() <= 1 || g.size() == a.size()) continue;
                Poly q;
                reduce_poly(a, g, &q);
                if (g.size() > q.size()) g.swap(q);
                todo.push_back(std::move(q));
                todo.push_back(std::move(g));
                break;
            }
        }
        return result;
    }
};
} // namespace eez::daily
