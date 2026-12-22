---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/PolynomialExtensionField.hpp
    title: "\u591A\u9805\u5F0F\u3092\u6CD5\u3068\u3059\u308B\u4F53\u62E1\u5927\u30FB\
      \u5270\u4F59\u74B0\u306E\u56DB\u5247\u6F14\u7B97"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/math/FieldExtension.hpp
    title: "\u4F53\u62E1\u5927\u306E\u7D71\u4E00 API\u30FB\u5E73\u65B9\u6839\u30FB\
      k \u4E57\u6839\u30FB\u4EE3\u6570\u62E1\u5927\u3068\u6709\u9650\u4F53"
  - icon: ':warning:'
    path: daily/math/FiniteExtensionField.hpp
    title: "\u6709\u9650\u4F53\u30D5\u30A1\u30AF\u30C8\u30EA\u304C\u8FD4\u3059\u6F14\
      \u7B97\u30AA\u30D6\u30B8\u30A7\u30AF\u30C8"
  - icon: ':warning:'
    path: tests/unified_field_extension.cpp
    title: tests/unified_field_extension.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/AlgebraicExtension.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/AlgebraicExtension.hpp
  bundledCode: "#line 2 \"daily/math/AlgebraicExtension.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/AlgebraicExtension.hpp.html\n\
    #line 2 \"daily/math/PolynomialExtensionField.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Arithmetic in F[X]/(modulus). F is an exact field; the quotient is a\
    \ field\n// if the supplied monic modulus is irreducible. Coordinates are low\
    \ to high.\ntemplate<class F>\nclass PolynomialExtensionField {\npublic:\n   \
    \ using Scalar = F;\n    using Element = std::vector<F>;\n\nprivate:\n    Element\
    \ mod_;\n\n    void check(const Element& a) const {\n        if (a.size() != degree())\
    \ throw std::invalid_argument(\"extension element length\");\n    }\n\n    static\
    \ void trim(Element& a) {\n        while (!a.empty() && a.back() == F(0)) a.pop_back();\n\
    \    }\n\n    // Subtract q * X^shift * b in place; the caller provides enough\
    \ space.\n    static void sub_shift(Element& a, const Element& b, std::size_t\
    \ count,\n                          std::size_t shift, const F& q) {\n       \
    \ for (std::size_t j = 0; j < count; ++j)\n            a[shift + j] = a[shift\
    \ + j] - q * b[j];\n    }\n\npublic:\n    explicit PolynomialExtensionField(Element\
    \ monic_modulus) : mod_(std::move(monic_modulus)) {\n        if (mod_.size() <\
    \ 2 || !(mod_.back() == F(1)))\n            throw std::invalid_argument(\"expected\
    \ a monic modulus of positive degree\");\n    }\n\n    std::size_t degree() const\
    \ noexcept { return mod_.size() - 1; }\n    const Element& modulus() const noexcept\
    \ { return mod_; }\n    Element zero() const { return Element(degree(), F(0));\
    \ }\n    Element constant(const F& a) const { auto r = zero(); r[0] = a; return\
    \ r; }\n    Element one() const { return constant(F(1)); }\n    Element generator()\
    \ const { return reduce({F(0), F(1)}); }\n\n    // Unlike arithmetic operations,\
    \ reduce accepts any polynomial length.\n    Element reduce(Element a) const {\n\
    \        const auto d = degree();\n        while (a.size() > d) {\n          \
    \  const auto q = a.back();\n            a.pop_back();\n            if (!(q ==\
    \ F(0))) sub_shift(a, mod_, d, a.size() - d, q);\n        }\n        a.resize(d,\
    \ F(0));\n        return a;\n    }\n\n    Element add(Element a, const Element&\
    \ b) const {\n        check(a); check(b);\n        for (std::size_t i = 0; i <\
    \ degree(); ++i) a[i] = a[i] + b[i];\n        return a;\n    }\n    Element sub(Element\
    \ a, const Element& b) const {\n        check(a); check(b);\n        for (std::size_t\
    \ i = 0; i < degree(); ++i) a[i] = a[i] - b[i];\n        return a;\n    }\n  \
    \  Element neg(Element a) const {\n        check(a);\n        for (auto& v : a)\
    \ v = F(0) - v;\n        return a;\n    }\n    Element mul(const Element& a, const\
    \ Element& b) const {\n        check(a); check(b);\n        Element c(degree()\
    \ + (degree() - 1), F(0));\n        for (std::size_t i = 0; i < degree(); ++i)\n\
    \            for (std::size_t j = 0; j < degree(); ++j)\n                c[i+j]\
    \ = c[i+j] + a[i] * b[j];\n        return reduce(std::move(c));\n    }\n\n   \
    \ Element pow(Element a, std::uint64_t e) const {\n        check(a);\n       \
    \ if (e == 0) return one();\n        auto r = a;\n        auto bit = std::uint64_t{1}\
    \ << (std::bit_width(e)-1);\n        while ((bit >>= 1) != 0) {\n            r\
    \ = mul(r, r);\n            if (e & bit) r = mul(r, a);\n        }\n        return\
    \ r;\n    }\n\n    // Extended Euclid: r_i == t_i * a (mod mod_). The final nonzero\
    \ r\n    // is a unit precisely when it is constant. This works for reducible\
    \ mod_ too.\n    std::optional<Element> try_inverse(Element a) const {\n     \
    \   check(a);\n        trim(a);\n        Element r0 = mod_, t0, t1{F(1)};\n  \
    \      while (!a.empty()) {\n            const F inv_lead = F(1) / a.back();\n\
    \            const auto n = r0.size() - a.size() + 1;\n            // Polynomial\
    \ long division; update the Bezout coefficient directly.\n            if (!t1.empty()\
    \ && t0.size() < (n-1) + t1.size())\n                t0.resize((n-1) + t1.size(),\
    \ F(0));\n            while (r0.size() >= a.size()) {\n                const auto\
    \ shift = r0.size() - a.size();\n                const F q = r0.back() * inv_lead;\n\
    \                r0.pop_back();\n                sub_shift(r0, a, a.size()-1,\
    \ shift, q);\n                sub_shift(t0, t1, t1.size(), shift, q);\n      \
    \          trim(r0);\n            }\n            trim(t0);\n            r0.swap(a);\
    \ t0.swap(t1);\n        }\n        if (r0.size() != 1) return std::nullopt;\n\
    \        const F scale = F(1) / r0[0];\n        for (auto& v : t0) v = v * scale;\n\
    \        t0.resize(degree(), F(0));\n        return t0;\n    }\n\n    std::optional<Element>\
    \ try_divide(const Element& a, const Element& b) const {\n        check(a);\n\
    \        if (auto inv = try_inverse(b)) return mul(a, *inv);\n        return std::nullopt;\n\
    \    }\n\n    // Evaluate a polynomial over F at an extension element (Horner).\n\
    \    Element evaluate(const Element& polynomial, const Element& a) const {\n \
    \       check(a);\n        if (polynomial.empty()) return zero();\n        auto\
    \ r = constant(polynomial.back());\n        for (std::size_t i = polynomial.size()-1;\
    \ i > 0; --i) {\n            r = mul(r, a);\n            r[0] = r[0] + polynomial[i-1];\n\
    \        }\n        return r;\n    }\n};\n\n}  // namespace eez::daily\n#line\
    \ 4 \"daily/math/AlgebraicExtension.hpp\"\n#include <algorithm>\n#include <array>\n\
    #include <concepts>\n#include <limits>\n#include <span>\n#include <type_traits>\n\
    \nnamespace eez::daily {\n\n// Arithmetic shared by quotient rings and fields.\
    \ Inversion can fail in a ring.\ntemplate<class K>\nclass ExtensionArithmetic\
    \ : public K {\npublic:\n    using E = typename K::Element;\n    explicit ExtensionArithmetic(K\
    \ field) : K(std::move(field)) {}\n    const K& context() const { return *this;\
    \ }\n    bool is_zero(const E& x) const { return this->add(x, this->zero()) ==\
    \ this->zero(); }\n    bool is_one(const E& x) const { return this->add(x, this->zero())\
    \ == this->one(); }\n    E square(const E& x) const { return this->mul(x, x);\
    \ }\n    E inverse(const E& x) const {\n        if (auto y = this->try_inverse(x))\
    \ return *y;\n        throw std::domain_error(\"nonunit in extension\");\n   \
    \ }\n    E divide(const E& x, const E& y) const { return this->mul(x, inverse(y));\
    \ }\n    E pow_signed(const E& x, std::int64_t n) const {\n        if (n >= 0)\
    \ return this->pow(x, n);\n        return this->pow(inverse(x), std::uint64_t(0)\
    \ - std::uint64_t(n));\n    }\n    // (x^n, 1 + ... + x^(n-1)). Works even when\
    \ 1-x is a zero divisor.\n    std::pair<E,E> pow_sum(const E& x, std::uint64_t\
    \ n) const {\n        E p = this->one(), s = this->zero();\n        for (int i\
    \ = static_cast<int>(std::bit_width(n)) - 1; i >= 0; --i) {\n            s = this->add(s,\
    \ this->mul(p, s));\n            p = square(p);\n            if ((n >> i) & 1)\
    \ {\n                s = this->add(s, p);\n                p = this->mul(p, x);\n\
    \            }\n        }\n        return {p, s};\n    }\n    E geometric_sum(const\
    \ E& x, std::uint64_t n) const { return pow_sum(x, n).second; }\n    E positive_power_sum(const\
    \ E& x, std::uint64_t n) const {\n        return this->mul(x, geometric_sum(x,\
    \ n));\n    }\n    std::vector<E> powers(const E& x, std::size_t n) const {\n\
    \        std::vector<E> out;\n        out.reserve(n);\n        E p = this->one();\n\
    \        for (std::size_t i = 0; i < n; ++i) {\n            out.push_back(p);\n\
    \            if (i + 1 < n) p = this->mul(p, x);\n        }\n        return out;\n\
    \    }\n    E horner(std::span<const E> c, const E& x) const {\n        auto y\
    \ = this->zero();\n        for (auto i = c.size(); i; --i) y = this->add(this->mul(y,\
    \ x), c[i-1]);\n        return y;\n    }\n    std::optional<std::vector<E>> batch_inverse(std::span<const\
    \ E> a) const {\n        std::vector<E> r;\n        r.reserve(a.size());\n   \
    \     auto p = this->one();\n        for (const auto& x : a) { r.push_back(p);\
    \ p = this->mul(p, x); }\n        auto t = this->try_inverse(p);\n        if (!t)\
    \ return std::nullopt;\n        for (auto i = a.size(); i; --i) {\n          \
    \  r[i-1] = this->mul(*t, r[i-1]);\n            *t = this->mul(*t, a[i-1]);\n\
    \        }\n        return r;\n    }\n};\n\n// F can be any exact field, including\
    \ another extension. Low coefficients first.\ntemplate<class F>\nclass AlgebraicExtension\
    \ : public ExtensionArithmetic<PolynomialExtensionField<F>> {\n    using Base\
    \ = ExtensionArithmetic<PolynomialExtensionField<F>>;\npublic:\n    using E =\
    \ std::vector<F>;\n    using Matrix = std::vector<E>;\n    explicit AlgebraicExtension(E\
    \ f) : Base(PolynomialExtensionField<F>(std::move(f))) {}\n    static AlgebraicExtension\
    \ radical(std::size_t k, const F& a) {\n        if (!k || k >= E().max_size())\
    \ throw std::invalid_argument(\"radical degree\");\n        E f(k + 1, F(0));\n\
    \        f[0] = F(0) - a;\n        f[k] = F(1);\n        return AlgebraicExtension(std::move(f));\n\
    \    }\n    E basis(std::size_t i) const {\n        auto v = this->zero();\n \
    \       v.at(i) = F(1);\n        return v;\n    }\n    std::optional<F> as_base(const\
    \ E& x) const {\n        check(x);\n        if (x != this->constant(x[0])) return\
    \ std::nullopt;\n        return x[0];\n    }\n    E scale(E x, const F& a) const\
    \ {\n        check(x);\n        for (auto& t : x) t = t * a;\n        return x;\n\
    \    }\n    Matrix multiplication_matrix(const E& a) const {\n        auto n =\
    \ this->degree();\n        Matrix m(n, this->zero());\n        E col = a;\n  \
    \      check(col);\n        for (std::size_t j = 0; j < n; ++j) {\n          \
    \  for (std::size_t i = 0; i < n; ++i) m[i][j] = col[i];\n            if (j +\
    \ 1 != n) {\n                col.insert(col.begin(), F(0));\n                col\
    \ = this->reduce(std::move(col));\n            }\n        }\n        return m;\n\
    \    }\n    // Columns need not be independent. Return a particular solution if\
    \ consistent.\n    std::optional<E> coordinates(const Matrix& columns, const E&\
    \ x) const {\n        check(x);\n        auto n = this->degree(), m = columns.size();\n\
    \        Matrix a(n, E(m + 1, F(0)));\n        for (std::size_t j = 0; j < m;\
    \ ++j) {\n            check(columns[j]);\n            for (std::size_t i = 0;\
    \ i < n; ++i) a[i][j] = columns[j][i];\n        }\n        for (std::size_t i\
    \ = 0; i < n; ++i) a[i][m] = x[i];\n        std::vector<std::size_t> piv;\n  \
    \      for (std::size_t j = 0; j < m && piv.size() < n; ++j) {\n            auto\
    \ r = piv.size(), t = r;\n            while (t < n && a[t][j] == F(0)) ++t;\n\
    \            if (t == n) continue;\n            std::swap(a[r], a[t]);\n     \
    \       const F inv = F(1) / a[r][j];\n            for (auto& z : a[r]) z = z\
    \ * inv;\n            for (std::size_t i = 0; i < n; ++i) if (i != r) {\n    \
    \            const F c = a[i][j];\n                if (c != F(0)) for (auto h\
    \ = j; h <= m; ++h) a[i][h] = a[i][h] - c * a[r][h];\n            }\n        \
    \    piv.push_back(j);\n        }\n        for (auto i = piv.size(); i < n; ++i)\
    \ if (a[i][m] != F(0)) return std::nullopt;\n        E ans(m, F(0));\n       \
    \ for (std::size_t i = 0; i < piv.size(); ++i) ans[piv[i]] = a[i][m];\n      \
    \  return ans;\n    }\n    std::optional<E> solve_mul(const E& a, const E& b)\
    \ const {\n        Matrix cols = multiplication_matrix(a);\n        for (std::size_t\
    \ i = 0; i < cols.size(); ++i)\n            for (std::size_t j = 0; j < i; ++j)\
    \ std::swap(cols[i][j], cols[j][i]);\n        return coordinates(cols, b);\n \
    \   }\n    F trace(const E& a) const {\n        auto m = multiplication_matrix(a);\n\
    \        F t(0);\n        for (std::size_t i = 0; i < m.size(); ++i) t = t + m[i][i];\n\
    \        return t;\n    }\n    F trace_pair(const E& a, const E& b) const { return\
    \ trace(this->mul(a, b)); }\n    E minimal_polynomial(const E& a) const { return\
    \ relation(a, true); }\n    E characteristic_polynomial(const E& a) const { return\
    \ relation(a, false); }\n    F norm(const E& a) const {\n        F c = characteristic_polynomial(a)[0];\n\
    \        return this->degree() % 2 ? F(0) - c : c;\n    }\n    std::optional<E>\
    \ power_coordinates(const E& a, const E& x) const {\n        return coordinates(this->powers(a,\
    \ this->degree()), x);\n    }\n    bool generates(const E& a) const { return minimal_polynomial(a).size()\
    \ > this->degree(); }\n    bool is_embedding_image(const AlgebraicExtension& source,\
    \ const E& y) const {\n        return this->is_zero(this->evaluate(source.modulus(),\
    \ y)) &&\n               minimal_polynomial(y).size() == source.degree() + 1;\n\
    \    }\nprivate:\n    void check(const E& x) const {\n        if (x.size() !=\
    \ this->degree()) throw std::invalid_argument(\"coordinate length\");\n    }\n\
    \    // Grow invariant subspaces by cyclic chains. Each first dependence gives\n\
    \    // the characteristic polynomial of the new block modulo all earlier blocks.\n\
    \    E relation(const E& a, bool first) const {\n        check(a);\n        const\
    \ auto n = this->degree();\n        Matrix rows(n), repr(n);\n        E poly{F(1)};\n\
    \        std::size_t rank = 0;\n        for (std::size_t seed = 0; seed < n &&\
    \ rank < n; ++seed) {\n            if (!rows[seed].empty()) continue;\n      \
    \      auto v = basis(seed);\n            const auto start = rank;\n         \
    \   for (;;) {\n                E r = v, coeff(n + 1, F(0));\n               \
    \ coeff[rank] = F(1);\n                std::size_t j = 0;\n                for\
    \ (; j < n; ++j) {\n                    if (r[j] == F(0)) continue;\n        \
    \            if (rows[j].empty()) break;\n                    const F c = r[j];\n\
    \                    for (auto i = j; i < n; ++i) r[i] = r[i] - c * rows[j][i];\n\
    \                    for (std::size_t i = 0; i < rank; ++i) coeff[i] = coeff[i]\
    \ - c * repr[j][i];\n                }\n                if (j == n) {\n      \
    \              E prod(poly.size() + rank - start, F(0));\n                   \
    \ for (std::size_t i = 0; i < poly.size(); ++i)\n                        for (auto\
    \ h = start; h <= rank; ++h)\n                            prod[i+h-start] = prod[i+h-start]\
    \ + poly[i] * coeff[h];\n                    poly.swap(prod);\n              \
    \      if (first) return poly;\n                    break;\n                }\n\
    \                const F t = F(1) / r[j];\n                for (auto& x : r) x\
    \ = x * t;\n                for (auto& x : coeff) x = x * t;\n               \
    \ rows[j] = std::move(r);\n                repr[j] = std::move(coeff);\n     \
    \           ++rank;\n                v = this->mul(v, a);\n            }\n   \
    \     }\n        return poly;\n    }\n};\n\n// Inline storage for F[T]/(T^N-D).\
    \ Neither primality nor irreducibility is assumed.\ntemplate<class F, std::size_t\
    \ N, std::int64_t D>\nstruct RadicalExtension {\n    static_assert(N > 0);\n \
    \   using Scalar = F;\n    std::array<F,N> c;\n    constexpr RadicalExtension(F\
    \ x = F(0)) : c{} { c.fill(F(0)); c[0] = x; }\n    template<std::integral I> requires\
    \ (!std::same_as<I, F>)\n    constexpr RadicalExtension(I x) : RadicalExtension(F(x))\
    \ {}\n    static constexpr RadicalExtension generator() {\n        RadicalExtension\
    \ r;\n        if constexpr (N == 1) r.c[0] = F(D);\n        else r.c[1] = F(1);\n\
    \        return r;\n    }\n    static AlgebraicExtension<F> context() { return\
    \ AlgebraicExtension<F>::radical(N, F(D)); }\n    std::vector<F> coefficients()\
    \ const { return {c.begin(), c.end()}; }\n    friend constexpr bool operator==(const\
    \ RadicalExtension&, const RadicalExtension&) = default;\n    constexpr RadicalExtension&\
    \ operator+=(const RadicalExtension& y) {\n        for (std::size_t i = 0; i <\
    \ N; ++i) c[i] = c[i] + y.c[i];\n        return *this;\n    }\n    constexpr RadicalExtension&\
    \ operator-=(const RadicalExtension& y) {\n        for (std::size_t i = 0; i <\
    \ N; ++i) c[i] = c[i] - y.c[i];\n        return *this;\n    }\n    constexpr RadicalExtension&\
    \ operator*=(const RadicalExtension& y) {\n        RadicalExtension z;\n     \
    \   for (std::size_t i = 0; i < N; ++i)\n            for (std::size_t j = 0; j\
    \ < N; ++j) {\n                F t = c[i] * y.c[j];\n                if (i + j\
    \ >= N) t = t * F(D);\n                z.c[(i+j)%N] = z.c[(i+j)%N] + t;\n    \
    \        }\n        return *this = z;\n    }\n    constexpr RadicalExtension operator-()\
    \ const { return RadicalExtension() - *this; }\n    friend constexpr RadicalExtension\
    \ operator+(RadicalExtension x, const RadicalExtension& y) { return x += y; }\n\
    \    friend constexpr RadicalExtension operator-(RadicalExtension x, const RadicalExtension&\
    \ y) { return x -= y; }\n    friend constexpr RadicalExtension operator*(RadicalExtension\
    \ x, const RadicalExtension& y) { return x *= y; }\n    constexpr RadicalExtension\
    \ square() const { return *this * *this; }\n    constexpr RadicalExtension pow(std::uint64_t\
    \ n) const {\n        RadicalExtension x = *this, y(1);\n        for (; n; n >>=\
    \ 1) {\n            if (n & 1) y *= x;\n            if (n > 1) x *= x;\n     \
    \   }\n        return y;\n    }\n    std::optional<RadicalExtension> try_inverse()\
    \ const {\n        auto a = context().try_inverse(coefficients());\n        if\
    \ (!a) return std::nullopt;\n        RadicalExtension r;\n        std::copy(a->begin(),\
    \ a->end(), r.c.begin());\n        return r;\n    }\n    RadicalExtension& operator/=(const\
    \ RadicalExtension& y) {\n        if (auto z = y.try_inverse()) return *this *=\
    \ *z;\n        throw std::domain_error(\"nonunit radical\");\n    }\n    friend\
    \ RadicalExtension operator/(RadicalExtension x, const RadicalExtension& y) {\
    \ return x /= y; }\n    F trace() const { return context().trace(coefficients());\
    \ }\n    F norm() const { return context().norm(coefficients()); }\n    std::vector<F>\
    \ minimal_polynomial() const { return context().minimal_polynomial(coefficients());\
    \ }\n    std::vector<F> characteristic_polynomial() const { return context().characteristic_polynomial(coefficients());\
    \ }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/AlgebraicExtension.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/AlgebraicExtension.hpp.html\n\
    #include \"PolynomialExtensionField.hpp\"\n#include <algorithm>\n#include <array>\n\
    #include <concepts>\n#include <limits>\n#include <span>\n#include <type_traits>\n\
    \nnamespace eez::daily {\n\n// Arithmetic shared by quotient rings and fields.\
    \ Inversion can fail in a ring.\ntemplate<class K>\nclass ExtensionArithmetic\
    \ : public K {\npublic:\n    using E = typename K::Element;\n    explicit ExtensionArithmetic(K\
    \ field) : K(std::move(field)) {}\n    const K& context() const { return *this;\
    \ }\n    bool is_zero(const E& x) const { return this->add(x, this->zero()) ==\
    \ this->zero(); }\n    bool is_one(const E& x) const { return this->add(x, this->zero())\
    \ == this->one(); }\n    E square(const E& x) const { return this->mul(x, x);\
    \ }\n    E inverse(const E& x) const {\n        if (auto y = this->try_inverse(x))\
    \ return *y;\n        throw std::domain_error(\"nonunit in extension\");\n   \
    \ }\n    E divide(const E& x, const E& y) const { return this->mul(x, inverse(y));\
    \ }\n    E pow_signed(const E& x, std::int64_t n) const {\n        if (n >= 0)\
    \ return this->pow(x, n);\n        return this->pow(inverse(x), std::uint64_t(0)\
    \ - std::uint64_t(n));\n    }\n    // (x^n, 1 + ... + x^(n-1)). Works even when\
    \ 1-x is a zero divisor.\n    std::pair<E,E> pow_sum(const E& x, std::uint64_t\
    \ n) const {\n        E p = this->one(), s = this->zero();\n        for (int i\
    \ = static_cast<int>(std::bit_width(n)) - 1; i >= 0; --i) {\n            s = this->add(s,\
    \ this->mul(p, s));\n            p = square(p);\n            if ((n >> i) & 1)\
    \ {\n                s = this->add(s, p);\n                p = this->mul(p, x);\n\
    \            }\n        }\n        return {p, s};\n    }\n    E geometric_sum(const\
    \ E& x, std::uint64_t n) const { return pow_sum(x, n).second; }\n    E positive_power_sum(const\
    \ E& x, std::uint64_t n) const {\n        return this->mul(x, geometric_sum(x,\
    \ n));\n    }\n    std::vector<E> powers(const E& x, std::size_t n) const {\n\
    \        std::vector<E> out;\n        out.reserve(n);\n        E p = this->one();\n\
    \        for (std::size_t i = 0; i < n; ++i) {\n            out.push_back(p);\n\
    \            if (i + 1 < n) p = this->mul(p, x);\n        }\n        return out;\n\
    \    }\n    E horner(std::span<const E> c, const E& x) const {\n        auto y\
    \ = this->zero();\n        for (auto i = c.size(); i; --i) y = this->add(this->mul(y,\
    \ x), c[i-1]);\n        return y;\n    }\n    std::optional<std::vector<E>> batch_inverse(std::span<const\
    \ E> a) const {\n        std::vector<E> r;\n        r.reserve(a.size());\n   \
    \     auto p = this->one();\n        for (const auto& x : a) { r.push_back(p);\
    \ p = this->mul(p, x); }\n        auto t = this->try_inverse(p);\n        if (!t)\
    \ return std::nullopt;\n        for (auto i = a.size(); i; --i) {\n          \
    \  r[i-1] = this->mul(*t, r[i-1]);\n            *t = this->mul(*t, a[i-1]);\n\
    \        }\n        return r;\n    }\n};\n\n// F can be any exact field, including\
    \ another extension. Low coefficients first.\ntemplate<class F>\nclass AlgebraicExtension\
    \ : public ExtensionArithmetic<PolynomialExtensionField<F>> {\n    using Base\
    \ = ExtensionArithmetic<PolynomialExtensionField<F>>;\npublic:\n    using E =\
    \ std::vector<F>;\n    using Matrix = std::vector<E>;\n    explicit AlgebraicExtension(E\
    \ f) : Base(PolynomialExtensionField<F>(std::move(f))) {}\n    static AlgebraicExtension\
    \ radical(std::size_t k, const F& a) {\n        if (!k || k >= E().max_size())\
    \ throw std::invalid_argument(\"radical degree\");\n        E f(k + 1, F(0));\n\
    \        f[0] = F(0) - a;\n        f[k] = F(1);\n        return AlgebraicExtension(std::move(f));\n\
    \    }\n    E basis(std::size_t i) const {\n        auto v = this->zero();\n \
    \       v.at(i) = F(1);\n        return v;\n    }\n    std::optional<F> as_base(const\
    \ E& x) const {\n        check(x);\n        if (x != this->constant(x[0])) return\
    \ std::nullopt;\n        return x[0];\n    }\n    E scale(E x, const F& a) const\
    \ {\n        check(x);\n        for (auto& t : x) t = t * a;\n        return x;\n\
    \    }\n    Matrix multiplication_matrix(const E& a) const {\n        auto n =\
    \ this->degree();\n        Matrix m(n, this->zero());\n        E col = a;\n  \
    \      check(col);\n        for (std::size_t j = 0; j < n; ++j) {\n          \
    \  for (std::size_t i = 0; i < n; ++i) m[i][j] = col[i];\n            if (j +\
    \ 1 != n) {\n                col.insert(col.begin(), F(0));\n                col\
    \ = this->reduce(std::move(col));\n            }\n        }\n        return m;\n\
    \    }\n    // Columns need not be independent. Return a particular solution if\
    \ consistent.\n    std::optional<E> coordinates(const Matrix& columns, const E&\
    \ x) const {\n        check(x);\n        auto n = this->degree(), m = columns.size();\n\
    \        Matrix a(n, E(m + 1, F(0)));\n        for (std::size_t j = 0; j < m;\
    \ ++j) {\n            check(columns[j]);\n            for (std::size_t i = 0;\
    \ i < n; ++i) a[i][j] = columns[j][i];\n        }\n        for (std::size_t i\
    \ = 0; i < n; ++i) a[i][m] = x[i];\n        std::vector<std::size_t> piv;\n  \
    \      for (std::size_t j = 0; j < m && piv.size() < n; ++j) {\n            auto\
    \ r = piv.size(), t = r;\n            while (t < n && a[t][j] == F(0)) ++t;\n\
    \            if (t == n) continue;\n            std::swap(a[r], a[t]);\n     \
    \       const F inv = F(1) / a[r][j];\n            for (auto& z : a[r]) z = z\
    \ * inv;\n            for (std::size_t i = 0; i < n; ++i) if (i != r) {\n    \
    \            const F c = a[i][j];\n                if (c != F(0)) for (auto h\
    \ = j; h <= m; ++h) a[i][h] = a[i][h] - c * a[r][h];\n            }\n        \
    \    piv.push_back(j);\n        }\n        for (auto i = piv.size(); i < n; ++i)\
    \ if (a[i][m] != F(0)) return std::nullopt;\n        E ans(m, F(0));\n       \
    \ for (std::size_t i = 0; i < piv.size(); ++i) ans[piv[i]] = a[i][m];\n      \
    \  return ans;\n    }\n    std::optional<E> solve_mul(const E& a, const E& b)\
    \ const {\n        Matrix cols = multiplication_matrix(a);\n        for (std::size_t\
    \ i = 0; i < cols.size(); ++i)\n            for (std::size_t j = 0; j < i; ++j)\
    \ std::swap(cols[i][j], cols[j][i]);\n        return coordinates(cols, b);\n \
    \   }\n    F trace(const E& a) const {\n        auto m = multiplication_matrix(a);\n\
    \        F t(0);\n        for (std::size_t i = 0; i < m.size(); ++i) t = t + m[i][i];\n\
    \        return t;\n    }\n    F trace_pair(const E& a, const E& b) const { return\
    \ trace(this->mul(a, b)); }\n    E minimal_polynomial(const E& a) const { return\
    \ relation(a, true); }\n    E characteristic_polynomial(const E& a) const { return\
    \ relation(a, false); }\n    F norm(const E& a) const {\n        F c = characteristic_polynomial(a)[0];\n\
    \        return this->degree() % 2 ? F(0) - c : c;\n    }\n    std::optional<E>\
    \ power_coordinates(const E& a, const E& x) const {\n        return coordinates(this->powers(a,\
    \ this->degree()), x);\n    }\n    bool generates(const E& a) const { return minimal_polynomial(a).size()\
    \ > this->degree(); }\n    bool is_embedding_image(const AlgebraicExtension& source,\
    \ const E& y) const {\n        return this->is_zero(this->evaluate(source.modulus(),\
    \ y)) &&\n               minimal_polynomial(y).size() == source.degree() + 1;\n\
    \    }\nprivate:\n    void check(const E& x) const {\n        if (x.size() !=\
    \ this->degree()) throw std::invalid_argument(\"coordinate length\");\n    }\n\
    \    // Grow invariant subspaces by cyclic chains. Each first dependence gives\n\
    \    // the characteristic polynomial of the new block modulo all earlier blocks.\n\
    \    E relation(const E& a, bool first) const {\n        check(a);\n        const\
    \ auto n = this->degree();\n        Matrix rows(n), repr(n);\n        E poly{F(1)};\n\
    \        std::size_t rank = 0;\n        for (std::size_t seed = 0; seed < n &&\
    \ rank < n; ++seed) {\n            if (!rows[seed].empty()) continue;\n      \
    \      auto v = basis(seed);\n            const auto start = rank;\n         \
    \   for (;;) {\n                E r = v, coeff(n + 1, F(0));\n               \
    \ coeff[rank] = F(1);\n                std::size_t j = 0;\n                for\
    \ (; j < n; ++j) {\n                    if (r[j] == F(0)) continue;\n        \
    \            if (rows[j].empty()) break;\n                    const F c = r[j];\n\
    \                    for (auto i = j; i < n; ++i) r[i] = r[i] - c * rows[j][i];\n\
    \                    for (std::size_t i = 0; i < rank; ++i) coeff[i] = coeff[i]\
    \ - c * repr[j][i];\n                }\n                if (j == n) {\n      \
    \              E prod(poly.size() + rank - start, F(0));\n                   \
    \ for (std::size_t i = 0; i < poly.size(); ++i)\n                        for (auto\
    \ h = start; h <= rank; ++h)\n                            prod[i+h-start] = prod[i+h-start]\
    \ + poly[i] * coeff[h];\n                    poly.swap(prod);\n              \
    \      if (first) return poly;\n                    break;\n                }\n\
    \                const F t = F(1) / r[j];\n                for (auto& x : r) x\
    \ = x * t;\n                for (auto& x : coeff) x = x * t;\n               \
    \ rows[j] = std::move(r);\n                repr[j] = std::move(coeff);\n     \
    \           ++rank;\n                v = this->mul(v, a);\n            }\n   \
    \     }\n        return poly;\n    }\n};\n\n// Inline storage for F[T]/(T^N-D).\
    \ Neither primality nor irreducibility is assumed.\ntemplate<class F, std::size_t\
    \ N, std::int64_t D>\nstruct RadicalExtension {\n    static_assert(N > 0);\n \
    \   using Scalar = F;\n    std::array<F,N> c;\n    constexpr RadicalExtension(F\
    \ x = F(0)) : c{} { c.fill(F(0)); c[0] = x; }\n    template<std::integral I> requires\
    \ (!std::same_as<I, F>)\n    constexpr RadicalExtension(I x) : RadicalExtension(F(x))\
    \ {}\n    static constexpr RadicalExtension generator() {\n        RadicalExtension\
    \ r;\n        if constexpr (N == 1) r.c[0] = F(D);\n        else r.c[1] = F(1);\n\
    \        return r;\n    }\n    static AlgebraicExtension<F> context() { return\
    \ AlgebraicExtension<F>::radical(N, F(D)); }\n    std::vector<F> coefficients()\
    \ const { return {c.begin(), c.end()}; }\n    friend constexpr bool operator==(const\
    \ RadicalExtension&, const RadicalExtension&) = default;\n    constexpr RadicalExtension&\
    \ operator+=(const RadicalExtension& y) {\n        for (std::size_t i = 0; i <\
    \ N; ++i) c[i] = c[i] + y.c[i];\n        return *this;\n    }\n    constexpr RadicalExtension&\
    \ operator-=(const RadicalExtension& y) {\n        for (std::size_t i = 0; i <\
    \ N; ++i) c[i] = c[i] - y.c[i];\n        return *this;\n    }\n    constexpr RadicalExtension&\
    \ operator*=(const RadicalExtension& y) {\n        RadicalExtension z;\n     \
    \   for (std::size_t i = 0; i < N; ++i)\n            for (std::size_t j = 0; j\
    \ < N; ++j) {\n                F t = c[i] * y.c[j];\n                if (i + j\
    \ >= N) t = t * F(D);\n                z.c[(i+j)%N] = z.c[(i+j)%N] + t;\n    \
    \        }\n        return *this = z;\n    }\n    constexpr RadicalExtension operator-()\
    \ const { return RadicalExtension() - *this; }\n    friend constexpr RadicalExtension\
    \ operator+(RadicalExtension x, const RadicalExtension& y) { return x += y; }\n\
    \    friend constexpr RadicalExtension operator-(RadicalExtension x, const RadicalExtension&\
    \ y) { return x -= y; }\n    friend constexpr RadicalExtension operator*(RadicalExtension\
    \ x, const RadicalExtension& y) { return x *= y; }\n    constexpr RadicalExtension\
    \ square() const { return *this * *this; }\n    constexpr RadicalExtension pow(std::uint64_t\
    \ n) const {\n        RadicalExtension x = *this, y(1);\n        for (; n; n >>=\
    \ 1) {\n            if (n & 1) y *= x;\n            if (n > 1) x *= x;\n     \
    \   }\n        return y;\n    }\n    std::optional<RadicalExtension> try_inverse()\
    \ const {\n        auto a = context().try_inverse(coefficients());\n        if\
    \ (!a) return std::nullopt;\n        RadicalExtension r;\n        std::copy(a->begin(),\
    \ a->end(), r.c.begin());\n        return r;\n    }\n    RadicalExtension& operator/=(const\
    \ RadicalExtension& y) {\n        if (auto z = y.try_inverse()) return *this *=\
    \ *z;\n        throw std::domain_error(\"nonunit radical\");\n    }\n    friend\
    \ RadicalExtension operator/(RadicalExtension x, const RadicalExtension& y) {\
    \ return x /= y; }\n    F trace() const { return context().trace(coefficients());\
    \ }\n    F norm() const { return context().norm(coefficients()); }\n    std::vector<F>\
    \ minimal_polynomial() const { return context().minimal_polynomial(coefficients());\
    \ }\n    std::vector<F> characteristic_polynomial() const { return context().characteristic_polynomial(coefficients());\
    \ }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/PolynomialExtensionField.hpp
  isVerificationFile: false
  path: daily/math/AlgebraicExtension.hpp
  requiredBy:
  - tests/unified_field_extension.cpp
  - daily/math/FiniteExtensionField.hpp
  - daily/math/FieldExtension.hpp
  timestamp: '2026-12-22 11:10:06+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/AlgebraicExtension.hpp
layout: document
title: "\u5B9F\u884C\u6642\u306B\u6307\u5B9A\u3057\u305F\u591A\u9805\u5F0F\u306B\u3088\
  \u308B\u4EE3\u6570\u62E1\u5927"
---

<!-- eez:problem-statement -->

## 問題

体 $$F$$ 上のモニック多項式 $$f$$ が与えられる。$$f(T)=0$$ として式を計算し、
次数が $$\deg f$$ 未満の係数列で結果を表す。$$f$$ が可約でも剰余環として計算できる。

## 制約（適用条件）

法は正次数のモニック多項式で、係数は定数項から並べる。元は同じ順の固定長の係数列。異なる法で作った元は混ぜない。

## API

- `AlgebraicExtension<F> A(f)`：低次から並べた法の係数を受け取る。
- `AlgebraicExtension<F>::radical(k,a)`：法を $$T^k-a$$ と指定する。`k` は正とする。
- `A.basis(i)`、`A.as_base(x)`：$$T^i$$ の基底ベクトルと、定数元である場合の基礎体の値。
- `A.pow_sum(x,n)`：$$x^n$$ と $$1+x+\cdots+x^{n-1}$$。$$n=0$$ では $$(1,0)$$。
- `A.inverse(x)` は逆元がなければ `domain_error`。`try_inverse(x)` は `nullopt` を返す。

四則演算の詳しい前提は [PolynomialExtensionField](https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html)、
定数の根を追加する入口との比較は [FieldExtension](https://28q.github.io/eezCPLibrary/daily/math/FieldExtension.hpp.html) を参照。

## 計算量

次数を $$d$$ とし、基礎体の四則演算を定数時間とする。加減は $$O(d)$$、積は $$O(d^2)$$。
`pow_sum` は $$n\ge2$$ で $$O(d^2\log n)$$、$$n\le1$$ で $$O(d^2)$$ 以下。

~~~cpp
#include "daily/math/AlgebraicExtension.hpp"
#include "daily/math/Rational64.hpp"
#include <cassert>

int main() {
    using F = eez::daily::Rational64;
    const auto a = eez::daily::AlgebraicExtension<F>::radical(3, F(2,5));
    const auto t = a.generator();
    assert(a.pow(t,3) == a.constant(F(2,5)));
    assert(a.pow_sum(t,0).second == a.zero());
}
~~~
