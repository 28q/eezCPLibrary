---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/AlgebraicExtension.hpp
    title: "\u5B9F\u884C\u6642\u306B\u6307\u5B9A\u3057\u305F\u591A\u9805\u5F0F\u306B\
      \u3088\u308B\u4EE3\u6570\u62E1\u5927"
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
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
    path: tests/unified_field_extension.cpp
    title: tests/unified_field_extension.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/FiniteExtensionField.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/FiniteExtensionField.hpp
  bundledCode: "#line 2 \"daily/math/FiniteExtensionField.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/FiniteExtensionField.hpp.html\n\
    #line 2 \"daily/math/AlgebraicExtension.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/AlgebraicExtension.hpp.html\n\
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
    \ }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/math/Factor64.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n#line 8 \"\
    daily/math/Factor64.hpp\"\n#include <numeric>\n#line 11 \"daily/math/Factor64.hpp\"\
    \n\nnamespace eez::daily {\n\nnamespace factor64_detail {\nusing U = std::uint64_t;\n\
    inline constexpr std::array<U, 12> bases{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31,\
    \ 37};\ninline constexpr U default_seed = 0xabcdef9286147339ULL;\n\ninline U mul(U\
    \ a, U b, U n) { return static_cast<U>(__uint128_t(a) * b % n); }\n\ninline U\
    \ pow(U a, U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a = mul(a, a, n))\n\
    \        if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline U random(U&\
    \ s) {\n    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;\n\
    \    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n    return z ^ (z >> 31);\n\
    }\n\ninline U difference(U a, U b) { return a < b ? b - a : a - b; }\n\ninline\
    \ U split(U n, U& state) {\n    constexpr U batch = 128, limit = U(1) << 19;\n\
    \    for (;;) {\n        const U c = 1 + random(state) % (n - 1);\n        U y\
    \ = 1 + random(state) % (n - 1);\n        const auto step = [&](U x) {\n     \
    \       const U z = mul(x, x, n);\n            return z < n - c ? z + c : z -\
    \ (n - c);\n        };\n        U g = 1, x = 0, last = 0, len = 0;\n        for\
    \ (U r = 1; r <= limit && g == 1; r *= 2) {\n            x = y;\n            for\
    \ (U i = 0; i < r; ++i) y = step(y);\n            for (U i = 0; i < r && g ==\
    \ 1; i += len) {\n                last = y;\n                len = std::min(batch,\
    \ r - i);\n                U product = 1;\n                for (U j = 0; j < len;\
    \ ++j) {\n                    y = step(y);\n                    product = mul(product,\
    \ difference(x, y), n);\n                }\n                g = std::gcd(product,\
    \ n);\n            }\n        }\n        if (g == n) {\n            for (U j =\
    \ 0; j < len; ++j) {\n                last = step(last);\n                g =\
    \ std::gcd(difference(x, last), n);\n                if (g > 1 && g < n) return\
    \ g;\n            }\n        } else if (g > 1) return g;\n    }\n}\n\n} // namespace\
    \ factor64_detail\n\ninline bool is_prime_64(std::uint64_t n) {\n    using namespace\
    \ factor64_detail;\n    if (n < 2) return false;\n    for (U p : bases) if (n\
    \ % p == 0) return n == p;\n    const int s = std::countr_zero(n - 1);\n    const\
    \ U d = (n - 1) >> s;\n    for (U a : bases) {\n        U x = pow(a, d, n);\n\
    \        if (x == 1 || x == n - 1) continue;\n        for (int k = 1; k < s &&\
    \ x != n - 1; ++k) x = mul(x, x, n);\n        if (x != n - 1) return false;\n\
    \    }\n    return true;\n}\n\ninline std::vector<std::uint64_t> factorize_64(\n\
    \    std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n\
    \    using namespace factor64_detail;\n    if (!n) throw std::invalid_argument(\"\
    zero has no finite prime factorization\");\n    U state = seed ^ n;\n    std::vector<U>\
    \ factors;\n    for (U p : bases)\n        for (; n % p == 0; n /= p) factors.push_back(p);\n\
    \    const auto visit = [&](const auto& self, U x) -> void {\n        if (x ==\
    \ 1) return;\n        if (is_prime_64(x)) { factors.push_back(x); return; }\n\
    \        const U d = split(x, state);\n        self(self, d);\n        self(self,\
    \ x / d);\n    };\n    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n\
    \    return factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n  \
    \  std::uint64_t n, std::uint64_t seed = factor64_detail::default_seed) {\n  \
    \  const auto p = factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n\
    \    for (std::size_t l = 0, r; l < p.size(); l = r) {\n        r = l;\n     \
    \   const std::size_t old = result.size();\n        std::uint64_t power = 1;\n\
    \        for (; r < p.size() && p[r] == p[l]; ++r) {\n            power *= p[l];\n\
    \            for (std::size_t j = 0; j < old; ++j) {\n                const auto\
    \ d = result[j] * power; // A divisor of n.\n                result.push_back(d);\n\
    \            }\n        }\n    }\n    std::sort(result.begin(), result.end());\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 6 \"daily/math/FiniteExtensionField.hpp\"\
    \n#include <random>\n\nnamespace eez::daily {\n\n// Model supplies arithmetic,\
    \ characteristic(), degree(), index(x), from_index(i).\n// The field may have\
    \ 2^64 elements. Only its group order is stored.\ntemplate<class Model>\nclass\
    \ FiniteExtensionField : public ExtensionArithmetic<Model> {\n    using Base =\
    \ ExtensionArithmetic<Model>;\n    using U = std::uint64_t;\n    using W = __uint128_t;\n\
    public:\n    using E = typename Model::Element;\n    using Poly = std::vector<E>;\n\
    \    struct RootSet { E first, ratio; U count; };\n\n    explicit FiniteExtensionField(Model\
    \ k) : Base(std::move(k)) {\n        const U p = this->characteristic();\n   \
    \     if (!is_prime_64(p) || !this->degree()) throw std::invalid_argument(\"finite\
    \ field shape\");\n        W size = 1;\n        for (std::size_t i = 0; i < this->degree();\
    \ ++i) {\n            size *= p;\n            if (size > (W(1) << 64)) throw std::overflow_error(\"\
    field cardinality exceeds 2^64\");\n        }\n        order_ = static_cast<U>(size\
    \ - 1);\n    }\n    U group_order() const { return order_; }\n    W cardinality()\
    \ const { return W(order_) + 1; }\n    E at(U i) const {\n        if (i > order_)\
    \ throw std::out_of_range(\"finite field index\");\n        return this->from_index(i);\n\
    \    }\n    template<class RNG>\n    E random(RNG& gen) const { return at(std::uniform_int_distribution<U>(0,\
    \ order_)(gen)); }\n    E frobenius(E a, U s = 1) const {\n        s %= this->degree();\n\
    \        while (s--) a = this->pow(a, this->characteristic());\n        return\
    \ a;\n    }\n    E inverse_frobenius(const E& a, U s = 1) const {\n        return\
    \ frobenius(a, this->degree() - s % this->degree());\n    }\n    bool in_subfield(const\
    \ E& a, U s) const {\n        check_degree(s);\n        return frobenius(a, s)\
    \ == a;\n    }\n    Poly conjugates(const E& a, U s = 1) const {\n        check_degree(s);\n\
    \        Poly r{a};\n        for (auto x = frobenius(a, s); x != a; x = frobenius(x,\
    \ s)) r.push_back(x);\n        return r;\n    }\n    std::size_t element_degree(const\
    \ E& x) const { return conjugates(x).size(); }\n    E relative_trace(const E&\
    \ a, U s) const { return relative(a, s, false); }\n    E relative_norm(const E&\
    \ a, U s) const { return relative(a, s, true); }\n    E trace(const E& a) const\
    \ { return relative_trace(a, 1); }\n    E norm(const E& a) const { return relative_norm(a,\
    \ 1); }\n    Poly minimal_polynomial(const E& x, U s = 1) const {\n        return\
    \ polynomial_from_roots(conjugates(x, s));\n    }\n    Poly characteristic_polynomial(const\
    \ E& x, U s = 1) const {\n        check_degree(s);\n        auto v = conjugates(x,\
    \ s);\n        const auto n = v.size();\n        while (v.size() < this->degree()\
    \ / s) {\n            auto a = v[v.size() % n];\n            v.push_back(a);\n\
    \        }\n        return polynomial_from_roots(v);\n    }\n    Poly polynomial_from_roots(const\
    \ Poly& roots) const {\n        Poly f{this->one()};\n        for (const auto&\
    \ x : roots) {\n            f.push_back(this->zero());\n            for (auto\
    \ j = f.size() - 1; j; --j)\n                f[j] = this->sub(f[j-1], this->mul(x,\
    \ f[j]));\n            f[0] = this->neg(this->mul(x, f[0]));\n        }\n    \
    \    return f;\n    }\n\n    U multiplicative_order(const E& x) const {\n    \
    \    if (this->is_zero(x)) throw std::domain_error(\"order of zero\");\n     \
    \   U n = order_;\n        for (auto p : factorize_64(order_))\n            if\
    \ (this->is_one(this->pow(x, n / p))) n /= p;\n        return n;\n    }\n    bool\
    \ is_primitive(const E& x) const {\n        return !this->is_zero(x) && multiplicative_order(x)\
    \ == order_;\n    }\n    E root_of_unity(U n, U seed = 42) const {\n        if\
    \ (!n || order_ % n) throw std::invalid_argument(\"unity order\");\n        if\
    \ (n == 1) return this->one();\n        if (n == 2) return this->neg(this->one());\n\
    \        auto primes = factorize_64(n);\n        primes.erase(std::unique(primes.begin(),\
    \ primes.end()), primes.end());\n        std::mt19937_64 gen(seed);\n        for\
    \ (;;) {\n            auto y = this->pow(random(gen), order_ / n);\n         \
    \   if (this->is_zero(y)) continue;\n            bool ok = true;\n           \
    \ for (auto p : primes) if (this->is_one(this->pow(y, n / p))) { ok = false; break;\
    \ }\n            if (ok) return y;\n        }\n    }\n    E primitive_element(U\
    \ seed = 42) const { return root_of_unity(order_, seed); }\n    bool is_kth_power(const\
    \ E& x, U k) const {\n        return root_count(x, k) != 0;\n    }\n    U root_count(const\
    \ E& x, U k) const {\n        if (!k) throw std::invalid_argument(\"positive root\
    \ exponent required\");\n        if (this->is_zero(x)) return 1;\n        const\
    \ U d = std::gcd(order_, k);\n        return this->is_one(this->pow(x, order_\
    \ / d)) ? d : 0;\n    }\n    bool is_square(const E& x) const { return is_kth_power(x,\
    \ 2); }\n    int quadratic_character(const E& x) const {\n        if (this->is_zero(x))\
    \ return 0;\n        return is_square(x) ? 1 : -1;\n    }\n    std::optional<E>\
    \ sqrt(const E& x, U seed = 42) const {\n        if (this->is_zero(x)) return\
    \ x;\n        if (this->characteristic() == 2) return inverse_frobenius(x);\n\
    \        if (!is_square(x)) return std::nullopt;\n        unsigned s = std::countr_zero(order_);\n\
    \        const U q = order_ >> s;\n        E r = this->pow(x, q / 2 + 1);\n  \
    \      if (s == 1) return r;\n        E t = this->pow(x, q);\n        if (this->is_one(t))\
    \ return r;\n        E c = root_of_unity(U(1) << s, seed);\n        while (!this->is_one(t))\
    \ {\n            auto v = t;\n            unsigned i = 0;\n            while (!this->is_one(v))\
    \ { v = this->square(v); ++i; }\n            E b = this->pow(c, U(1) << (s-i-1));\n\
    \            c = this->square(b);\n            r = this->mul(r, b);\n        \
    \    t = this->mul(t, c);\n            s = i;\n        }\n        return r;\n\
    \    }\n\n    // Distinct roots only, even if f is inseparable. gcd(f,T^q-T) is\
    \ split.\n    Poly polynomial_roots(Poly f, U seed = 42) const {\n        trim(f);\n\
    \        if (f.empty()) throw std::invalid_argument(\"zero polynomial\");\n  \
    \      if (f.size() == 1) return {};\n        monic(f);\n        Poly x{this->zero(),\
    \ this->one()};\n        auto h = multiply_mod(power_mod(x, order_, f), x, f);\n\
    \        subtract(h, x);\n        auto g = gcd_poly(std::move(f), std::move(h));\n\
    \        return split(std::move(g), seed);\n    }\n    Poly solve_quadratic(const\
    \ E& a, const E& b, const E& c) const {\n        return polynomial_roots({c,b,a});\n\
    \    }\n    std::optional<E> kth_root(const E& x, U k, U seed = 42) const {\n\
    \        if (k == 2) return sqrt(x, seed);\n        const U d = root_count(x,\
    \ k);\n        if (!d) return std::nullopt;\n        if (this->is_zero(x) || this->is_one(x))\
    \ return x;\n        // y^k=x iff y^d=x^((k/d)^-1 mod M), M=(q-1)/d.\n       \
    \ U m = order_ / d;\n        E b = this->pow(x, inverse_mod(k / d, m));\n    \
    \    for (U p : factorize_64(d)) {\n            // b^m=1. Every p-th root of b\
    \ lies in the subgroup of order m*p,\n            // so no backtracking is needed,\
    \ even with repeated prime factors.\n            if (m % p) b = this->pow(b, inverse_mod(p,\
    \ m));\n            else if (p == 2) b = sqrt(b, seed).value();\n            else\
    \ b = odd_prime_root(b, p, seed);\n            m *= p;\n        }\n        return\
    \ b;\n    }\n    std::optional<RootSet> kth_roots(const E& x, U k, U seed = 42)\
    \ const {\n        auto y = kth_root(x, k, seed);\n        if (!y) return std::nullopt;\n\
    \        U d = this->is_zero(x) ? 1 : std::gcd(k, order_);\n        return RootSet{*y,\
    \ root_of_unity(d, seed), d};\n    }\n    E root_at(const RootSet& roots, U i)\
    \ const {\n        if (i >= roots.count) throw std::out_of_range(\"root index\"\
    );\n        return this->mul(roots.first, this->pow(roots.ratio, i));\n    }\n\
    \    Poly list_roots(const RootSet& roots, U limit) const {\n        if (roots.count\
    \ > limit || roots.count > Poly().max_size()) throw std::length_error(\"root limit\"\
    );\n        Poly out;\n        out.reserve(roots.count);\n        auto x = roots.first;\n\
    \        for (U i = 0; i < roots.count; ++i) {\n            out.push_back(x);\n\
    \            x = this->mul(x, roots.ratio);\n        }\n        return out;\n\
    \    }\nprivate:\n    U order_ = 0;\n    // Adleman-Manders-Miller for a known\
    \ p-th power (odd prime p | order).\n    // At each step r^p / b has order dividing\
    \ h. Correct it to order h/p.\n    E odd_prime_root(const E& b, U p, U seed) const\
    \ {\n        U t = order_;\n        while (t % p == 0) t /= p;\n        U h =\
    \ order_ / t;\n        E c = root_of_unity(h, seed);\n        E r = this->pow(b,\
    \ inverse_mod(p, t));\n        E e = this->divide(this->pow(r, p), b);\n     \
    \   h /= p;\n        const E omega = this->pow(c, h);\n        while (h > 1 &&\
    \ !this->is_one(e)) {\n            h /= p;\n            auto v = this->pow(e,\
    \ h);\n            U i = 0;\n            while (!this->is_one(v)) {\n        \
    \        v = this->mul(v, omega);\n                ++i;\n            }\n     \
    \       r = this->mul(r, this->pow(c, i));\n            c = this->pow(c, p);\n\
    \            e = this->mul(e, this->pow(c, i));\n        }\n        return r;\n\
    \    }\n    static U inverse_mod(U a, U m) {\n        U r = m, t = a % m, x =\
    \ 0, y = 1;\n        while (t) {\n            U q = r / t, h = r % t;\n      \
    \      U z = static_cast<U>((W(x) + m - W(q) * y % m) % m);\n            r = t;\
    \ t = h; x = y; y = z;\n        }\n        return x;\n    }\n    void check_degree(U\
    \ s) const {\n        if (!s || this->degree() % s) throw std::invalid_argument(\"\
    subfield degree\");\n    }\n    E relative(E x, U s, bool product) const {\n \
    \       check_degree(s);\n        E ans = x;\n        for (U i = s; i < this->degree();\
    \ i += s) {\n            x = frobenius(x, s);\n            ans = product ? this->mul(ans,\
    \ x) : this->add(ans, x);\n        }\n        return ans;\n    }\n    void trim(Poly&\
    \ f) const {\n        while (!f.empty() && f.back() == this->zero()) f.pop_back();\n\
    \    }\n    void monic(Poly& f) const {\n        if (f.empty() || f.back() ==\
    \ this->one()) return;\n        E c = this->inverse(f.back());\n        for (auto&\
    \ x : f) x = this->mul(x, c);\n    }\n    void subtract(Poly& f, const Poly& g)\
    \ const {\n        if (g.size() > f.size()) f.resize(g.size(), this->zero());\n\
    \        for (std::size_t i = 0; i < g.size(); ++i) f[i] = this->sub(f[i], g[i]);\n\
    \        trim(f);\n    }\n    // Monic divisor. Optionally record the quotient\
    \ during long division.\n    void reduce_poly(Poly& a, const Poly& b, Poly* quotient\
    \ = nullptr) const {\n        if (quotient && a.size() >= b.size()) quotient->resize(a.size()-b.size()+1,\
    \ this->zero());\n        while (a.size() >= b.size()) {\n            auto i =\
    \ a.size() - b.size();\n            E c = a.back();\n            if (quotient)\
    \ (*quotient)[i] = c;\n            a.pop_back();\n            if (c == this->zero())\
    \ continue;\n            for (std::size_t j = 0; j + 1 < b.size(); ++j)\n    \
    \            a[i+j] = this->sub(a[i+j], this->mul(c, b[j]));\n        }\n    \
    \    trim(a);\n    }\n    Poly gcd_poly(Poly a, Poly b) const {\n        while\
    \ (!b.empty()) {\n            monic(b);\n            reduce_poly(a, b);\n    \
    \        a.swap(b);\n        }\n        monic(a);\n        return a;\n    }\n\
    \    Poly multiply_mod(const Poly& a, const Poly& b, const Poly& f) const {\n\
    \        if (a.empty() || b.empty()) return {};\n        Poly c(a.size() + b.size()\
    \ - 1, this->zero());\n        for (std::size_t i = 0; i < a.size(); ++i)\n  \
    \          for (std::size_t j = 0; j < b.size(); ++j)\n                c[i+j]\
    \ = this->add(c[i+j], this->mul(a[i], b[j]));\n        reduce_poly(c, f);\n  \
    \      return c;\n    }\n    Poly power_mod(Poly a, U n, const Poly& f) const\
    \ {\n        Poly b{this->one()};\n        for (; n; n >>= 1) {\n            if\
    \ (n & 1) b = multiply_mod(a, b, f);\n            if (n > 1) a = multiply_mod(a,\
    \ a, f);\n        }\n        return b;\n    }\n    // Cantor-Zassenhaus on a product\
    \ of distinct linear factors.\n    Poly split(Poly f, U seed) const {\n      \
    \  std::mt19937_64 gen(seed);\n        std::vector<Poly> todo;\n        todo.push_back(std::move(f));\n\
    \        Poly result;\n        while (!todo.empty()) {\n            auto a = std::move(todo.back());\n\
    \            todo.pop_back();\n            if (a.size() <= 1) continue;\n    \
    \        if (a.size() == 2) {\n                result.push_back(this->neg(a[0]));\n\
    \                continue;\n            }\n            for (;;) {\n          \
    \      Poly h(a.size()-1, this->zero());\n                for (auto& c : h) c\
    \ = random(gen);\n                trim(h);\n                if (this->characteristic()\
    \ == 2) {\n                    auto v = h;\n                    for (std::size_t\
    \ j = 1; j < this->degree(); ++j) {\n                        v = multiply_mod(v,\
    \ v, a);\n                        subtract(h, v);\n                    }\n   \
    \             } else {\n                    h = power_mod(std::move(h), order_\
    \ / 2, a);\n                    subtract(h, Poly{this->one()});\n            \
    \    }\n                auto g = gcd_poly(a, std::move(h));\n                if\
    \ (g.size() <= 1 || g.size() == a.size()) continue;\n                Poly q;\n\
    \                reduce_poly(a, g, &q);\n                if (g.size() > q.size())\
    \ g.swap(q);\n                todo.push_back(std::move(q));\n                todo.push_back(std::move(g));\n\
    \                break;\n            }\n        }\n        return result;\n  \
    \  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/FiniteExtensionField.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/FiniteExtensionField.hpp.html\n\
    #include \"AlgebraicExtension.hpp\"\n#include \"Factor64.hpp\"\n#include <numeric>\n\
    #include <random>\n\nnamespace eez::daily {\n\n// Model supplies arithmetic, characteristic(),\
    \ degree(), index(x), from_index(i).\n// The field may have 2^64 elements. Only\
    \ its group order is stored.\ntemplate<class Model>\nclass FiniteExtensionField\
    \ : public ExtensionArithmetic<Model> {\n    using Base = ExtensionArithmetic<Model>;\n\
    \    using U = std::uint64_t;\n    using W = __uint128_t;\npublic:\n    using\
    \ E = typename Model::Element;\n    using Poly = std::vector<E>;\n    struct RootSet\
    \ { E first, ratio; U count; };\n\n    explicit FiniteExtensionField(Model k)\
    \ : Base(std::move(k)) {\n        const U p = this->characteristic();\n      \
    \  if (!is_prime_64(p) || !this->degree()) throw std::invalid_argument(\"finite\
    \ field shape\");\n        W size = 1;\n        for (std::size_t i = 0; i < this->degree();\
    \ ++i) {\n            size *= p;\n            if (size > (W(1) << 64)) throw std::overflow_error(\"\
    field cardinality exceeds 2^64\");\n        }\n        order_ = static_cast<U>(size\
    \ - 1);\n    }\n    U group_order() const { return order_; }\n    W cardinality()\
    \ const { return W(order_) + 1; }\n    E at(U i) const {\n        if (i > order_)\
    \ throw std::out_of_range(\"finite field index\");\n        return this->from_index(i);\n\
    \    }\n    template<class RNG>\n    E random(RNG& gen) const { return at(std::uniform_int_distribution<U>(0,\
    \ order_)(gen)); }\n    E frobenius(E a, U s = 1) const {\n        s %= this->degree();\n\
    \        while (s--) a = this->pow(a, this->characteristic());\n        return\
    \ a;\n    }\n    E inverse_frobenius(const E& a, U s = 1) const {\n        return\
    \ frobenius(a, this->degree() - s % this->degree());\n    }\n    bool in_subfield(const\
    \ E& a, U s) const {\n        check_degree(s);\n        return frobenius(a, s)\
    \ == a;\n    }\n    Poly conjugates(const E& a, U s = 1) const {\n        check_degree(s);\n\
    \        Poly r{a};\n        for (auto x = frobenius(a, s); x != a; x = frobenius(x,\
    \ s)) r.push_back(x);\n        return r;\n    }\n    std::size_t element_degree(const\
    \ E& x) const { return conjugates(x).size(); }\n    E relative_trace(const E&\
    \ a, U s) const { return relative(a, s, false); }\n    E relative_norm(const E&\
    \ a, U s) const { return relative(a, s, true); }\n    E trace(const E& a) const\
    \ { return relative_trace(a, 1); }\n    E norm(const E& a) const { return relative_norm(a,\
    \ 1); }\n    Poly minimal_polynomial(const E& x, U s = 1) const {\n        return\
    \ polynomial_from_roots(conjugates(x, s));\n    }\n    Poly characteristic_polynomial(const\
    \ E& x, U s = 1) const {\n        check_degree(s);\n        auto v = conjugates(x,\
    \ s);\n        const auto n = v.size();\n        while (v.size() < this->degree()\
    \ / s) {\n            auto a = v[v.size() % n];\n            v.push_back(a);\n\
    \        }\n        return polynomial_from_roots(v);\n    }\n    Poly polynomial_from_roots(const\
    \ Poly& roots) const {\n        Poly f{this->one()};\n        for (const auto&\
    \ x : roots) {\n            f.push_back(this->zero());\n            for (auto\
    \ j = f.size() - 1; j; --j)\n                f[j] = this->sub(f[j-1], this->mul(x,\
    \ f[j]));\n            f[0] = this->neg(this->mul(x, f[0]));\n        }\n    \
    \    return f;\n    }\n\n    U multiplicative_order(const E& x) const {\n    \
    \    if (this->is_zero(x)) throw std::domain_error(\"order of zero\");\n     \
    \   U n = order_;\n        for (auto p : factorize_64(order_))\n            if\
    \ (this->is_one(this->pow(x, n / p))) n /= p;\n        return n;\n    }\n    bool\
    \ is_primitive(const E& x) const {\n        return !this->is_zero(x) && multiplicative_order(x)\
    \ == order_;\n    }\n    E root_of_unity(U n, U seed = 42) const {\n        if\
    \ (!n || order_ % n) throw std::invalid_argument(\"unity order\");\n        if\
    \ (n == 1) return this->one();\n        if (n == 2) return this->neg(this->one());\n\
    \        auto primes = factorize_64(n);\n        primes.erase(std::unique(primes.begin(),\
    \ primes.end()), primes.end());\n        std::mt19937_64 gen(seed);\n        for\
    \ (;;) {\n            auto y = this->pow(random(gen), order_ / n);\n         \
    \   if (this->is_zero(y)) continue;\n            bool ok = true;\n           \
    \ for (auto p : primes) if (this->is_one(this->pow(y, n / p))) { ok = false; break;\
    \ }\n            if (ok) return y;\n        }\n    }\n    E primitive_element(U\
    \ seed = 42) const { return root_of_unity(order_, seed); }\n    bool is_kth_power(const\
    \ E& x, U k) const {\n        return root_count(x, k) != 0;\n    }\n    U root_count(const\
    \ E& x, U k) const {\n        if (!k) throw std::invalid_argument(\"positive root\
    \ exponent required\");\n        if (this->is_zero(x)) return 1;\n        const\
    \ U d = std::gcd(order_, k);\n        return this->is_one(this->pow(x, order_\
    \ / d)) ? d : 0;\n    }\n    bool is_square(const E& x) const { return is_kth_power(x,\
    \ 2); }\n    int quadratic_character(const E& x) const {\n        if (this->is_zero(x))\
    \ return 0;\n        return is_square(x) ? 1 : -1;\n    }\n    std::optional<E>\
    \ sqrt(const E& x, U seed = 42) const {\n        if (this->is_zero(x)) return\
    \ x;\n        if (this->characteristic() == 2) return inverse_frobenius(x);\n\
    \        if (!is_square(x)) return std::nullopt;\n        unsigned s = std::countr_zero(order_);\n\
    \        const U q = order_ >> s;\n        E r = this->pow(x, q / 2 + 1);\n  \
    \      if (s == 1) return r;\n        E t = this->pow(x, q);\n        if (this->is_one(t))\
    \ return r;\n        E c = root_of_unity(U(1) << s, seed);\n        while (!this->is_one(t))\
    \ {\n            auto v = t;\n            unsigned i = 0;\n            while (!this->is_one(v))\
    \ { v = this->square(v); ++i; }\n            E b = this->pow(c, U(1) << (s-i-1));\n\
    \            c = this->square(b);\n            r = this->mul(r, b);\n        \
    \    t = this->mul(t, c);\n            s = i;\n        }\n        return r;\n\
    \    }\n\n    // Distinct roots only, even if f is inseparable. gcd(f,T^q-T) is\
    \ split.\n    Poly polynomial_roots(Poly f, U seed = 42) const {\n        trim(f);\n\
    \        if (f.empty()) throw std::invalid_argument(\"zero polynomial\");\n  \
    \      if (f.size() == 1) return {};\n        monic(f);\n        Poly x{this->zero(),\
    \ this->one()};\n        auto h = multiply_mod(power_mod(x, order_, f), x, f);\n\
    \        subtract(h, x);\n        auto g = gcd_poly(std::move(f), std::move(h));\n\
    \        return split(std::move(g), seed);\n    }\n    Poly solve_quadratic(const\
    \ E& a, const E& b, const E& c) const {\n        return polynomial_roots({c,b,a});\n\
    \    }\n    std::optional<E> kth_root(const E& x, U k, U seed = 42) const {\n\
    \        if (k == 2) return sqrt(x, seed);\n        const U d = root_count(x,\
    \ k);\n        if (!d) return std::nullopt;\n        if (this->is_zero(x) || this->is_one(x))\
    \ return x;\n        // y^k=x iff y^d=x^((k/d)^-1 mod M), M=(q-1)/d.\n       \
    \ U m = order_ / d;\n        E b = this->pow(x, inverse_mod(k / d, m));\n    \
    \    for (U p : factorize_64(d)) {\n            // b^m=1. Every p-th root of b\
    \ lies in the subgroup of order m*p,\n            // so no backtracking is needed,\
    \ even with repeated prime factors.\n            if (m % p) b = this->pow(b, inverse_mod(p,\
    \ m));\n            else if (p == 2) b = sqrt(b, seed).value();\n            else\
    \ b = odd_prime_root(b, p, seed);\n            m *= p;\n        }\n        return\
    \ b;\n    }\n    std::optional<RootSet> kth_roots(const E& x, U k, U seed = 42)\
    \ const {\n        auto y = kth_root(x, k, seed);\n        if (!y) return std::nullopt;\n\
    \        U d = this->is_zero(x) ? 1 : std::gcd(k, order_);\n        return RootSet{*y,\
    \ root_of_unity(d, seed), d};\n    }\n    E root_at(const RootSet& roots, U i)\
    \ const {\n        if (i >= roots.count) throw std::out_of_range(\"root index\"\
    );\n        return this->mul(roots.first, this->pow(roots.ratio, i));\n    }\n\
    \    Poly list_roots(const RootSet& roots, U limit) const {\n        if (roots.count\
    \ > limit || roots.count > Poly().max_size()) throw std::length_error(\"root limit\"\
    );\n        Poly out;\n        out.reserve(roots.count);\n        auto x = roots.first;\n\
    \        for (U i = 0; i < roots.count; ++i) {\n            out.push_back(x);\n\
    \            x = this->mul(x, roots.ratio);\n        }\n        return out;\n\
    \    }\nprivate:\n    U order_ = 0;\n    // Adleman-Manders-Miller for a known\
    \ p-th power (odd prime p | order).\n    // At each step r^p / b has order dividing\
    \ h. Correct it to order h/p.\n    E odd_prime_root(const E& b, U p, U seed) const\
    \ {\n        U t = order_;\n        while (t % p == 0) t /= p;\n        U h =\
    \ order_ / t;\n        E c = root_of_unity(h, seed);\n        E r = this->pow(b,\
    \ inverse_mod(p, t));\n        E e = this->divide(this->pow(r, p), b);\n     \
    \   h /= p;\n        const E omega = this->pow(c, h);\n        while (h > 1 &&\
    \ !this->is_one(e)) {\n            h /= p;\n            auto v = this->pow(e,\
    \ h);\n            U i = 0;\n            while (!this->is_one(v)) {\n        \
    \        v = this->mul(v, omega);\n                ++i;\n            }\n     \
    \       r = this->mul(r, this->pow(c, i));\n            c = this->pow(c, p);\n\
    \            e = this->mul(e, this->pow(c, i));\n        }\n        return r;\n\
    \    }\n    static U inverse_mod(U a, U m) {\n        U r = m, t = a % m, x =\
    \ 0, y = 1;\n        while (t) {\n            U q = r / t, h = r % t;\n      \
    \      U z = static_cast<U>((W(x) + m - W(q) * y % m) % m);\n            r = t;\
    \ t = h; x = y; y = z;\n        }\n        return x;\n    }\n    void check_degree(U\
    \ s) const {\n        if (!s || this->degree() % s) throw std::invalid_argument(\"\
    subfield degree\");\n    }\n    E relative(E x, U s, bool product) const {\n \
    \       check_degree(s);\n        E ans = x;\n        for (U i = s; i < this->degree();\
    \ i += s) {\n            x = frobenius(x, s);\n            ans = product ? this->mul(ans,\
    \ x) : this->add(ans, x);\n        }\n        return ans;\n    }\n    void trim(Poly&\
    \ f) const {\n        while (!f.empty() && f.back() == this->zero()) f.pop_back();\n\
    \    }\n    void monic(Poly& f) const {\n        if (f.empty() || f.back() ==\
    \ this->one()) return;\n        E c = this->inverse(f.back());\n        for (auto&\
    \ x : f) x = this->mul(x, c);\n    }\n    void subtract(Poly& f, const Poly& g)\
    \ const {\n        if (g.size() > f.size()) f.resize(g.size(), this->zero());\n\
    \        for (std::size_t i = 0; i < g.size(); ++i) f[i] = this->sub(f[i], g[i]);\n\
    \        trim(f);\n    }\n    // Monic divisor. Optionally record the quotient\
    \ during long division.\n    void reduce_poly(Poly& a, const Poly& b, Poly* quotient\
    \ = nullptr) const {\n        if (quotient && a.size() >= b.size()) quotient->resize(a.size()-b.size()+1,\
    \ this->zero());\n        while (a.size() >= b.size()) {\n            auto i =\
    \ a.size() - b.size();\n            E c = a.back();\n            if (quotient)\
    \ (*quotient)[i] = c;\n            a.pop_back();\n            if (c == this->zero())\
    \ continue;\n            for (std::size_t j = 0; j + 1 < b.size(); ++j)\n    \
    \            a[i+j] = this->sub(a[i+j], this->mul(c, b[j]));\n        }\n    \
    \    trim(a);\n    }\n    Poly gcd_poly(Poly a, Poly b) const {\n        while\
    \ (!b.empty()) {\n            monic(b);\n            reduce_poly(a, b);\n    \
    \        a.swap(b);\n        }\n        monic(a);\n        return a;\n    }\n\
    \    Poly multiply_mod(const Poly& a, const Poly& b, const Poly& f) const {\n\
    \        if (a.empty() || b.empty()) return {};\n        Poly c(a.size() + b.size()\
    \ - 1, this->zero());\n        for (std::size_t i = 0; i < a.size(); ++i)\n  \
    \          for (std::size_t j = 0; j < b.size(); ++j)\n                c[i+j]\
    \ = this->add(c[i+j], this->mul(a[i], b[j]));\n        reduce_poly(c, f);\n  \
    \      return c;\n    }\n    Poly power_mod(Poly a, U n, const Poly& f) const\
    \ {\n        Poly b{this->one()};\n        for (; n; n >>= 1) {\n            if\
    \ (n & 1) b = multiply_mod(a, b, f);\n            if (n > 1) a = multiply_mod(a,\
    \ a, f);\n        }\n        return b;\n    }\n    // Cantor-Zassenhaus on a product\
    \ of distinct linear factors.\n    Poly split(Poly f, U seed) const {\n      \
    \  std::mt19937_64 gen(seed);\n        std::vector<Poly> todo;\n        todo.push_back(std::move(f));\n\
    \        Poly result;\n        while (!todo.empty()) {\n            auto a = std::move(todo.back());\n\
    \            todo.pop_back();\n            if (a.size() <= 1) continue;\n    \
    \        if (a.size() == 2) {\n                result.push_back(this->neg(a[0]));\n\
    \                continue;\n            }\n            for (;;) {\n          \
    \      Poly h(a.size()-1, this->zero());\n                for (auto& c : h) c\
    \ = random(gen);\n                trim(h);\n                if (this->characteristic()\
    \ == 2) {\n                    auto v = h;\n                    for (std::size_t\
    \ j = 1; j < this->degree(); ++j) {\n                        v = multiply_mod(v,\
    \ v, a);\n                        subtract(h, v);\n                    }\n   \
    \             } else {\n                    h = power_mod(std::move(h), order_\
    \ / 2, a);\n                    subtract(h, Poly{this->one()});\n            \
    \    }\n                auto g = gcd_poly(a, std::move(h));\n                if\
    \ (g.size() <= 1 || g.size() == a.size()) continue;\n                Poly q;\n\
    \                reduce_poly(a, g, &q);\n                if (g.size() > q.size())\
    \ g.swap(q);\n                todo.push_back(std::move(q));\n                todo.push_back(std::move(g));\n\
    \                break;\n            }\n        }\n        return result;\n  \
    \  }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/AlgebraicExtension.hpp
  - daily/math/PolynomialExtensionField.hpp
  - daily/math/Factor64.hpp
  isVerificationFile: false
  path: daily/math/FiniteExtensionField.hpp
  requiredBy:
  - tests/unified_field_extension.cpp
  - daily/math/FieldExtension.hpp
  timestamp: '2026-12-22 11:10:06+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/FiniteExtensionField.hpp
layout: document
title: "\u6709\u9650\u4F53\u30D5\u30A1\u30AF\u30C8\u30EA\u304C\u8FD4\u3059\u6F14\u7B97\
  \u30AA\u30D6\u30B8\u30A7\u30AF\u30C8"
---

<!-- eez:problem-statement -->

## 問題

有限体の演算モデルが与えられる。元の加減乗除、有限体の大きさ、モデル内の番号に対応する元を取得する。
同じ API を、素体・多項式基底・二次拡大などの表現で使う。

## 制約（適用条件）

モデルが体の公理を満たし、元の番号付けが正しいことは呼び出し側の前提。構築時には素数標数と正の次数を検査する。元の個数が $$2^{64}$$ を超えると `overflow_error`。

## API

通常は [FieldExtension](https://28q.github.io/eezCPLibrary/daily/math/FieldExtension.hpp.html) の
`prime_field<F>()`、`finite_field<F>(f)` など、表現に合ったファクトリを使う。
`FiniteExtensionField<Model>` を直接作る場合は、正しい有限体の演算と
`characteristic()`、`degree()`、`index(x)`、`from_index(i)` をモデルで与える。

- `K.cardinality()` は元の総数。$$2^{64}$$ も返せるように 128 ビット型を取る。
- `K.at(i)`：モデルの番号 $$i$$ の元。範囲外は `out_of_range`。
- `K.add(x,y)`、`K.mul(x,y)` などの基本演算はモデルが定める。

## 計算量

`cardinality()` は $$O(1)$$。`at(i)` は範囲判定に加えて、モデルの `from_index(i)` の時間を使う。
四則演算の計算量は表現ごとの説明を参照。

~~~cpp
#include "daily/math/FieldExtension.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>

int main() {
    using F = eez::daily::ModInt<7>;
    const auto k = eez::daily::prime_field<F>();
    assert(k.cardinality() == 7 && k.at(6) == F(6));
    assert(k.add(k.at(6), k.one()) == k.zero());
}
~~~
