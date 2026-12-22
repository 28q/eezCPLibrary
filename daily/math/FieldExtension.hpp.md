---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/LinearConsistencyPlan.hpp
    title: "\u53F3\u8FBA\u3092\u53D6\u308A\u66FF\u3048\u308B\u9023\u7ACB\u4E00\u6B21\
      \u65B9\u7A0B\u5F0F\u3068\u77DB\u76FE\u8A3C\u660E"
  - icon: ':warning:'
    path: daily/linear-algebra/MatrixKrylov.hpp
    title: "\u7DDA\u5F62\u5199\u50CF\u306EKrylov\u5217\u3068\u30D9\u30AF\u30C8\u30EB\
      \u7D2F\u4E57"
  - icon: ':warning:'
    path: daily/math/AlgebraicExtension.hpp
    title: "\u5B9F\u884C\u6642\u306B\u6307\u5B9A\u3057\u305F\u591A\u9805\u5F0F\u306B\
      \u3088\u308B\u4EE3\u6570\u62E1\u5927"
  - icon: ':warning:'
    path: daily/math/BinaryExtensionField.hpp
    title: "\u4E8C\u5143\u62E1\u5927\u4F53\u306E\u6F14\u7B97\u3068\u4E8C\u6B21\u65B9\
      \u7A0B\u5F0F"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':warning:'
    path: daily/math/FiniteExtensionField.hpp
    title: "\u6709\u9650\u4F53\u30D5\u30A1\u30AF\u30C8\u30EA\u304C\u8FD4\u3059\u6F14\
      \u7B97\u30AA\u30D6\u30B8\u30A7\u30AF\u30C8"
  - icon: ':warning:'
    path: daily/math/FiniteExtensionTransforms.hpp
    title: "\u6709\u9650\u4F53\u62E1\u5927\u306E\u5171\u5F79\u30FB\u30C8\u30EC\u30FC\
      \u30B9\u30FB\u30CE\u30EB\u30E0\u30FB\u6700\u5C0F\u591A\u9805\u5F0F"
  - icon: ':heavy_check_mark:'
    path: daily/math/IntegerKthRoot.hpp
    title: "\u6574\u6570 k \u4E57\u6839"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModularSquareRoots.hpp
    title: "\u5408\u6210\u6570\u3092\u542B\u3080\u6CD5\u3067\u306E\u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: daily/math/PolynomialExtensionField.hpp
    title: "\u591A\u9805\u5F0F\u3092\u6CD5\u3068\u3059\u308B\u4F53\u62E1\u5927\u30FB\
      \u5270\u4F59\u74B0\u306E\u56DB\u5247\u6F14\u7B97"
  - icon: ':warning:'
    path: daily/math/PolynomialExtensionMap.hpp
    title: "\u751F\u6210\u5143\u306E\u50CF\u3092\u6307\u5B9A\u3059\u308B\u62E1\u5927\
      \u4F53\u306E\u5199\u50CF\u30FB\u57FA\u5E95\u5909\u63DB"
  - icon: ':warning:'
    path: daily/math/PrimeFieldIrreducibility.hpp
    title: "\u7D20\u4F53\u4E0A\u306E\u591A\u9805\u5F0F\u306E\u65E2\u7D04\u5224\u5B9A\
      \u3068\u62E1\u5927\u4F53\u306E\u69CB\u7BC9"
  - icon: ':warning:'
    path: daily/math/QuadraticExtension.hpp
    title: "\u4E8C\u6B21\u62E1\u5927\u306E\u56DB\u5247\u6F14\u7B97\u30FB\u7D2F\u4E57\
      \u30FB\u30CE\u30EB\u30E0"
  - icon: ':warning:'
    path: daily/math/QuadraticExtensionRoots.hpp
    title: "\u6709\u7406\u6570\u306E k \u4E57\u6839\u3068\u4E8C\u6B21\u62E1\u5927\u306E\
      \u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: daily/math/Rational64.hpp
    title: "64 \u30D3\u30C3\u30C8\u6574\u6570\u3067\u4FDD\u6301\u3059\u308B\u53B3\u5BC6\
      \u306A\u6709\u7406\u6570"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/unified_field_extension.cpp
    title: tests/unified_field_extension.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/FieldExtension.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/FieldExtension.hpp
  bundledCode: "#line 2 \"daily/math/FieldExtension.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/FieldExtension.hpp.html\n\
    #line 2 \"daily/math/FiniteExtensionField.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/FiniteExtensionField.hpp.html\n\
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
    \  }\n};\n} // namespace eez::daily\n#line 2 \"daily/math/QuadraticExtensionRoots.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtensionRoots.hpp.html\n\
    #line 2 \"daily/math/QuadraticExtension.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtension.hpp.html\n\
    \n#line 7 \"daily/math/QuadraticExtension.hpp\"\n\nnamespace eez::daily {\n\n\
    // a + b*u, with u^2 = D. F is an exact field; integers are embedded via F(D).\n\
    // For odd characteristic this is a field iff D is a nonsquare in F.\ntemplate<class\
    \ F, std::int64_t D>\nstruct QuadraticExtension {\n    F a, b;\n    constexpr\
    \ QuadraticExtension(F a = F(0), F b = F(0)) : a(a), b(b) {}\n    static constexpr\
    \ QuadraticExtension generator() { return {F(0), F(1)}; }\n\n    friend constexpr\
    \ bool operator==(const QuadraticExtension&, const QuadraticExtension&) = default;\n\
    \    constexpr QuadraticExtension operator-() const { return {F(0)-a, F(0)-b};\
    \ }\n    constexpr QuadraticExtension conjugate() const { return {a, F(0)-b};\
    \ }\n    constexpr F trace() const { return a+a; }\n    constexpr F norm() const\
    \ { return a*a - F(D)*(b*b); }\n    constexpr QuadraticExtension square() const\
    \ { return {a*a + F(D)*(b*b), (a+a)*b}; }\n\n    friend constexpr QuadraticExtension\
    \ operator+(QuadraticExtension x, QuadraticExtension y) {\n        return {x.a+y.a,\
    \ x.b+y.b};\n    }\n    friend constexpr QuadraticExtension operator-(QuadraticExtension\
    \ x, QuadraticExtension y) {\n        return {x.a-y.a, x.b-y.b};\n    }\n    friend\
    \ constexpr QuadraticExtension operator*(QuadraticExtension x, QuadraticExtension\
    \ y) {\n        return {x.a*y.a + F(D)*(x.b*y.b), x.a*y.b + x.b*y.a};\n    }\n\
    \    constexpr QuadraticExtension& operator+=(QuadraticExtension y) { return *this\
    \ = *this+y; }\n    constexpr QuadraticExtension& operator-=(QuadraticExtension\
    \ y) { return *this = *this-y; }\n    constexpr QuadraticExtension& operator*=(QuadraticExtension\
    \ y) { return *this = *this*y; }\n    constexpr QuadraticExtension pow(std::uint64_t\
    \ e) const {\n        QuadraticExtension x=*this, r(F(1));\n        while (e)\
    \ {\n            if (e & 1) r *= x;\n            e >>= 1;\n            if (e)\
    \ x = x.square();\n        }\n        return r;\n    }\n    std::optional<QuadraticExtension>\
    \ try_inverse() const {\n        const F n = norm();\n        if (n == F(0)) return\
    \ std::nullopt;\n        const F t = F(1)/n;\n        return QuadraticExtension{a*t,\
    \ (F(0)-b)*t};\n    }\n    friend QuadraticExtension operator/(QuadraticExtension\
    \ x, QuadraticExtension y) {\n        auto z = y.try_inverse();\n        if (!z)\
    \ throw std::domain_error(\"noninvertible quadratic element\");\n        return\
    \ x * *z;\n    }\n    QuadraticExtension& operator/=(QuadraticExtension y) { return\
    \ *this = *this/y; }\n};\n}  // namespace eez::daily\n#line 2 \"daily/math/ModularSquareRoots.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/ModularSquareRoots.hpp.html\n\
    #line 13 \"daily/math/ModularSquareRoots.hpp\"\n\nnamespace eez::daily {\nnamespace\
    \ square_root_detail {\nusing U = std::uint64_t;\nusing W = __uint128_t;\n\ninline\
    \ U mul(U a, U b, U m) { return static_cast<U>(W(a) * b % m); }\ninline U sub(U\
    \ a, U b, U m) { return a >= b ? a - b : m - (b - a); }\ninline U power(U a, U\
    \ n, U m) {\n    U result = 1;\n    for (; n; n >>= 1, a = mul(a, a, m))\n   \
    \     if (n & 1) result = mul(result, a, m);\n    return result;\n}\n\n// p is\
    \ already known to be prime.\ninline std::optional<U> prime_root(U a, U p) {\n\
    \    if (p == 2 || a == 0) return a;\n    if (power(a, (p - 1) / 2, p) != 1) return\
    \ std::nullopt;\n    const int s = std::countr_zero(p - 1);\n    const U q = (p\
    \ - 1) >> s;\n    U r = power(a, q / 2 + 1, p);\n    if (s == 1) return r;\n \
    \   U z = 2;\n    while (power(z, (p - 1) / 2, p) != p - 1) ++z;\n    U c = power(z,\
    \ q, p), t = power(a, q, p);\n    int m = s;\n    while (t != 1) {\n        U\
    \ tt = mul(t, t, p);\n        int i = 1;\n        while (tt != 1) { tt = mul(tt,\
    \ tt, p); ++i; }\n        U b = c;\n        for (int j = i + 1; j < m; ++j) b\
    \ = mul(b, b, p);\n        c = mul(b, b, p);\n        r = mul(r, b, p);\n    \
    \    t = mul(t, c, p);\n        m = i;\n    }\n    return r;\n}\n\ninline U inverse(U\
    \ a, U m) {\n    U b = m, x = 1, y = 0;\n    while (b) {\n        const U q =\
    \ a / b;\n        const U r = a % b;\n        const U z = sub(x, mul(q, y, m),\
    \ m);\n        a = b; b = r; x = y; y = z;\n    }\n    return x;\n}\n\ninline\
    \ std::pair<U, std::vector<U>> local(U a, U p, U q, unsigned e) {\n    a %= q;\n\
    \    if (!a) {\n        U stride = 1;\n        for (unsigned j = 0; j < (e + 1)\
    \ / 2; ++j) stride *= p;\n        return {stride, {0}};\n    }\n    unsigned v\
    \ = 0;\n    for (; a % p == 0; a /= p) ++v;\n    if (v % 2) return {1, {}};\n\
    \    U scale = 1;\n    for (unsigned j = 0; j < v / 2; ++j) scale *= p;\n    //\
    \ For v=2h, divide out p^(2h) before lifting the unit roots.\n    const U mod\
    \ = q / scale / scale;\n    std::vector<U> roots;\n    if (p == 2) {\n       \
    \ roots.push_back(1);\n        for (U cur = 2; cur < mod; cur *= 2) {\n      \
    \      std::vector<U> next;\n            for (U r : roots)\n                for\
    \ (U x : {r, r + cur})\n                    if (mul(x, x, cur * 2) == a % (cur\
    \ * 2)) next.push_back(x);\n            if (next.empty()) return {1, {}};\n  \
    \          roots = std::move(next);\n        }\n    } else {\n        const auto\
    \ u = prime_root(a % p, p);\n        if (!u) return {1, {}};\n        U r = *u;\n\
    \        if (mod != p) {\n            const U inv = power(mul(2, r, p), p - 2,\
    \ p);\n            for (U cur = p; cur < mod; cur *= p) {\n                const\
    \ U next = cur * p;\n                // The modular difference is divisible by\
    \ the old modulus cur.\n                const U delta = sub(a % next, mul(r, r,\
    \ next), next);\n                r += cur * mul(delta / cur, inv, p);\n      \
    \      }\n        }\n        roots = {r, mod - r};\n    }\n    for (U& r : roots)\
    \ r *= scale;\n    return {q / scale, std::move(roots)};\n}\n} // namespace square_root_detail\n\
    \ninline std::optional<std::uint64_t> modular_sqrt_prime(std::uint64_t a, std::uint64_t\
    \ p) {\n    if (!is_prime_64(p)) throw std::invalid_argument(\"prime square root\
    \ needs a prime modulus\");\n    return square_root_detail::prime_root(a % p,\
    \ p);\n}\n\nclass ModularSquareRoots {\n    using U = std::uint64_t;\n    U modulus_,\
    \ stride_;\n    std::vector<U> residues_;\n    ModularSquareRoots(U modulus, U\
    \ stride, std::vector<U> residues)\n        : modulus_(modulus), stride_(stride),\
    \ residues_(std::move(residues)) {}\n    friend ModularSquareRoots modular_square_roots(U,\
    \ U);\n\npublic:\n    U modulus() const { return modulus_; }\n    U stride() const\
    \ { return stride_; }\n    std::span<const U> residues() const { return residues_;\
    \ }\n    U count() const { return (modulus_ / stride_) * residues_.size(); }\n\
    \    std::optional<U> kth(U k) const {\n        if (k >= count()) return std::nullopt;\n\
    \        return (k / residues_.size()) * stride_ + residues_[k % residues_.size()];\n\
    \    }\n};\n\ninline ModularSquareRoots modular_square_roots(std::uint64_t a,\
    \ std::uint64_t m) {\n    using namespace square_root_detail;\n    if (!m) throw\
    \ std::invalid_argument(\"square root needs a positive modulus\");\n    const\
    \ auto factors = factorize_64(m);\n    std::vector<U> residues{0};\n    U stride\
    \ = 1;\n    for (std::size_t i = 0, j; i < factors.size(); i = j) {\n        const\
    \ U p = factors[i];\n        U q = 1;\n        for (j = i; j < factors.size()\
    \ && factors[j] == p; ++j) q *= p;\n        auto [next_stride, roots] = local(a,\
    \ p, q, static_cast<unsigned>(j - i));\n        if (roots.empty()) return ModularSquareRoots(m,\
    \ 1, {});\n        // Combine modulo the chosen strides, not the full prime powers.\n\
    \        const U inv = inverse(stride % next_stride, next_stride);\n        std::vector<U>\
    \ next;\n        next.reserve(residues.size() * roots.size());\n        for (U\
    \ x : residues)\n            for (U y : roots) {\n                const U k =\
    \ mul(sub(y, x % next_stride, next_stride), inv, next_stride);\n             \
    \   next.push_back(x + stride * k);\n            }\n        stride *= next_stride;\n\
    \        residues = std::move(next);\n    }\n    std::sort(residues.begin(), residues.end());\n\
    \    return ModularSquareRoots(m, stride, std::move(residues));\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/math/PrimeFieldIrreducibility.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeFieldIrreducibility.hpp.html\n\
    #line 10 \"daily/math/PrimeFieldIrreducibility.hpp\"\n\nnamespace eez::daily {\n\
    \nnamespace prime_field_irred_detail {\nconstexpr bool prime(std::uint32_t p)\
    \ {\n    if (p < 2 || p % 2 == 0) return p == 2;\n    for (std::uint32_t i = 3;\
    \ i <= p / i; i += 2)\n        if (p % i == 0) return false;\n    return true;\n\
    }\n} // namespace prime_field_irred_detail\n\n// Over the prime residue field\
    \ F, return F[X]/f only if f is irreducible.\n// Ascending coefficients; scalar\
    \ multiples and high zero padding are accepted.\ntemplate<class F>\nstd::optional<PolynomialExtensionField<F>>\
    \ try_make_prime_field_extension(std::vector<F> f) {\n    constexpr auto p = F::modulus();\n\
    \    static_assert(p >= 2 && p <= std::numeric_limits<std::uint32_t>::max()\n\
    \                  && prime_field_irred_detail::prime(static_cast<std::uint32_t>(p)),\n\
    \                  \"F must be a static prime residue field with a 32-bit modulus\"\
    );\n    while (!f.empty() && f.back() == F(0)) f.pop_back();\n    if (f.size()\
    \ < 2) return std::nullopt;\n    if (f.back() != F(1)) {\n        const F scale\
    \ = F(1) / f.back();\n        for (F& c : f) c = c * scale;\n    }\n    // Do\
    \ not make the returned field retain arbitrarily long zero padding.\n    if (f.capacity()\
    \ / 2 >= f.size()) std::vector<F>(f.begin(), f.end()).swap(f);\n    PolynomialExtensionField<F>\
    \ algebra(std::move(f));\n    const std::size_t n = algebra.degree();\n    if\
    \ (n == 1) return algebra;\n\n    // Checkpoints n/q for distinct prime divisors\
    \ q of n, largest first.\n    std::vector<std::size_t> checks;\n    std::size_t\
    \ rest = n;\n    for (std::size_t q = 2; q <= rest / q; ++q) {\n        if (rest\
    \ % q != 0) continue;\n        checks.push_back(n / q);\n        do { rest /=\
    \ q; } while (rest % q == 0);\n    }\n    if (rest > 1) checks.push_back(n / rest);\n\
    \n    const auto x = algebra.generator();\n    auto h = x;\n    for (std::size_t\
    \ i = 1; i <= n; ++i) {\n        h = algebra.pow(h, p);  // X^(p^i) mod f; p^i\
    \ itself need not fit.\n        if (!checks.empty() && checks.back() == i) {\n\
    \            // Unit modulo f iff gcd(h-X,f) == 1; do not assume f is irreducible.\n\
    \            if (!algebra.try_inverse(algebra.sub(h, x))) return std::nullopt;\n\
    \            checks.pop_back();\n        }\n    }\n    if (h != x) return std::nullopt;\n\
    \    return algebra;\n}\n\ntemplate<class F>\nbool is_irreducible_prime_field(std::vector<F>\
    \ f) {\n    return try_make_prime_field_extension(std::move(f)).has_value();\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/math/IntegerKthRoot.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/IntegerKthRoot.hpp.html\n\n#line\
    \ 7 \"daily/math/IntegerKthRoot.hpp\"\n\nnamespace eez::daily {\n\ninline constexpr\
    \ std::uint64_t integer_kth_root(std::uint64_t x, unsigned k) {\n    if (!k) throw\
    \ std::invalid_argument(\"zero root exponent\");\n    if (k == 1 || x <= 1) return\
    \ x;\n    const unsigned bits = std::bit_width(x);\n    if (k >= bits) return\
    \ 1;\n    auto fits = [x, k](std::uint64_t a) {\n        std::uint64_t p = 1;\n\
    \        for (unsigned j = 0; j < k; ++j) {\n            if (p > x / a) return\
    \ false;\n            p *= a;\n        }\n        return true;\n    };\n    std::uint64_t\
    \ lo = 1, hi = std::uint64_t(1) << ((bits - 1) / k + 1);\n    while (hi - lo >\
    \ 1) {\n        const auto m = lo + (hi - lo) / 2;\n        (fits(m) ? lo : hi)\
    \ = m;\n    }\n    return lo;\n}\n\n}  // namespace eez::daily\n#line 2 \"daily/math/Rational64.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/Rational64.hpp.html\n#include\
    \ <compare>\n#line 10 \"daily/math/Rational64.hpp\"\n\nnamespace eez::daily {\n\
    \nclass Rational64 {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    struct Wide { U hi,lo; friend auto operator<=>(Wide,Wide)=default; };\n \
    \   static constexpr U sign=U{1}<<63;\n    I n_=0;\n    U d_=1;\n\n    template<std::integral\
    \ T>\n    static constexpr bool neg(T x) {\n        if constexpr (std::signed_integral<T>)\
    \ return x<0;\n        return false;\n    }\n    template<std::integral T>\n \
    \   static constexpr U magnitude(T x) {\n        static_assert(sizeof(T)<=sizeof(U));\n\
    \        const auto u=static_cast<U>(x);\n        return neg(x)?U{0}-u:u;\n  \
    \  }\n\n    static constexpr Wide mult(U x,U y) {\n        const U lo_x=static_cast<std::uint32_t>(x),lo_y=static_cast<std::uint32_t>(y);\n\
    \        const U a=lo_x*lo_y,b=(x>>32)*lo_y+(a>>32);\n        const U c=static_cast<std::uint32_t>(b)+lo_x*(y>>32);\n\
    \        return {(x>>32)*(y>>32)+(b>>32)+(c>>32),(c<<32)|static_cast<std::uint32_t>(a)};\n\
    \    }\n    static constexpr Wide add(Wide x,Wide y) {\n        const U lo=x.lo+y.lo;\n\
    \        return {x.hi+y.hi+(lo<x.lo),lo};\n    }\n    static constexpr Wide sub(Wide\
    \ x,Wide y) {\n        return {x.hi-y.hi-(x.lo<y.lo),x.lo-y.lo};\n    }\n    static\
    \ constexpr std::pair<Wide,U> divmod(Wide x,U d) {\n        if (d==1) return {x,0};\n\
    \        if (!x.hi) return {{0,x.lo/d},x.lo%d};\n        Wide q{};\n        U\
    \ rem=0;\n        for (unsigned bit=128;bit-->0;) {\n            const auto edge=bit>=64?(x.hi>>(bit-64))&1:(x.lo>>bit)&1;\n\
    \            const bool carry=rem>=sign;\n            rem=(rem<<1)|edge;\n   \
    \         if (carry||rem>=d) {\n                rem-=d;\n                if (bit>=64)\
    \ q.hi|=U{1}<<(bit-64);\n                else q.lo|=U{1}<<bit;\n            }\n\
    \        }\n        return {q,rem};\n    }\n\n    static constexpr Rational64\
    \ pack(Wide n,Wide d,bool negative) {\n        if (!n.hi&&!n.lo) return {};\n\
    \        if (n.hi||d.hi||n.lo>sign||(!negative&&n.lo==sign))\n            throw\
    \ std::overflow_error(\"reduced rational out of range\");\n        Rational64\
    \ out;\n        out.n_=negative?(n.lo==sign?std::numeric_limits<I>::min():-static_cast<I>(n.lo)):\n\
    \                        static_cast<I>(n.lo);\n        out.d_=d.lo;\n       \
    \ return out;\n    }\n\n    static constexpr Rational64 plus_minus(Rational64\
    \ a,Rational64 b,bool subtract) {\n        const U g=std::gcd(a.d_,b.d_);\n  \
    \      const auto p=mult(magnitude(a.n_),b.d_/g),q=mult(magnitude(b.n_),a.d_/g);\n\
    \        const bool neg_a=neg(a.n_),neg_b=neg(b.n_)!=subtract;\n        const\
    \ bool negative=neg_a==neg_b||p>=q?neg_a:neg_b;\n        const Wide n=neg_a==neg_b?add(p,q):p>=q?sub(p,q):sub(q,p);\n\
    \        if (!n.hi&&!n.lo) return {};\n        // Any remaining common factor\
    \ must divide gcd(a.denominator,b.denominator).\n        const U common=std::gcd(divmod(n,g).second,g);\n\
    \        return pack(divmod(n,common).first,mult(a.d_/g,b.d_/common),negative);\n\
    \    }\n\npublic:\n    constexpr Rational64()=default;\n\n    template<std::integral\
    \ A,std::integral B=U>\n    constexpr Rational64(A numerator,B denominator=B{1})\
    \ {\n        const U n=magnitude(numerator),d=magnitude(denominator);\n      \
    \  if (!d) throw std::invalid_argument(\"zero rational denominator\");\n     \
    \   const U g=std::gcd(n,d);\n        *this=pack({0,n/g},{0,d/g},neg(numerator)!=neg(denominator));\n\
    \    }\n\n    constexpr I numerator() const noexcept { return n_; }\n    constexpr\
    \ U denominator() const noexcept { return d_; }\n    friend constexpr bool operator==(Rational64,Rational64)=default;\n\
    \    friend constexpr std::strong_ordering operator<=>(Rational64 a,Rational64\
    \ b) {\n        if (neg(a.n_)!=neg(b.n_)) return a.n_<=>b.n_;\n        const auto\
    \ p=mult(magnitude(a.n_),b.d_),q=mult(magnitude(b.n_),a.d_);\n        return neg(a.n_)?q<=>p:p<=>q;\n\
    \    }\n\n    constexpr Rational64 operator-() const { return pack({0,magnitude(n_)},{0,d_},!neg(n_));\
    \ }\n    friend constexpr Rational64 operator+(Rational64 a,Rational64 b) { return\
    \ plus_minus(a,b,false); }\n    friend constexpr Rational64 operator-(Rational64\
    \ a,Rational64 b) { return plus_minus(a,b,true); }\n\n    friend constexpr Rational64\
    \ operator*(Rational64 a,Rational64 b) {\n        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,b.d_),h=std::gcd(y,a.d_);\n\
    \        return pack(mult(x/g,y/h),mult(a.d_/h,b.d_/g),neg(a.n_)!=neg(b.n_));\n\
    \    }\n    friend constexpr Rational64 operator/(Rational64 a,Rational64 b) {\n\
    \        if (!b.n_) throw std::domain_error(\"rational division by zero\");\n\
    \        const U x=magnitude(a.n_),y=magnitude(b.n_),g=std::gcd(x,y),h=std::gcd(a.d_,b.d_);\n\
    \        return pack(mult(x/g,b.d_/h),mult(a.d_/h,y/g),neg(a.n_)!=neg(b.n_));\n\
    \    }\n    constexpr Rational64& operator+=(Rational64 other) { return *this=*this+other;\
    \ }\n    constexpr Rational64& operator-=(Rational64 other) { return *this=*this-other;\
    \ }\n    constexpr Rational64& operator*=(Rational64 other) { return *this=*this*other;\
    \ }\n    constexpr Rational64& operator/=(Rational64 other) { return *this=*this/other;\
    \ }\n};\n\n} // namespace eez::daily\n#line 10 \"daily/math/QuadraticExtensionRoots.hpp\"\
    \n\nnamespace eez::daily {\n\n// sqrt_f(x) -> optional<F>. Exact field, char !=\
    \ 2, D != 0.\n// A base element has either a scalar or a purely radical square\
    \ root, if any.\ntemplate<class F, std::int64_t D, class Sqrt>\nstd::optional<QuadraticExtension<F,D>>\
    \ try_sqrt_extension(const F& x, Sqrt sqrt_f) {\n    using Q = QuadraticExtension<F,D>;\n\
    \    if (F(D) == F(0) || F(2) == F(0)) throw std::invalid_argument(\"degenerate\
    \ quadratic\");\n    if (auto t = sqrt_f(x)) return Q(*t);\n    if (auto t = sqrt_f(x\
    \ / F(D))) return Q(F(0), *t);\n    return std::nullopt;\n}\n\n// For b != 0,\
    \ (r+s*u)^2=a+b*u implies 2r^2=a +/- sqrt(norm(x)).\ntemplate<class F, std::int64_t\
    \ D, class Sqrt>\nstd::optional<QuadraticExtension<F,D>> quadratic_sqrt(QuadraticExtension<F,D>\
    \ x, Sqrt sqrt_f) {\n    using Q = QuadraticExtension<F,D>;\n    if (x.b == F(0))\
    \ return try_sqrt_extension<F,D>(x.a, sqrt_f);\n    if (F(D) == F(0) || F(2) ==\
    \ F(0)) throw std::invalid_argument(\"degenerate quadratic\");\n    auto t = sqrt_f(x.norm());\n\
    \    if (!t) return std::nullopt;\n    for (int i = 0; i != 2; ++i) {\n      \
    \  auto r = sqrt_f((x.a + *t) / F(2));\n        if (r && *r != F(0)) {\n     \
    \       Q y(*r, x.b / (*r + *r));\n            if (y.square() == x) return y;\n\
    \        }\n        *t = F(0) - *t;\n    }\n    return std::nullopt;\n}\n\ntemplate<class\
    \ F>\nstd::optional<F> prime_scalar_sqrt(F x) {\n    if (auto r = modular_sqrt_prime(x.value(),\
    \ F::modulus())) return F(*r);\n    return std::nullopt;\n}\n\n// A reduced fraction\
    \ has a rational k-th root iff both magnitudes are\n// perfect k-th powers and\
    \ a negative sign is compatible with k.\ninline std::optional<Rational64> rational_kth_root(Rational64\
    \ x, std::uint64_t k) {\n    using U = std::uint64_t;\n    if (!k) throw std::invalid_argument(\"\
    zero root exponent\");\n    if (k == 1) return x;\n    const bool negative = x.numerator()\
    \ < 0;\n    if (negative && !(k & 1)) return std::nullopt;\n    const U n = negative\
    \ ? U(0) - U(x.numerator()) : U(x.numerator());\n    auto exact = [k](U a) ->\
    \ std::optional<U> {\n        if (a <= 1) return a;\n        if (k >= 64) return\
    \ std::nullopt;\n        U t = integer_kth_root(a, static_cast<unsigned>(k));\n\
    \        U v = 1;\n        for (U i = 0; i < k; ++i) v *= t; // t^k <= a\n   \
    \     if (v == a) return t;\n        return std::nullopt;\n    };\n    const auto\
    \ a = exact(n), b = exact(x.denominator());\n    if (!a || !b) return std::nullopt;\n\
    \    Rational64 y(*a, *b);\n    return negative ? -y : y;\n}\n\ntemplate<class\
    \ F, std::int64_t D>\nstd::optional<QuadraticExtension<F,D>> quadratic_sqrt(QuadraticExtension<F,D>\
    \ x) {\n    return quadratic_sqrt(x, [](F y) -> std::optional<F> {\n        if\
    \ constexpr (std::is_same_v<F,Rational64>) return rational_kth_root(y, 2);\n \
    \       else if constexpr (requires { F::modulus(); y.value(); }) return prime_scalar_sqrt(y);\n\
    \        else return quadratic_sqrt(y);\n    });\n}\n\n// Over F_p, a single nonsquare\
    \ D works for every input, with no tables.\ntemplate<std::int64_t D, class F>\n\
    QuadraticExtension<F,D> sqrt_ext(F x) {\n    constexpr auto p = F::modulus();\n\
    \    static_assert(p > 2 && prime_field_irred_detail::prime(p));\n    static const\
    \ bool valid = F(D).pow((p - 1) / 2) == F(-1);\n    if (!valid) throw std::invalid_argument(\"\
    D must be a nonsquare\");\n    return try_sqrt_extension<F,D>(x, prime_scalar_sqrt<F>).value();\n\
    }\n\ntemplate<class F, std::int64_t D>\nstd::optional<QuadraticExtension<F,D>>\
    \ sqrt(QuadraticExtension<F,D> x) {\n    return quadratic_sqrt(x);\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/math/BinaryExtensionField.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BinaryExtensionField.hpp.html\n\
    #line 8 \"daily/math/BinaryExtensionField.hpp\"\n\nnamespace eez::daily {\n\n\
    // Polynomial-basis GF(2^degree); the leading monomial of the modulus is implicit.\n\
    class BinaryExtensionField {\npublic:\n    using Word=std::uint64_t;\nprivate:\n\
    \    unsigned degree_;\n    Word lower_,mask_,top_;\n    std::array<Word,64> artin_basis_{},artin_witness_{};\n\
    \n    static Word rem(Word a,Word b) {\n        const auto db=std::bit_width(b);\n\
    \        for(auto da=std::bit_width(a);da>=db;da=std::bit_width(a))\n        \
    \    a^=b<<(da-db);\n        return a;\n    }\n    static Word gcd(Word a,Word\
    \ b) {\n        while(b) { const auto r=rem(a,b);a=b;b=r; }\n        return a;\n\
    \    }\n\n    Word modulus_remainder(Word b) const {\n        if(b==1) return\
    \ 0;\n        const auto lead=Word{1}<<(std::bit_width(b)-1);\n        Word x=1;\n\
    \        for(unsigned i=0;i<degree_;++i) {\n            x<<=1;\n            if(x&lead)\
    \ x^=b;\n        }\n        return x^rem(lower_,b);\n    }\n\n    Word times(Word\
    \ a,Word b) const {\n        Word c=0;\n        while(b) {\n            if(b&1)\
    \ c^=a;\n            b>>=1;\n            const bool reduce=(a&top_)!=0;\n    \
    \        a=(a<<1)&mask_;\n            if(reduce) a^=lower_;\n        }\n     \
    \   return c;\n    }\n\n    bool irreducible() const {\n        const Word x=degree_==1?lower_:2;\n\
    \        Word f=x;\n        for(unsigned i=1;i<=degree_;++i) {\n            f=times(f,f);\n\
    \            if(i<=degree_/2) {\n                const auto d=f^x;\n         \
    \       if(!d || gcd(d,modulus_remainder(d))!=1) return false;\n            }\n\
    \        }\n        return f==x;\n    }\n\n    void check(Word a) const {\n  \
    \      if(a&~mask_) throw std::invalid_argument(\"noncanonical binary field element\"\
    );\n    }\n\npublic:\n    BinaryExtensionField(unsigned degree,Word lower) : degree_(degree),lower_(lower)\
    \ {\n        if(!degree || degree>64) throw std::invalid_argument(\"invalid binary\
    \ field degree\");\n        mask_=degree==64?~Word{0}:(Word{1}<<degree)-1;\n \
    \       top_=Word{1}<<(degree-1);\n        if((lower&~mask_) || !irreducible())\
    \ throw std::invalid_argument(\"reducible binary field polynomial\");\n      \
    \  for(unsigned j=0;j<degree;++j) {\n            Word w=Word{1}<<j, z=times(w,w)^w;\n\
    \            while(z) {\n                const auto k=std::bit_width(z)-1;\n \
    \               if(!artin_basis_[k]) {\n                    artin_basis_[k]=z;\n\
    \                    artin_witness_[k]=w;\n                    break;\n      \
    \          }\n                z^=artin_basis_[k];\n                w^=artin_witness_[k];\n\
    \            }\n        }\n    }\n\n    unsigned degree() const { return degree_;\
    \ }\n    Word add(Word a,Word b) const { check(a);check(b);return a^b; }\n   \
    \ Word multiply(Word a,Word b) const { check(a);check(b);return times(a,b); }\n\
    \    Word power(Word a,Word e) const {\n        check(a);\n        Word r=1;\n\
    \        while(e) {\n            if(e&1) r=times(r,a);\n            e>>=1;\n \
    \           if(e) a=times(a,a);\n        }\n        return r;\n    }\n    Word\
    \ inverse(Word a) const {\n        check(a);\n        if(!a) throw std::domain_error(\"\
    zero has no field inverse\");\n        return power(a,mask_-1);\n    }\n    Word\
    \ trace(Word a) const {\n        check(a);\n        Word tr=a;\n        for(unsigned\
    \ i=1;i<degree_;++i) { a=times(a,a);tr^=a; }\n        return tr;\n    }\n    std::optional<Word>\
    \ solve_artin_schreier(Word a) const {\n        check(a);\n        Word x=0;\n\
    \        while(a) {\n            const auto j=std::bit_width(a)-1;\n         \
    \   if(!artin_basis_[j]) return std::nullopt;\n            a^=artin_basis_[j];\n\
    \            x^=artin_witness_[j];\n        }\n        return x;\n    }\n};\n\
    }  // namespace eez::daily\n#line 2 \"daily/math/FiniteExtensionTransforms.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/FiniteExtensionTransforms.hpp.html\n\
    #line 2 \"daily/linear-algebra/MatrixKrylov.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/MatrixKrylov.hpp.html\n\
    #line 10 \"daily/linear-algebra/MatrixKrylov.hpp\"\n\nnamespace eez::daily {\n\
    \ntemplate<class T>\nclass MatrixKrylov {\n    T zero_,one_;\n    std::size_t\
    \ dimension_;\n    std::vector<std::vector<T>> terms_;\n    std::vector<T> recurrence_;\n\
    \n    std::vector<T> reduce_product(const std::vector<T>& a,const std::vector<T>&\
    \ b) const {\n        const auto d=a.size();\n        std::vector<T> c(d+d-1,zero_);\n\
    \        for(std::size_t i=0;i<d;++i)\n            for(std::size_t j=0;j<d;++j)c[i+j]=c[i+j]+a[i]*b[j];\n\
    \        for(std::size_t i=c.size();i-- >d;) {\n            const T x=c[i];\n\
    \            for(std::size_t j=0;j<d;++j)c[i-d+j]=c[i-d+j]+x*recurrence_[j];\n\
    \        }\n        return std::vector<T>(c.begin(),c.begin()+d);\n    }\npublic:\n\
    \    template<class Apply,class Inverse>\n    MatrixKrylov(std::span<const T>\
    \ start,const T& zero,const T& one,Apply apply,Inverse inv)\n        :zero_(zero),one_(one),dimension_(start.size())\
    \ {\n        const auto n=dimension_;\n        if(n>std::numeric_limits<std::size_t>::max()/2)\n\
    \            throw std::length_error(\"Krylov dimension too large\");\n      \
    \  std::vector<std::vector<T>> basis(n),proof(n);\n        std::vector<T> current(start.begin(),start.end());\n\
    \        for(std::size_t k=0;k<=n;++k){\n            auto r=current;\n       \
    \     std::vector<T> c(k+1,zero_);\n            c[k]=one_;\n            for(std::size_t\
    \ j=0;j<n;++j)\n                if(!basis[j].empty()&&!(r[j]==zero_)) {\n    \
    \                const T t=r[j];\n                    for(std::size_t i=j;i<n;++i)r[i]=r[i]-t*basis[j][i];\n\
    \                    for(std::size_t i=0;i<proof[j].size();++i)c[i]=c[i]-t*proof[j][i];\n\
    \                }\n            std::size_t j=0;\n            while(j<n&&r[j]==zero_)++j;\n\
    \            if(j==n) {\n                for(std::size_t i=0;i<k;++i)recurrence_.push_back(zero_-c[i]);\n\
    \                return;\n            }\n            const T scale=inv(r[j]);\n\
    \            for(std::size_t i=j;i<n;++i)r[i]=r[i]*scale;\n            for(auto&\
    \ t:c)t=t*scale;\n            basis[j]=std::move(r);\n            proof[j]=std::move(c);\n\
    \            terms_.push_back(std::move(current));\n            current=apply(std::span<const\
    \ T>(terms_.back()));\n            if(current.size()!=n)throw std::invalid_argument(\"\
    Krylov map dimension\");\n        }\n        throw std::invalid_argument(\"Krylov\
    \ requires a linear map over an exact field\");\n    }\n    const std::vector<T>&\
    \ recurrence() const { return recurrence_; }\n    std::vector<T> power(std::uint64_t\
    \ k) const {\n        const auto d=terms_.size();\n        if(!d)return std::vector<T>(dimension_,zero_);\n\
    \        if(k<d)return terms_[k];\n        std::vector<T> p(d,zero_),q(d,zero_);\n\
    \        p[0]=one_;\n        if(d==1)q[0]=recurrence_[0];else q[1]=one_;\n   \
    \     while(k){\n            if(k&1)p=reduce_product(p,q);\n            k>>=1;\n\
    \            if(k)q=reduce_product(q,q);\n        }\n        std::vector<T> result(dimension_,zero_);\n\
    \        for(std::size_t i=0;i<d;++i)\n            for(std::size_t j=0;j<dimension_;++j)result[j]=result[j]+p[i]*terms_[i][j];\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n#line 11 \"daily/math/FiniteExtensionTransforms.hpp\"\
    \n\nnamespace eez::daily {\n\n// F is the prime field of characteristic p; K's\
    \ modulus must be irreducible.\ntemplate<class F>\nclass FiniteExtensionTransforms\
    \ {\npublic:\n    using Field = PolynomialExtensionField<F>;\n    using Element\
    \ = typename Field::Element;\n\nprivate:\n    Field k_;\n    std::vector<Element>\
    \ columns_;  // coordinates of (X^i)^p\n    Element traces_;               //\
    \ Tr(X^i)\n\n    void check(const Element& a) const {\n        if (a.size() !=\
    \ k_.degree()) throw std::invalid_argument(\"extension element length\");\n  \
    \  }\n    void subfield(std::size_t s) const {\n        if (!s || k_.degree()\
    \ % s) throw std::invalid_argument(\"subfield degree must divide extension degree\"\
    );\n    }\n    Element step(const Element& a) const {\n        auto b = k_.zero();\n\
    \        for (std::size_t j = 0; j < a.size(); ++j)\n            if (!(a[j] ==\
    \ F(0)))\n                for (std::size_t i = 0; i < b.size(); ++i) b[i] = b[i]\
    \ + a[j] * columns_[j][i];\n        return b;\n    }\n    Element relative(const\
    \ Element& a, std::size_t s, bool product) const {\n        check(a); subfield(s);\n\
    \        auto b = a, r = a;\n        for (std::size_t i = 1; i < k_.degree() /\
    \ s; ++i) {\n            for (std::size_t j = 0; j < s; ++j) b = step(b);\n  \
    \          r = product ? k_.mul(r, b) : k_.add(r, b);\n        }\n        return\
    \ r;\n    }\n\npublic:\n    explicit FiniteExtensionTransforms(Field k, std::uint64_t\
    \ p = F::modulus())\n        : k_(std::move(k)), traces_(k_.zero()) {\n      \
    \  if (p < 2 || !(F(p) == F(0))) throw std::invalid_argument(\"incompatible characteristic\"\
    );\n        if constexpr (requires { F::modulus(); }) {\n            if (p !=\
    \ F::modulus()) throw std::invalid_argument(\"base modulus mismatch\");\n    \
    \    }\n        const auto d = k_.degree();\n        columns_.reserve(d);\n  \
    \      columns_.push_back(k_.one());\n        if (d > 1) {\n            const\
    \ auto xp = k_.pow(k_.generator(), p);\n            columns_.push_back(xp);\n\
    \            for (std::size_t i = 2; i < d; ++i) columns_.push_back(k_.mul(columns_.back(),\
    \ xp));\n        }\n        // Newton sums of the defining polynomial; no division\
    \ by i in characteristic p.\n        const auto& m = k_.modulus();\n        traces_[0]\
    \ = F(d);\n        for (std::size_t i = 1; i < d; ++i) {\n            auto sum\
    \ = F(i) * m[d-i];\n            for (std::size_t j = 1; j < i; ++j) sum = sum\
    \ + m[d-j] * traces_[i-j];\n            traces_[i] = F(0) - sum;\n        }\n\
    \    }\n\n    Element frobenius(Element a, std::uint64_t steps = 1) const {\n\
    \        check(a);\n        for (auto n = steps % k_.degree(); n; --n) a = step(a);\n\
    \        return a;\n    }\n    bool in_subfield(const Element& a, std::size_t\
    \ s) const {\n        subfield(s);\n        return frobenius(a, s) == a;\n   \
    \ }\n    std::vector<Element> conjugates(const Element& a) const {\n        check(a);\n\
    \        std::vector<Element> orbit{a};\n        for (;;) {\n            auto\
    \ next = step(orbit.back());\n            if (next == a) return orbit;\n     \
    \       if (orbit.size() == k_.degree()) throw std::domain_error(\"Frobenius orbit\
    \ does not close\");\n            orbit.push_back(std::move(next));\n        }\n\
    \    }\n    F trace(const Element& a) const {\n        check(a);\n        F r(0);\n\
    \        for (std::size_t i = 0; i < a.size(); ++i) r = r + a[i] * traces_[i];\n\
    \        return r;\n    }\n    F norm(const Element& a) const { return relative(a,\
    \ 1, true)[0]; }\n    Element relative_trace(const Element& a, std::size_t s)\
    \ const {\n        if (s == 1) return k_.constant(trace(a));\n        return relative(a,\
    \ s, false);\n    }\n    Element relative_norm(const Element& a, std::size_t s)\
    \ const { return relative(a, s, true); }\n\n    // First linear dependence of\
    \ 1, a, a^2, ... over F.\n    std::vector<F> minimal_polynomial(const Element&\
    \ a) const {\n        check(a);\n        auto one = k_.one();\n        MatrixKrylov<F>\
    \ plan(one, F(0), F(1), [&](std::span<const F> v) {\n            return k_.mul(a,\
    \ Element(v.begin(), v.end()));\n        }, [](const F& x) { return F(1) / x;\
    \ });\n        auto m = plan.recurrence();\n        for (auto& c : m) c = F(0)\
    \ - c;\n        m.push_back(F(1));\n        return m;\n    }\n};\n\n}  // namespace\
    \ eez::daily\n#line 2 \"daily/math/PolynomialExtensionMap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionMap.hpp.html\n\
    \n#line 2 \"daily/linear-algebra/LinearConsistencyPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/LinearConsistencyPlan.hpp.html\n\
    #line 8 \"daily/linear-algebra/LinearConsistencyPlan.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class F>\nstruct LinearConsistencyResult {\n    bool consistent;\n\
    \    std::vector<F> particular,contradiction;\n};\n\n// Exact field. Reuses the\
    \ same row operations for many right-hand sides.\ntemplate<class F>\nclass LinearConsistencyPlan\
    \ {\n    using I=std::size_t;\n    using Row=std::vector<F>;\n    I cols_;\n \
    \   std::vector<Row> rref_, transform_;\n    std::vector<I> pivots_;\n\n    static\
    \ F invert(F x) {\n        if constexpr(requires { x.inv(); }) return x.inv();\n\
    \        else return F{1}/x;\n    }\n\npublic:\n    LinearConsistencyPlan(I cols,std::vector<Row>\
    \ a)\n        : cols_(cols),rref_(std::move(a)),transform_(rref_.size(),Row(rref_.size(),F{0}))\
    \ {\n        const auto m=rref_.size();\n        for(I i=0;i<m;++i) {\n      \
    \      if(rref_[i].size()!=cols_) throw std::invalid_argument(\"ragged linear\
    \ consistency matrix\");\n            transform_[i][i]=F{1};\n        }\n    \
    \    for(I j=0;j<cols_ && pivots_.size()<m;++j) {\n            const auto r=pivots_.size();\n\
    \            auto p=r;\n            while(p<m && rref_[p][j]==F{0}) ++p;\n   \
    \         if(p==m) continue;\n            rref_[r].swap(rref_[p]);transform_[r].swap(transform_[p]);\n\
    \            const auto inv=invert(rref_[r][j]);\n            for(I q=j;q<cols_;++q)\
    \ rref_[r][q]=rref_[r][q]*inv;\n            for(auto& x:transform_[r]) x=x*inv;\n\
    \            for(I i=0;i<m;++i) if(i!=r && !(rref_[i][j]==F{0})) {\n         \
    \       const auto x=rref_[i][j];\n                for(I q=j;q<cols_;++q) rref_[i][q]=rref_[i][q]-x*rref_[r][q];\n\
    \                for(I q=0;q<m;++q) transform_[i][q]=transform_[i][q]-x*transform_[r][q];\n\
    \            }\n            pivots_.push_back(j);\n        }\n    }\n\n    I rank()\
    \ const { return pivots_.size(); }\n\n    // Inconsistent: y^T*A=0 and y^T*b=1,\
    \ where y=contradiction.\n    LinearConsistencyResult<F> solve(std::span<const\
    \ F> b) const {\n        const auto m=rref_.size(),r=rank();\n        if(b.size()!=m)\
    \ throw std::invalid_argument(\"linear consistency right-hand side size\");\n\
    \        Row x(cols_,F{0});\n        for(I i=0;i<m;++i) {\n            F z{0};\n\
    \            for(I j=0;j<m;++j) z=z+transform_[i][j]*b[j];\n            if(i<r)\
    \ x[pivots_[i]]=z;\n            else if(!(z==F{0})) {\n                auto y=transform_[i];\n\
    \                const auto f=invert(z);\n                for(auto& t:y) t=t*f;\n\
    \                return {false,{},std::move(y)};\n            }\n        }\n \
    \       return {true,std::move(x),{}};\n    }\n\n    std::vector<Row> right_kernel()\
    \ const {\n        std::vector<Row> basis;\n        for(I i=0,p=0;i<cols_;++i)\n\
    \            if(p<rank() && pivots_[p]==i) ++p;\n            else {\n        \
    \        auto& v=basis.emplace_back(cols_,F{0});\n                v[i]=F{1};\n\
    \                for(I j=0;j<rank();++j) v[pivots_[j]]=F{0}-rref_[j][i];\n   \
    \         }\n        return basis;\n    }\n\n    std::vector<Row> left_kernel()\
    \ const {\n        return {transform_.begin()+rank(),transform_.end()};\n    }\n\
    };\n}  // namespace eez::daily\n#line 11 \"daily/math/PolynomialExtensionMap.hpp\"\
    \n\nnamespace eez::daily {\n\n// F[x]/(f) -> F[y]/(g), specified by a supplied\
    \ image of x. F is an exact field.\n// Does not require f or g to be irreducible.\
    \ Owns the computed map, not the contexts.\ntemplate<class F>\nclass PolynomialExtensionMap\
    \ {\npublic:\n    using Context = PolynomialExtensionField<F>;\n    using Element\
    \ = typename Context::Element;\n\nprivate:\n    std::size_t target_degree_;\n\
    \    std::vector<Element> columns_;  // 1, image, ..., image^(deg(f)-1)\n\n  \
    \  static void add_scaled(Element& a, const Element& b, const F& c) {\n      \
    \  if (!(c == F(0)))\n            for (std::size_t i = 0; i < a.size(); ++i) a[i]\
    \ = a[i] + b[i] * c;\n    }\n\n    std::vector<Element> rows() const {\n     \
    \   std::vector<Element> matrix(target_degree_, Element(source_degree(), F(0)));\n\
    \        for (std::size_t j = 0; j < source_degree(); ++j)\n            for (std::size_t\
    \ i = 0; i < target_degree_; ++i)\n                matrix[i][j] = columns_[j][i];\n\
    \        return matrix;\n    }\n\npublic:\n    PolynomialExtensionMap(const Context&\
    \ source, const Context& target, const Element& image)\n        : target_degree_(target.degree())\
    \ {\n        if (image.size() != target_degree_)\n            throw std::invalid_argument(\"\
    extension map: wrong generator image size\");\n        columns_.reserve(source.degree());\n\
    \        auto power = target.one(), value = target.zero();\n        const auto&\
    \ f = source.modulus();\n        for (std::size_t j = 0; j < source.degree();\
    \ ++j) {\n            add_scaled(value, power, f[j]);\n            columns_.push_back(std::move(power));\n\
    \            power = target.mul(columns_.back(), image);\n        }\n        //\
    \ f is monic: the only remaining term is image^deg(f).\n        if (!(target.add(value,\
    \ power) == target.zero()))\n            throw std::invalid_argument(\"extension\
    \ map: generator image does not satisfy source modulus\");\n    }\n\n    std::size_t\
    \ source_degree() const { return columns_.size(); }\n    std::size_t target_degree()\
    \ const { return target_degree_; }\n\n    Element apply(const Element& a) const\
    \ {\n        if (a.size() != source_degree())\n            throw std::invalid_argument(\"\
    extension map: wrong source element size\");\n        Element y(target_degree_,\
    \ F(0));\n        for (std::size_t j = 0; j < source_degree(); ++j) add_scaled(y,\
    \ columns_[j], a[j]);\n        return y;\n    }\n\n    class PreimagePlan {\n\
    \        friend class PolynomialExtensionMap;\n        std::size_t s_, t_;\n \
    \       LinearConsistencyPlan<F> solver_;\n        explicit PreimagePlan(const\
    \ PolynomialExtensionMap& map)\n            : s_(map.source_degree()), t_(map.target_degree()),\
    \ solver_(s_, map.rows()) {}\n\n    public:\n        std::size_t rank() const\
    \ { return solver_.rank(); }\n        bool is_injective() const { return rank()\
    \ == s_; }\n        bool is_surjective() const { return rank() == t_; }\n\n  \
    \      // One preimage with free coordinates zero, or nullopt if outside the image.\n\
    \        std::optional<Element> preimage(const Element& y) const {\n         \
    \   auto answer = solver_.solve(y);\n            if (!answer.consistent) return\
    \ std::nullopt;\n            return std::move(answer.particular);\n        }\n\
    \        std::vector<Element> kernel_basis() const { return solver_.right_kernel();\
    \ }\n    };\n\n    // Optional: no matrix elimination is performed for forward-only\
    \ usage.\n    PreimagePlan preimage_plan() const { return PreimagePlan(*this);\
    \ }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 7 \"daily/math/ModInt.hpp\"\
    \n#include <istream>\n#include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\
    \nnamespace eez::daily {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P\
    \ >= 2);\n    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n\
    \    template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 9 \"daily/math/FieldExtension.hpp\"\
    \n\nnamespace eez::daily {\nnamespace field_extension_detail {\nusing U = std::uint64_t;\n\
    \ntemplate<class F, class T>\nstruct ScalarModel {\n    using Element = T;\n \
    \   static constexpr U characteristic() { return F::modulus(); }\n    static T\
    \ zero() { return T(F(0)); }\n    static T one() { return T(F(1)); }\n    static\
    \ T constant(F a) { return T(a); }\n    static T add(T x, T y) { return x + y;\
    \ }\n    static T sub(T x, T y) { return x - y; }\n    static T neg(T x) { return\
    \ -x; }\n    static T mul(T x, T y) { return x * y; }\n    static T pow(T x, U\
    \ e) { return x.pow(e); }\n    static std::optional<T> try_inverse(T x) {\n  \
    \      if (x == zero()) return std::nullopt;\n        return one() / x;\n    }\n\
    };\n\ntemplate<class F>\nstruct PrimeModel : ScalarModel<F,F> {\n    static constexpr\
    \ U degree() { return 1; }\n    static F from_index(U i) { return F(i); }\n  \
    \  static U index(F x) { return x.value(); }\n};\n\ntemplate<class F, std::int64_t\
    \ D>\nstruct QuadraticModel : ScalarModel<F,QuadraticExtension<F,D>> {\n    using\
    \ Q = QuadraticExtension<F,D>;\n    QuadraticModel() {\n        if (F::modulus()\
    \ == 2 || !is_prime_64(F::modulus()) ||\n            F(D).pow((F::modulus() -\
    \ 1) / 2) != F(-1))\n            throw std::invalid_argument(\"not a quadratic\
    \ field\");\n    }\n    static constexpr U degree() { return 2; }\n    static\
    \ Q generator() { return Q::generator(); }\n    static Q from_index(U i) { return\
    \ Q(F(i % F::modulus()), F(i / F::modulus())); }\n    static U index(Q x) { return\
    \ x.a.value() + U(x.b.value()) * F::modulus(); }\n};\n\ntemplate<class F>\nstruct\
    \ PolynomialModel : PolynomialExtensionField<F> {\n    using K = PolynomialExtensionField<F>;\n\
    \    using E = typename K::Element;\n    explicit PolynomialModel(K f) : K(std::move(f))\
    \ {}\n    static U characteristic() { return F::modulus(); }\n    E from_index(U\
    \ i) const {\n        auto x = this->zero();\n        for (auto& a : x) { a =\
    \ F(i % characteristic()); i /= characteristic(); }\n        return x;\n    }\n\
    \    U index(const E& x) const {\n        if (x.size() != this->degree()) throw\
    \ std::invalid_argument(\"element length\");\n        U r = 0;\n        for (auto\
    \ i = x.size(); i; --i) r = r * characteristic() + x[i-1].value();\n        return\
    \ r;\n    }\n};\n\nstruct BinaryModel : BinaryExtensionField {\n    using Element\
    \ = U;\n    using BinaryExtensionField::BinaryExtensionField;\n    static constexpr\
    \ U characteristic() { return 2; }\n    static constexpr U zero() { return 0;\
    \ }\n    static constexpr U one() { return 1; }\n    static constexpr U constant(U\
    \ n) { return n & 1; }\n    U index(U x) const { return add(x, 0); }\n    U from_index(U\
    \ i) const { return index(i); }\n    U sub(U x, U y) const { return add(x, y);\
    \ }\n    U neg(U x) const { return index(x); }\n    U mul(U x, U y) const { return\
    \ multiply(x, y); }\n    U pow(U x, U n) const { return power(x, n); }\n    std::optional<U>\
    \ try_inverse(U x) const {\n        if (!x) return std::nullopt;\n        return\
    \ BinaryExtensionField::inverse(x);\n    }\n};\n} // namespace field_extension_detail\n\
    \ntemplate<class F>\nauto prime_field() {\n    return FiniteExtensionField(field_extension_detail::PrimeModel<F>{});\n\
    }\n\ntemplate<class F, std::int64_t D>\nauto quadratic_field() {\n    return FiniteExtensionField(field_extension_detail::QuadraticModel<F,D>{});\n\
    }\n\ninline auto binary_field(unsigned degree, std::uint64_t lower) {\n    return\
    \ FiniteExtensionField(field_extension_detail::BinaryModel(degree, lower));\n\
    }\n\ntemplate<class F>\nusing PolynomialFiniteField = FiniteExtensionField<field_extension_detail::PolynomialModel<F>>;\n\
    \ntemplate<class F>\nPolynomialFiniteField<F> finite_field(std::vector<F> modulus)\
    \ {\n    auto k = try_make_prime_field_extension<F>(std::move(modulus));\n   \
    \ if (!k) throw std::invalid_argument(\"reducible or constant field modulus\"\
    );\n    return PolynomialFiniteField<F>(field_extension_detail::PolynomialModel<F>(std::move(*k)));\n\
    }\n\n// Uniform monic trials, irreducibility checked before returning.\ntemplate<class\
    \ F>\nPolynomialFiniteField<F> finite_field_of_degree(std::size_t n, std::uint64_t\
    \ seed = 42) {\n    if (!n) throw std::invalid_argument(\"zero degree\");\n  \
    \  __uint128_t q = 1;\n    for (std::size_t i = 0; i < n; ++i) {\n        q *=\
    \ F::modulus();\n        if (q > (__uint128_t(1) << 64)) throw std::overflow_error(\"\
    field cardinality exceeds 2^64\");\n    }\n    std::mt19937_64 gen(seed);\n  \
    \  std::uniform_int_distribution<std::uint64_t> draw(0, F::modulus() - 1);\n \
    \   std::vector<F> f(n + 1, F(1));\n    for (;;) {\n        for (std::size_t i\
    \ = 0; i < n; ++i) f[i] = F(draw(gen));\n        if (auto k = try_make_prime_field_extension<F>(f))\n\
    \            return PolynomialFiniteField<F>(field_extension_detail::PolynomialModel<F>(std::move(*k)));\n\
    \    }\n}\n\ntemplate<class F>\nstd::optional<PolynomialExtensionMap<F>> field_embedding(\n\
    \        const PolynomialFiniteField<F>& source, const PolynomialFiniteField<F>&\
    \ target,\n        std::uint64_t seed = 42) {\n    if (target.degree() % source.degree())\
    \ return std::nullopt;\n    typename PolynomialFiniteField<F>::Poly f;\n    for\
    \ (const auto& a : source.modulus()) f.push_back(target.constant(a));\n    auto\
    \ roots = target.polynomial_roots(std::move(f), seed);\n    return PolynomialExtensionMap<F>(source,\
    \ target, roots.at(0));\n}\n\n// Solve sum c[i] * X^(p^i) = b as a prime-field\
    \ linear system.\n// Cache the returned plan for multiple b, or ask for its entire\
    \ kernel.\ntemplate<class F>\nLinearConsistencyPlan<F> linearized_plan(\n    \
    \    const PolynomialFiniteField<F>& k, const std::vector<std::vector<F>>& c)\
    \ {\n    const auto n = k.degree();\n    std::vector<std::vector<F>> a(n, k.zero());\n\
    \    for (std::size_t j = 0; j < n; ++j) {\n        auto v = k.zero(), y = k.zero();\n\
    \        v[j] = F(1);\n        for (const auto& t : c) {\n            y = k.add(y,\
    \ k.mul(t, v));\n            v = k.frobenius(v);\n        }\n        for (std::size_t\
    \ i = 0; i < n; ++i) a[i][j] = y[i];\n    }\n    return LinearConsistencyPlan<F>(n,\
    \ std::move(a));\n}\n\ntemplate<class F>\nstd::optional<std::vector<F>> artin_schreier(\n\
    \        const PolynomialFiniteField<F>& k, const std::vector<F>& b) {\n    auto\
    \ sol = linearized_plan<F>(k, {k.neg(k.one()), k.one()}).solve(b);\n    if (!sol.consistent)\
    \ return std::nullopt;\n    return sol.particular;\n}\n\ntemplate<class F>\nclass\
    \ ExtensionBasis {\npublic:\n    using E = std::vector<F>;\n    using Matrix =\
    \ std::vector<E>;\nprivate:\n    Matrix columns_;\n    LinearConsistencyPlan<F>\
    \ plan_;\n    static Matrix transpose(const Matrix& a) {\n        Matrix b(a.size(),\
    \ E(a.size(), F(0)));\n        for (std::size_t j = 0; j < a.size(); ++j) {\n\
    \            if (a[j].size() != a.size()) throw std::invalid_argument(\"basis\
    \ shape\");\n            for (std::size_t i = 0; i < a.size(); ++i) b[i][j] =\
    \ a[j][i];\n        }\n        return b;\n    }\npublic:\n    explicit ExtensionBasis(Matrix\
    \ columns)\n        : columns_(std::move(columns)), plan_(columns_.size(), transpose(columns_))\
    \ {\n        if (columns_.empty() || plan_.rank() != columns_.size())\n      \
    \      throw std::invalid_argument(\"not a basis\");\n    }\n    const Matrix&\
    \ vectors() const { return columns_; }\n    E coordinates(const E& x) const {\
    \ return plan_.solve(x).particular; }\n    E expand(const E& v) const {\n    \
    \    if (v.size() != columns_.size()) throw std::invalid_argument(\"basis length\"\
    );\n        E x(v.size(), F(0));\n        for (std::size_t j = 0; j < v.size();\
    \ ++j)\n            for (std::size_t i = 0; i < v.size(); ++i) x[i] = x[i] + columns_[j][i]\
    \ * v[j];\n        return x;\n    }\n    // Dual vectors solve Tr(b_i * x) = delta_ij.\n\
    \    std::optional<ExtensionBasis> dual(const AlgebraicExtension<F>& k) const\
    \ {\n        const auto n = columns_.size();\n        if (k.degree() != n) throw\
    \ std::invalid_argument(\"basis degree\");\n        Matrix a(n, k.zero());\n \
    \       E tr = k.zero();\n        for (std::size_t j = 0; j < n; ++j) tr[j] =\
    \ k.trace(k.basis(j));\n        for (std::size_t i = 0; i < n; ++i) {\n      \
    \      const auto m = k.multiplication_matrix(columns_[i]);\n            for (std::size_t\
    \ j = 0; j < n; ++j)\n                for (std::size_t h = 0; h < n; ++h) a[i][j]\
    \ = a[i][j] + tr[h] * m[h][j];\n        }\n        LinearConsistencyPlan<F> pairing(n,\
    \ std::move(a));\n        if (pairing.rank() != n) return std::nullopt;\n    \
    \    Matrix d;\n        for (std::size_t i = 0; i < n; ++i) d.push_back(pairing.solve(k.basis(i)).particular);\n\
    \        return ExtensionBasis(std::move(d));\n    }\n};\n\ntemplate<class F>\n\
    bool is_normal(const PolynomialFiniteField<F>& k, const std::vector<F>& x) {\n\
    \    auto orbit = k.conjugates(x);\n    return orbit.size() == k.degree() && LinearConsistencyPlan<F>(k.degree(),\
    \ orbit).rank() == k.degree();\n}\n\ntemplate<class F>\nExtensionBasis<F> normal_basis(const\
    \ PolynomialFiniteField<F>& k, std::uint64_t seed = 42) {\n    std::mt19937_64\
    \ gen(seed);\n    for (;;) {\n        auto x = k.random(gen);\n        if (is_normal(k,\
    \ x)) return ExtensionBasis<F>(k.conjugates(x));\n    }\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/FieldExtension.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/FieldExtension.hpp.html\n#include\
    \ \"FiniteExtensionField.hpp\"\n#include \"QuadraticExtensionRoots.hpp\"\n#include\
    \ \"BinaryExtensionField.hpp\"\n#include \"FiniteExtensionTransforms.hpp\"\n#include\
    \ \"PolynomialExtensionMap.hpp\"\n#include \"ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\nnamespace field_extension_detail {\nusing U = std::uint64_t;\n\ntemplate<class\
    \ F, class T>\nstruct ScalarModel {\n    using Element = T;\n    static constexpr\
    \ U characteristic() { return F::modulus(); }\n    static T zero() { return T(F(0));\
    \ }\n    static T one() { return T(F(1)); }\n    static T constant(F a) { return\
    \ T(a); }\n    static T add(T x, T y) { return x + y; }\n    static T sub(T x,\
    \ T y) { return x - y; }\n    static T neg(T x) { return -x; }\n    static T mul(T\
    \ x, T y) { return x * y; }\n    static T pow(T x, U e) { return x.pow(e); }\n\
    \    static std::optional<T> try_inverse(T x) {\n        if (x == zero()) return\
    \ std::nullopt;\n        return one() / x;\n    }\n};\n\ntemplate<class F>\nstruct\
    \ PrimeModel : ScalarModel<F,F> {\n    static constexpr U degree() { return 1;\
    \ }\n    static F from_index(U i) { return F(i); }\n    static U index(F x) {\
    \ return x.value(); }\n};\n\ntemplate<class F, std::int64_t D>\nstruct QuadraticModel\
    \ : ScalarModel<F,QuadraticExtension<F,D>> {\n    using Q = QuadraticExtension<F,D>;\n\
    \    QuadraticModel() {\n        if (F::modulus() == 2 || !is_prime_64(F::modulus())\
    \ ||\n            F(D).pow((F::modulus() - 1) / 2) != F(-1))\n            throw\
    \ std::invalid_argument(\"not a quadratic field\");\n    }\n    static constexpr\
    \ U degree() { return 2; }\n    static Q generator() { return Q::generator();\
    \ }\n    static Q from_index(U i) { return Q(F(i % F::modulus()), F(i / F::modulus()));\
    \ }\n    static U index(Q x) { return x.a.value() + U(x.b.value()) * F::modulus();\
    \ }\n};\n\ntemplate<class F>\nstruct PolynomialModel : PolynomialExtensionField<F>\
    \ {\n    using K = PolynomialExtensionField<F>;\n    using E = typename K::Element;\n\
    \    explicit PolynomialModel(K f) : K(std::move(f)) {}\n    static U characteristic()\
    \ { return F::modulus(); }\n    E from_index(U i) const {\n        auto x = this->zero();\n\
    \        for (auto& a : x) { a = F(i % characteristic()); i /= characteristic();\
    \ }\n        return x;\n    }\n    U index(const E& x) const {\n        if (x.size()\
    \ != this->degree()) throw std::invalid_argument(\"element length\");\n      \
    \  U r = 0;\n        for (auto i = x.size(); i; --i) r = r * characteristic()\
    \ + x[i-1].value();\n        return r;\n    }\n};\n\nstruct BinaryModel : BinaryExtensionField\
    \ {\n    using Element = U;\n    using BinaryExtensionField::BinaryExtensionField;\n\
    \    static constexpr U characteristic() { return 2; }\n    static constexpr U\
    \ zero() { return 0; }\n    static constexpr U one() { return 1; }\n    static\
    \ constexpr U constant(U n) { return n & 1; }\n    U index(U x) const { return\
    \ add(x, 0); }\n    U from_index(U i) const { return index(i); }\n    U sub(U\
    \ x, U y) const { return add(x, y); }\n    U neg(U x) const { return index(x);\
    \ }\n    U mul(U x, U y) const { return multiply(x, y); }\n    U pow(U x, U n)\
    \ const { return power(x, n); }\n    std::optional<U> try_inverse(U x) const {\n\
    \        if (!x) return std::nullopt;\n        return BinaryExtensionField::inverse(x);\n\
    \    }\n};\n} // namespace field_extension_detail\n\ntemplate<class F>\nauto prime_field()\
    \ {\n    return FiniteExtensionField(field_extension_detail::PrimeModel<F>{});\n\
    }\n\ntemplate<class F, std::int64_t D>\nauto quadratic_field() {\n    return FiniteExtensionField(field_extension_detail::QuadraticModel<F,D>{});\n\
    }\n\ninline auto binary_field(unsigned degree, std::uint64_t lower) {\n    return\
    \ FiniteExtensionField(field_extension_detail::BinaryModel(degree, lower));\n\
    }\n\ntemplate<class F>\nusing PolynomialFiniteField = FiniteExtensionField<field_extension_detail::PolynomialModel<F>>;\n\
    \ntemplate<class F>\nPolynomialFiniteField<F> finite_field(std::vector<F> modulus)\
    \ {\n    auto k = try_make_prime_field_extension<F>(std::move(modulus));\n   \
    \ if (!k) throw std::invalid_argument(\"reducible or constant field modulus\"\
    );\n    return PolynomialFiniteField<F>(field_extension_detail::PolynomialModel<F>(std::move(*k)));\n\
    }\n\n// Uniform monic trials, irreducibility checked before returning.\ntemplate<class\
    \ F>\nPolynomialFiniteField<F> finite_field_of_degree(std::size_t n, std::uint64_t\
    \ seed = 42) {\n    if (!n) throw std::invalid_argument(\"zero degree\");\n  \
    \  __uint128_t q = 1;\n    for (std::size_t i = 0; i < n; ++i) {\n        q *=\
    \ F::modulus();\n        if (q > (__uint128_t(1) << 64)) throw std::overflow_error(\"\
    field cardinality exceeds 2^64\");\n    }\n    std::mt19937_64 gen(seed);\n  \
    \  std::uniform_int_distribution<std::uint64_t> draw(0, F::modulus() - 1);\n \
    \   std::vector<F> f(n + 1, F(1));\n    for (;;) {\n        for (std::size_t i\
    \ = 0; i < n; ++i) f[i] = F(draw(gen));\n        if (auto k = try_make_prime_field_extension<F>(f))\n\
    \            return PolynomialFiniteField<F>(field_extension_detail::PolynomialModel<F>(std::move(*k)));\n\
    \    }\n}\n\ntemplate<class F>\nstd::optional<PolynomialExtensionMap<F>> field_embedding(\n\
    \        const PolynomialFiniteField<F>& source, const PolynomialFiniteField<F>&\
    \ target,\n        std::uint64_t seed = 42) {\n    if (target.degree() % source.degree())\
    \ return std::nullopt;\n    typename PolynomialFiniteField<F>::Poly f;\n    for\
    \ (const auto& a : source.modulus()) f.push_back(target.constant(a));\n    auto\
    \ roots = target.polynomial_roots(std::move(f), seed);\n    return PolynomialExtensionMap<F>(source,\
    \ target, roots.at(0));\n}\n\n// Solve sum c[i] * X^(p^i) = b as a prime-field\
    \ linear system.\n// Cache the returned plan for multiple b, or ask for its entire\
    \ kernel.\ntemplate<class F>\nLinearConsistencyPlan<F> linearized_plan(\n    \
    \    const PolynomialFiniteField<F>& k, const std::vector<std::vector<F>>& c)\
    \ {\n    const auto n = k.degree();\n    std::vector<std::vector<F>> a(n, k.zero());\n\
    \    for (std::size_t j = 0; j < n; ++j) {\n        auto v = k.zero(), y = k.zero();\n\
    \        v[j] = F(1);\n        for (const auto& t : c) {\n            y = k.add(y,\
    \ k.mul(t, v));\n            v = k.frobenius(v);\n        }\n        for (std::size_t\
    \ i = 0; i < n; ++i) a[i][j] = y[i];\n    }\n    return LinearConsistencyPlan<F>(n,\
    \ std::move(a));\n}\n\ntemplate<class F>\nstd::optional<std::vector<F>> artin_schreier(\n\
    \        const PolynomialFiniteField<F>& k, const std::vector<F>& b) {\n    auto\
    \ sol = linearized_plan<F>(k, {k.neg(k.one()), k.one()}).solve(b);\n    if (!sol.consistent)\
    \ return std::nullopt;\n    return sol.particular;\n}\n\ntemplate<class F>\nclass\
    \ ExtensionBasis {\npublic:\n    using E = std::vector<F>;\n    using Matrix =\
    \ std::vector<E>;\nprivate:\n    Matrix columns_;\n    LinearConsistencyPlan<F>\
    \ plan_;\n    static Matrix transpose(const Matrix& a) {\n        Matrix b(a.size(),\
    \ E(a.size(), F(0)));\n        for (std::size_t j = 0; j < a.size(); ++j) {\n\
    \            if (a[j].size() != a.size()) throw std::invalid_argument(\"basis\
    \ shape\");\n            for (std::size_t i = 0; i < a.size(); ++i) b[i][j] =\
    \ a[j][i];\n        }\n        return b;\n    }\npublic:\n    explicit ExtensionBasis(Matrix\
    \ columns)\n        : columns_(std::move(columns)), plan_(columns_.size(), transpose(columns_))\
    \ {\n        if (columns_.empty() || plan_.rank() != columns_.size())\n      \
    \      throw std::invalid_argument(\"not a basis\");\n    }\n    const Matrix&\
    \ vectors() const { return columns_; }\n    E coordinates(const E& x) const {\
    \ return plan_.solve(x).particular; }\n    E expand(const E& v) const {\n    \
    \    if (v.size() != columns_.size()) throw std::invalid_argument(\"basis length\"\
    );\n        E x(v.size(), F(0));\n        for (std::size_t j = 0; j < v.size();\
    \ ++j)\n            for (std::size_t i = 0; i < v.size(); ++i) x[i] = x[i] + columns_[j][i]\
    \ * v[j];\n        return x;\n    }\n    // Dual vectors solve Tr(b_i * x) = delta_ij.\n\
    \    std::optional<ExtensionBasis> dual(const AlgebraicExtension<F>& k) const\
    \ {\n        const auto n = columns_.size();\n        if (k.degree() != n) throw\
    \ std::invalid_argument(\"basis degree\");\n        Matrix a(n, k.zero());\n \
    \       E tr = k.zero();\n        for (std::size_t j = 0; j < n; ++j) tr[j] =\
    \ k.trace(k.basis(j));\n        for (std::size_t i = 0; i < n; ++i) {\n      \
    \      const auto m = k.multiplication_matrix(columns_[i]);\n            for (std::size_t\
    \ j = 0; j < n; ++j)\n                for (std::size_t h = 0; h < n; ++h) a[i][j]\
    \ = a[i][j] + tr[h] * m[h][j];\n        }\n        LinearConsistencyPlan<F> pairing(n,\
    \ std::move(a));\n        if (pairing.rank() != n) return std::nullopt;\n    \
    \    Matrix d;\n        for (std::size_t i = 0; i < n; ++i) d.push_back(pairing.solve(k.basis(i)).particular);\n\
    \        return ExtensionBasis(std::move(d));\n    }\n};\n\ntemplate<class F>\n\
    bool is_normal(const PolynomialFiniteField<F>& k, const std::vector<F>& x) {\n\
    \    auto orbit = k.conjugates(x);\n    return orbit.size() == k.degree() && LinearConsistencyPlan<F>(k.degree(),\
    \ orbit).rank() == k.degree();\n}\n\ntemplate<class F>\nExtensionBasis<F> normal_basis(const\
    \ PolynomialFiniteField<F>& k, std::uint64_t seed = 42) {\n    std::mt19937_64\
    \ gen(seed);\n    for (;;) {\n        auto x = k.random(gen);\n        if (is_normal(k,\
    \ x)) return ExtensionBasis<F>(k.conjugates(x));\n    }\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/FiniteExtensionField.hpp
  - daily/math/AlgebraicExtension.hpp
  - daily/math/PolynomialExtensionField.hpp
  - daily/math/Factor64.hpp
  - daily/math/QuadraticExtensionRoots.hpp
  - daily/math/QuadraticExtension.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/PrimeFieldIrreducibility.hpp
  - daily/math/IntegerKthRoot.hpp
  - daily/math/Rational64.hpp
  - daily/math/BinaryExtensionField.hpp
  - daily/math/FiniteExtensionTransforms.hpp
  - daily/linear-algebra/MatrixKrylov.hpp
  - daily/math/PolynomialExtensionMap.hpp
  - daily/linear-algebra/LinearConsistencyPlan.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: daily/math/FieldExtension.hpp
  requiredBy:
  - tests/unified_field_extension.cpp
  timestamp: '2026-12-22 11:10:06+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/FieldExtension.hpp
layout: document
title: "\u4F53\u62E1\u5927\u306E\u7D71\u4E00 API\u30FB\u5E73\u65B9\u6839\u30FBk \u4E57\
  \u6839\u30FB\u4EE3\u6570\u62E1\u5927\u3068\u6709\u9650\u4F53"
---

<!-- eez:problem-statement -->

## 問題

基礎体と追加する根・多項式が与えられる。対応する拡大や商環で四則演算を行い、指定した有限体では平方根・$k$ 乗根を求める。例えば有理数に $\sqrt[3]{2}$ を加えた体で正確に計算できる。C++20 の `#include "daily/math/FieldExtension.hpp"` と `eez::daily` で利用できる。有限体部分には GCC・Clang の 128 ビット整数が必要。

| 指定する入力・演算 | 最初に書くコード | 元の型 |
|---|---|---|
| 既約性を仮定せず $T^k=a$ を追加 | `auto A = AlgebraicExtension<F>::radical(k,a);` | `vector<F>` |
| 実行時のモニック多項式 $f$ で割る | `AlgebraicExtension<F> A(f);` | `vector<F>` |
| 定数の根を追加し四則演算子を使う | `using T = RadicalExtension<F,3,2>;` | `T`、$T^3=2$ の基底で保存 |
| 二次拡大 $a+b\sqrt D$ を高速に扱う | `using Q = QuadraticExtension<F,D>;` | `Q` |
| 素体で根や位数を求める | `auto K = prime_field<F>();` | `F` |
| 二次拡大体の中で根を探す | `auto K = quadratic_field<F,D>();` | `Q` |
| 既約多項式を指定した有限体 | `auto K = finite_field<F>({-3,0,1});` | `vector<F>`。例は `F=ModInt<7>` |
| 次数だけ指定して既約多項式を自動生成 | `auto K = finite_field_of_degree<F>(n);` | `vector<F>` |
| $\mathbb F_{2^n}$ のビット演算 | `auto K = binary_field(8,0x1b);` | `uint64_t`。最高次の 1 は省略 |

## 制約（適用条件）

上の 3 行は有理数体や既存の拡大体など、正確な四則演算・等値判定・0 と 1 の構築ができる体を係数に取る。有限体のファクトリで使う `F` は `ModInt<P>` などの静的な素体型。多項式の係数はすべて定数項から昇順。

## 使用例

~~~cpp
#include "daily/math/FieldExtension.hpp"
#include "daily/math/Rational64.hpp"
#include <cassert>
using namespace eez::daily;

int main() {
    using F = ModInt<998244353>;
    using Q = QuadraticExtension<F, 3>;
    auto K = quadratic_field<F, 3>();
    Q r = sqrt_ext<3>(F(5));
    assert(r.square() == Q(5));
    assert(sqrt(Q(3, 2).square()).value().square() == Q(3, 2).square());
    // X=12=2^2*3. Each occurrence contributes its fixed square root.
    auto a = sqrt_ext<3>(F(2)), b = sqrt_ext<3>(F(3));
    assert((a*a*b) * b == Q(6));
    assert(K.positive_power_sum(Q(1), 100) == Q(100));

    auto L = finite_field<ModInt<7>>({-3, 0, 1});
    auto x = L.add(L.one(), L.generator());
    auto roots = L.kth_roots(L.pow(x, 12), 12).value();
    assert(roots.count == 12);
    for (auto y : L.list_roots(roots, 12)) assert(L.pow(y,12) == L.pow(x,12));
    auto B = normal_basis(L);
    assert(B.expand(B.coordinates(x)) == x);

    using R = Rational64;
    assert(rational_kth_root(R(-8,27), 3) == R(-2,3));
    using C = RadicalExtension<R, 3, 2>;
    auto t = C::generator();
    assert((1+t) * (1-t+t*t) == 3);
    auto A = AlgebraicExtension<R>::radical(3, R(2,5));
    assert(A.pow(A.generator(), 3) == A.constant(R(2,5)));
    auto H = binary_field(8, 0x1b);
    assert(H.square(H.sqrt(37).value()) == 37);
}
~~~

## API

### 平方根と k 乗根

`sqrt_ext` は基礎体から二次拡大体に根を持ち上げる。`K.kth_root` は指定した体の中で根を探す。存在しない場合も記号として計算を続けたいときは `radical(k,a)` の `generator()` を使う。$T^k-a$ が可約なら追加後は零因子を持つ商環になる。

| API | 戻り値と条件 |
|---|---|
| `sqrt_ext<D>(x)` | 奇素数の素体の元 `x` を受け取り、`QuadraticExtension<F,D>` の平方根を必ず 1 個返す。`D` は非平方元に限る |
| `rational_kth_root(x,k)` | `Rational64` の分子・分母を整数演算で判定。負数の奇数乗根にも対応し、有理数で表せなければ `nullopt` |
| `prime_scalar_sqrt(x)` | 素体内の平方根 1 個、なければ `nullopt` |
| `sqrt(z)` / `quadratic_sqrt(z)` | `z=a+b√D` 自身の平方根を `optional<Q>` で返す。素体・有理数体・それらの二次拡大を重ねた塔に対応 |
| `try_sqrt_extension<F,D>(x,fn)` | `fn(F) -> optional<F>` を指定して係数を持ち上げる。標数は 2 以外、`D != 0` |
| `quadratic_sqrt(z,fn)` | 同じ条件で任意の係数体上の二次拡大に対応 |
| `K.is_square(x)` / `K.quadratic_character(x)` | 平方判定と指標。0 は指標 0、標数 2 の非零元はすべて 1 |
| `K.sqrt(x)` | 標数 2 は逆 Frobenius、奇標数は Tonelli–Shanks。`optional<E>` |
| `K.is_kth_power(x,k)` / `K.root_count(x,k)` | 存在判定と個数。`k` は正の 64 ビット符号なし整数 |
| `K.kth_root(x,k)` | $y^k=x$ となる `y` を 1 個返す。解なしは `nullopt` |
| `K.kth_roots(x,k)` | `optional<RootSet>`。全解を `first * ratio^i`、`0 <= i < count` で保持。0 の根は 0 だけ |
| `K.root_at(roots,i)` | 0 始まりの i 番目。数値の昇順は保証しない |
| `K.list_roots(roots,limit)` | 全解を列挙する。個数が上限を超えると `length_error` |
| `K.root_of_unity(n)` | 位数がちょうど n の元。n は乗法群の位数の正の約数 |
| `K.polynomial_roots(f)` | 体内にある相異なる根をすべて返す。係数も拡大体の元。零多項式は `invalid_argument` |
| `K.solve_quadratic(a,b,c)` | $aX^2+bX+c=0$ の相異なる根。標数 2、一次式、重根にも対応 |
| `K.polynomial_from_roots(v)` | 指定した根を重複込みで持つモニック多項式 |

**XOR 畳み込みの注意点**　積 $X=d^2u$（$u$ は平方因子を持たない）から $du$ を求めるとき、各素数について一度だけ `r[j] = sqrt_ext<3>(F(p[j]))` を決める（`F=ModInt<998244353>`）。各出現ごとに `r[j]` を掛け、出現回数が奇数の素数には最後に同じ `r[j]` をもう 1 回掛ける。合成数ごとに独立に平方根を選ぶと符号が一致しないことがある。FWT 後の $x+\cdots+x^n$ は `K.positive_power_sum(x,n)` で計算できる。

### 共通の算術

`A` と `K` のどちらにも使える。`E` は各コンテキストの要素型。異なる法・基底の元は同じ型でも混ぜない。

| API | 内容 |
|---|---|
| `degree()` / `zero()` / `one()` / `constant(a)` | 次数、0、1、基礎体からの埋め込み。二元体では定数の下位 1 ビット |
| `add(x,y)` / `sub(x,y)` / `neg(x)` | 加算、減算、符号反転 |
| `mul(x,y)` / `square(x)` | 乗算、二乗 |
| `try_inverse(x)` / `inverse(x)` / `divide(x,y)` | 逆元がなければ順に `nullopt`、例外、例外 |
| `batch_inverse(v)` | 逆元計算 1 回で一括反転。非単元を含めば `nullopt` |
| `pow(x,n)` / `pow_signed(x,n)` | 符号なし・符号付き 64 ビット累乗。負指数では単元が必要 |
| `is_zero(x)` / `is_one(x)` | 0 と 1 の判定 |
| `powers(x,n)` | $1,x,\ldots,x^{n-1}$ を並べる |
| `pow_sum(x,n)` | $x^n$ と $\sum_{i=0}^{n-1}x^i$ の組。除算不要 |
| `geometric_sum(x,n)` / `positive_power_sum(x,n)` | $0$ 乗から $n-1$ 乗、または $1$ 乗から $n$ 乗の和。`n=0` はともに 0 |
| `horner(c,x)` | 拡大体の元を係数とする多項式を評価 |
| `context()` | 基礎となる演算オブジェクトへの定数参照 |

### 有限体の API

`K` の位数は $q=p^n\le 2^{64}$。`K.at(i)` は基底の係数を p 進数で指定する。例えば二次拡大で `at(p)` は生成元、`constant(p)` は 0 になる。

| API | 内容 |
|---|---|
| `characteristic()` / `cardinality()` / `group_order()` | $p,q,q-1$。`cardinality()` のみ 128 ビット |
| `index(x)` / `at(i)` / `random(rng)` | 元と整数の相互変換、一様乱択 |
| `multiplicative_order(x)` / `is_primitive(x)` / `primitive_element()` | 非零元の位数、乗法群生成元の判定と取得 |
| `frobenius(x,s=1)` / `inverse_frobenius(x,s=1)` | $p^s$ 乗とその逆写像 |
| `in_subfield(x,s)` | $\mathbb F_{p^s}$ に属するか。以下、部分体の次数 s は n の正の約数 |
| `conjugates(x,s=1)` / `element_degree(x)` | 部分体上の相異なる共役の列、素体上の次数 |
| `trace(x)` / `norm(x)` | 素体へのトレース、ノルム。戻り値は拡大体の型 `E` |
| `relative_trace(x,s)` / `relative_norm(x,s)` | 部分体への相対トレース、相対ノルム。共役の重複も数える |
| `minimal_polynomial(x,s=1)` | 部分体上の最小多項式。係数は `E` |
| `characteristic_polynomial(x,s=1)` | 部分体上の乗算写像の特性多項式。最小多項式の適切な冪 |

次は `finite_field` または `finite_field_of_degree` の戻り値で利用する。

| API | 内容 |
|---|---|
| `field_embedding(K,L)` | 同じ素体上で生成元の像を自動探索。次数が割り切れなければ `nullopt`。同次数なら同型 |
| `map.apply(x)` / `map.preimage_plan()` | 埋め込みと逆像の前計算。`plan.preimage(y)` で像の外なら `nullopt` |
| `linearized_plan(K,c)` | $\sum c_i X^{p^i}=b$ の左辺を線形写像として前計算。`solve(b)` で整合性と特解、`right_kernel()` で核の基底 |
| `artin_schreier(K,b)` | $X^p-X=b$ の特解または `nullopt` |
| `is_normal(K,x)` / `normal_basis(K)` | 共役が基底をなすかの判定、正規基底の生成 |
| `ExtensionBasis<F> B(columns)` | 列ベクトルを並べて任意の基底を構築。一次従属なら例外 |
| `B.vectors()` / `B.coordinates(x)` / `B.expand(v)` | 基底の取得、基底への分解、元の復元 |
| `B.dual(A)` | 同じ法の `AlgebraicExtension<F>` を指定してトレース双対基底を取得。退化すれば `nullopt` |

### 任意の係数体と商環の API

`A` の係数型を `F`、次数を n とする。`A.reduce` 以外で受け取る元の長さは n。`A.trace` などは `K` と異なり基礎体の係数型に戻す。

| API | 内容 |
|---|---|
| `A.modulus()` / `A.generator()` / `A.basis(i)` | 法、$T$ の剰余類、$T^i$ |
| `A.reduce(c)` / `A.as_base(x)` | 任意長の係数列を簡約、定数なら基礎体へ射影 |
| `A.scale(x,c)` / `A.evaluate(c,x)` | 基礎体のスカラー倍と基礎体係数多項式の評価 |
| `A.try_divide(x,y)` / `A.solve_mul(y,x)` | 前者は y が単元のときだけ除算。後者は零因子でも $yz=x$ の特解を探す |
| `A.multiplication_matrix(x)` | $v\mapsto xv$ の行列表現。行を並べた形式 |
| `A.coordinates(cols,x)` / `A.power_coordinates(a,x)` | 指定列の線形結合、または $1,a,\ldots,a^{n-1}$ で表現。不能なら `nullopt` |
| `A.trace(x)` / `A.norm(x)` / `A.trace_pair(x,y)` | 乗算行列のトレース、行列式、積のトレース |
| `A.minimal_polynomial(x)` / `A.characteristic_polynomial(x)` | べき列の最初の従属関係と、乗算行列の特性多項式。可約な法にも対応 |
| `A.generates(x)` / `A.is_embedding_image(S,y)` | 代数全体の生成判定、S の生成元を y に送る準同型が単射か |
| `RadicalExtension<F,N,D>` | `generator()`、`c[i]`、`coefficients()`、`context()`、四則・複合代入、`square`、`pow`、`try_inverse`、`trace`、`norm`、最小・特性多項式。整数 D は符号付き 64 ビット |

二次拡大を重ねる場合や有理数を使う場合は基礎体の演算自体が正確であることが必要。`Rational64` の分子・分母が表現範囲を超えれば例外となる。

## アルゴリズムと計算量

- 次数 n の商環の積・逆元・乗算行列は基礎体演算で $O(n^2)$。最小・特性多項式は巡回部分空間を順に足し、各ブロックの最初の従属関係を掛け合わせる。時間 $O(n^3)$、空間 $O(n^2)$。標数で割らない。基底変換は前計算 $O(n^3)$、1 回 $O(n^2)$。
- 以下は拡大体演算を 1 とする。べき和は $O(\log n)$、一括逆元は要素数に線形。$k$ 乗根の判定・個数は $O(\log q)$ 回の乗算と整数 gcd。全解の保持は定数個の元で済み、i 番目の取得は $O(\log(i+1))$、列挙は出力数に線形。
- $d=\gcd(k,q-1)$、$m=(q-1)/d$ とする。非零解の存在条件は $x^m=1$。存在すれば $y^d=x^{(k/d)^{-1}\bmod m}$ に帰着し、d の素因数を順に外す。各段階で $b^m=1$ なら任意の $\ell$ 乗根 z は $z^{m\ell}=1$ を満たす。よって途中で選ぶ根に依存せず、次は m を $m\ell$ に更新できる。
- 平方根には Tonelli–Shanks、奇素数乗根には必要な場合に Adleman–Manders–Miller 法を使う。素因数分解と乱択による 1 の根の探索を除き、素因数 $\ell$ 1 個あたり $O((\log q+\ell)\log q)$ 回以内の体演算。大きな $\ell$ が群位数と重複する場合の線形探索は重い。`factorize_64` による整数の素因数分解時間は別途必要。
- 次数 h の非零多項式は $\gcd(f,X^q-X)$ で重複を除き、Cantor–Zassenhaus 法で分割する。標数 2 では絶対トレースを使う。素朴な多項式積による期待 $O(h^2\log q)$ 回の体演算。乱択を使う関数には再現用の seed を指定できる（既定 42）。
- $q>2^{64}$ の場合も `AlgebraicExtension` の算術や [FiniteExtensionTransforms](https://28q.github.io/eezCPLibrary/daily/math/FiniteExtensionTransforms.hpp.html) の Frobenius・トレースなどは使える。`FiniteExtensionField<Model>` に独自の体を渡す場合は `Element`、`degree`、`characteristic`、四則用の `zero/one/add/sub/neg/mul/pow/try_inverse`、元と整数の全単射 `index/from_index` を実装する。体の公理と位数の整合性は利用側の前提。
