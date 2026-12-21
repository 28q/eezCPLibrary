#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PolynomialExtensionField.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html
#include <bit>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Arithmetic in F[X]/(modulus). F is an exact field; the quotient is a field
// if the supplied monic modulus is irreducible. Coordinates are low to high.
template<class F>
class PolynomialExtensionField {
public:
    using Scalar = F;
    using Element = std::vector<F>;

private:
    Element mod_;

    void check(const Element& a) const {
        if (a.size() != degree()) throw std::invalid_argument("extension element length");
    }

    static void trim(Element& a) {
        while (!a.empty() && a.back() == F(0)) a.pop_back();
    }

    // Subtract q * X^shift * b in place; the caller provides enough space.
    static void sub_shift(Element& a, const Element& b, std::size_t count,
                          std::size_t shift, const F& q) {
        for (std::size_t j = 0; j < count; ++j)
            a[shift + j] = a[shift + j] - q * b[j];
    }

public:
    explicit PolynomialExtensionField(Element monic_modulus) : mod_(std::move(monic_modulus)) {
        if (mod_.size() < 2 || !(mod_.back() == F(1)))
            throw std::invalid_argument("expected a monic modulus of positive degree");
    }

    std::size_t degree() const noexcept { return mod_.size() - 1; }
    const Element& modulus() const noexcept { return mod_; }
    Element zero() const { return Element(degree(), F(0)); }
    Element constant(const F& a) const { auto r = zero(); r[0] = a; return r; }
    Element one() const { return constant(F(1)); }
    Element generator() const { return reduce({F(0), F(1)}); }

    // Unlike arithmetic operations, reduce accepts any polynomial length.
    Element reduce(Element a) const {
        const auto d = degree();
        while (a.size() > d) {
            const auto q = a.back();
            a.pop_back();
            if (!(q == F(0))) sub_shift(a, mod_, d, a.size() - d, q);
        }
        a.resize(d, F(0));
        return a;
    }

    Element add(Element a, const Element& b) const {
        check(a); check(b);
        for (std::size_t i = 0; i < degree(); ++i) a[i] = a[i] + b[i];
        return a;
    }
    Element sub(Element a, const Element& b) const {
        check(a); check(b);
        for (std::size_t i = 0; i < degree(); ++i) a[i] = a[i] - b[i];
        return a;
    }
    Element neg(Element a) const {
        check(a);
        for (auto& v : a) v = F(0) - v;
        return a;
    }
    Element mul(const Element& a, const Element& b) const {
        check(a); check(b);
        Element c(degree() + (degree() - 1), F(0));
        for (std::size_t i = 0; i < degree(); ++i)
            for (std::size_t j = 0; j < degree(); ++j)
                c[i+j] = c[i+j] + a[i] * b[j];
        return reduce(std::move(c));
    }

    Element pow(Element a, std::uint64_t e) const {
        check(a);
        if (e == 0) return one();
        auto r = a;
        auto bit = std::uint64_t{1} << (std::bit_width(e)-1);
        while ((bit >>= 1) != 0) {
            r = mul(r, r);
            if (e & bit) r = mul(r, a);
        }
        return r;
    }

    // Extended Euclid: r_i == t_i * a (mod mod_). The final nonzero r
    // is a unit precisely when it is constant. This works for reducible mod_ too.
    std::optional<Element> try_inverse(Element a) const {
        check(a);
        trim(a);
        Element r0 = mod_, t0, t1{F(1)};
        while (!a.empty()) {
            const F inv_lead = F(1) / a.back();
            const auto n = r0.size() - a.size() + 1;
            // Polynomial long division; update the Bezout coefficient directly.
            if (!t1.empty() && t0.size() < (n-1) + t1.size())
                t0.resize((n-1) + t1.size(), F(0));
            while (r0.size() >= a.size()) {
                const auto shift = r0.size() - a.size();
                const F q = r0.back() * inv_lead;
                r0.pop_back();
                sub_shift(r0, a, a.size()-1, shift, q);
                sub_shift(t0, t1, t1.size(), shift, q);
                trim(r0);
            }
            trim(t0);
            r0.swap(a); t0.swap(t1);
        }
        if (r0.size() != 1) return std::nullopt;
        const F scale = F(1) / r0[0];
        for (auto& v : t0) v = v * scale;
        t0.resize(degree(), F(0));
        return t0;
    }

    std::optional<Element> try_divide(const Element& a, const Element& b) const {
        check(a);
        if (auto inv = try_inverse(b)) return mul(a, *inv);
        return std::nullopt;
    }

    // Evaluate a polynomial over F at an extension element (Horner).
    Element evaluate(const Element& polynomial, const Element& a) const {
        check(a);
        if (polynomial.empty()) return zero();
        auto r = constant(polynomial.back());
        for (std::size_t i = polynomial.size()-1; i > 0; --i) {
            r = mul(r, a);
            r[0] = r[0] + polynomial[i-1];
        }
        return r;
    }
};

}  // namespace eez::daily
