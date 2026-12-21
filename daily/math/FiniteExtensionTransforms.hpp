#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/FiniteExtensionTransforms.hpp
// https://28q.github.io/eezCPLibrary/daily/math/FiniteExtensionTransforms.hpp.html
#include "PolynomialExtensionField.hpp"
#include "../linear-algebra/MatrixKrylov.hpp"
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// F is the prime field of characteristic p; K's modulus must be irreducible.
template<class F>
class FiniteExtensionTransforms {
public:
    using Field = PolynomialExtensionField<F>;
    using Element = typename Field::Element;

private:
    Field k_;
    std::vector<Element> columns_;  // coordinates of (X^i)^p
    Element traces_;               // Tr(X^i)

    void check(const Element& a) const {
        if (a.size() != k_.degree()) throw std::invalid_argument("extension element length");
    }
    void subfield(std::size_t s) const {
        if (!s || k_.degree() % s) throw std::invalid_argument("subfield degree must divide extension degree");
    }
    Element step(const Element& a) const {
        auto b = k_.zero();
        for (std::size_t j = 0; j < a.size(); ++j)
            if (!(a[j] == F(0)))
                for (std::size_t i = 0; i < b.size(); ++i) b[i] = b[i] + a[j] * columns_[j][i];
        return b;
    }
    Element relative(const Element& a, std::size_t s, bool product) const {
        check(a); subfield(s);
        auto b = a, r = a;
        for (std::size_t i = 1; i < k_.degree() / s; ++i) {
            for (std::size_t j = 0; j < s; ++j) b = step(b);
            r = product ? k_.mul(r, b) : k_.add(r, b);
        }
        return r;
    }

public:
    explicit FiniteExtensionTransforms(Field k, std::uint64_t p = F::modulus())
        : k_(std::move(k)), traces_(k_.zero()) {
        if (p < 2 || !(F(p) == F(0))) throw std::invalid_argument("incompatible characteristic");
        if constexpr (requires { F::modulus(); }) {
            if (p != F::modulus()) throw std::invalid_argument("base modulus mismatch");
        }
        const auto d = k_.degree();
        columns_.reserve(d);
        columns_.push_back(k_.one());
        if (d > 1) {
            const auto xp = k_.pow(k_.generator(), p);
            columns_.push_back(xp);
            for (std::size_t i = 2; i < d; ++i) columns_.push_back(k_.mul(columns_.back(), xp));
        }
        // Newton sums of the defining polynomial; no division by i in characteristic p.
        const auto& m = k_.modulus();
        traces_[0] = F(d);
        for (std::size_t i = 1; i < d; ++i) {
            auto sum = F(i) * m[d-i];
            for (std::size_t j = 1; j < i; ++j) sum = sum + m[d-j] * traces_[i-j];
            traces_[i] = F(0) - sum;
        }
    }

    Element frobenius(Element a, std::uint64_t steps = 1) const {
        check(a);
        for (auto n = steps % k_.degree(); n; --n) a = step(a);
        return a;
    }
    bool in_subfield(const Element& a, std::size_t s) const {
        subfield(s);
        return frobenius(a, s) == a;
    }
    std::vector<Element> conjugates(const Element& a) const {
        check(a);
        std::vector<Element> orbit{a};
        for (;;) {
            auto next = step(orbit.back());
            if (next == a) return orbit;
            if (orbit.size() == k_.degree()) throw std::domain_error("Frobenius orbit does not close");
            orbit.push_back(std::move(next));
        }
    }
    F trace(const Element& a) const {
        check(a);
        F r(0);
        for (std::size_t i = 0; i < a.size(); ++i) r = r + a[i] * traces_[i];
        return r;
    }
    F norm(const Element& a) const { return relative(a, 1, true)[0]; }
    Element relative_trace(const Element& a, std::size_t s) const {
        if (s == 1) return k_.constant(trace(a));
        return relative(a, s, false);
    }
    Element relative_norm(const Element& a, std::size_t s) const { return relative(a, s, true); }

    // First linear dependence of 1, a, a^2, ... over F.
    std::vector<F> minimal_polynomial(const Element& a) const {
        check(a);
        auto one = k_.one();
        MatrixKrylov<F> plan(one, F(0), F(1), [&](std::span<const F> v) {
            return k_.mul(a, Element(v.begin(), v.end()));
        }, [](const F& x) { return F(1) / x; });
        auto m = plan.recurrence();
        for (auto& c : m) c = F(0) - c;
        m.push_back(F(1));
        return m;
    }
};

}  // namespace eez::daily
