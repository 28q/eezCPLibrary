---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/MatrixKrylov.hpp
    title: "\u7DDA\u5F62\u5199\u50CF\u306EKrylov\u5217\u3068\u30D9\u30AF\u30C8\u30EB\
      \u7D2F\u4E57"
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
    path: tests/field_extensions_interop.cpp
    title: tests/field_extensions_interop.cpp
  - icon: ':warning:'
    path: tests/finite_extension_transforms.cpp
    title: tests/finite_extension_transforms.cpp
  - icon: ':warning:'
    path: tests/unified_field_extension.cpp
    title: tests/unified_field_extension.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/FiniteExtensionTransforms.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/FiniteExtensionTransforms.hpp
  bundledCode: "#line 2 \"daily/math/FiniteExtensionTransforms.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/FiniteExtensionTransforms.hpp.html\n\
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
    \ 2 \"daily/linear-algebra/MatrixKrylov.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/MatrixKrylov.hpp.html\n\
    #line 5 \"daily/linear-algebra/MatrixKrylov.hpp\"\n#include <limits>\n#include\
    \ <span>\n#line 10 \"daily/linear-algebra/MatrixKrylov.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass MatrixKrylov {\n    T zero_,one_;\n    std::size_t\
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
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/FiniteExtensionTransforms.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/FiniteExtensionTransforms.hpp.html\n\
    #include \"PolynomialExtensionField.hpp\"\n#include \"../linear-algebra/MatrixKrylov.hpp\"\
    \n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// F is the\
    \ prime field of characteristic p; K's modulus must be irreducible.\ntemplate<class\
    \ F>\nclass FiniteExtensionTransforms {\npublic:\n    using Field = PolynomialExtensionField<F>;\n\
    \    using Element = typename Field::Element;\n\nprivate:\n    Field k_;\n   \
    \ std::vector<Element> columns_;  // coordinates of (X^i)^p\n    Element traces_;\
    \               // Tr(X^i)\n\n    void check(const Element& a) const {\n     \
    \   if (a.size() != k_.degree()) throw std::invalid_argument(\"extension element\
    \ length\");\n    }\n    void subfield(std::size_t s) const {\n        if (!s\
    \ || k_.degree() % s) throw std::invalid_argument(\"subfield degree must divide\
    \ extension degree\");\n    }\n    Element step(const Element& a) const {\n  \
    \      auto b = k_.zero();\n        for (std::size_t j = 0; j < a.size(); ++j)\n\
    \            if (!(a[j] == F(0)))\n                for (std::size_t i = 0; i <\
    \ b.size(); ++i) b[i] = b[i] + a[j] * columns_[j][i];\n        return b;\n   \
    \ }\n    Element relative(const Element& a, std::size_t s, bool product) const\
    \ {\n        check(a); subfield(s);\n        auto b = a, r = a;\n        for (std::size_t\
    \ i = 1; i < k_.degree() / s; ++i) {\n            for (std::size_t j = 0; j <\
    \ s; ++j) b = step(b);\n            r = product ? k_.mul(r, b) : k_.add(r, b);\n\
    \        }\n        return r;\n    }\n\npublic:\n    explicit FiniteExtensionTransforms(Field\
    \ k, std::uint64_t p = F::modulus())\n        : k_(std::move(k)), traces_(k_.zero())\
    \ {\n        if (p < 2 || !(F(p) == F(0))) throw std::invalid_argument(\"incompatible\
    \ characteristic\");\n        if constexpr (requires { F::modulus(); }) {\n  \
    \          if (p != F::modulus()) throw std::invalid_argument(\"base modulus mismatch\"\
    );\n        }\n        const auto d = k_.degree();\n        columns_.reserve(d);\n\
    \        columns_.push_back(k_.one());\n        if (d > 1) {\n            const\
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
    \ eez::daily\n"
  dependsOn:
  - daily/math/PolynomialExtensionField.hpp
  - daily/linear-algebra/MatrixKrylov.hpp
  isVerificationFile: false
  path: daily/math/FiniteExtensionTransforms.hpp
  requiredBy:
  - tests/field_extensions_interop.cpp
  - tests/finite_extension_transforms.cpp
  - tests/unified_field_extension.cpp
  - daily/math/FieldExtension.hpp
  timestamp: '2026-12-22 03:23:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/FiniteExtensionTransforms.hpp
layout: document
title: "\u6709\u9650\u4F53\u62E1\u5927\u306E\u5171\u5F79\u30FB\u30C8\u30EC\u30FC\u30B9\
  \u30FB\u30CE\u30EB\u30E0\u30FB\u6700\u5C0F\u591A\u9805\u5F0F"
---

## 問題

素数 \(p\)、次数 \(d\) のモニックな既約多項式 \(m\in\mathbb F_p[X]\)、および \(K=\mathbb F_p[X]/(m)\) の元 \(a\) が与えられる。
\(a\) の共役と最小多項式、部分体へのトレース・ノルムを求める。

## API

`FiniteExtensionTransforms<F> op(k)` は [PolynomialExtensionField](PolynomialExtensionField.hpp.html) の座標系と法をコピーする。
元は低次から並べた長さ \(d\) の係数列。以下で \(s\) は \(d\) の正の約数で、部分体 \(L=\mathbb F_{p^s}\) を指定する。

| 関数 | 戻り値 |
|---|---|
| `op.frobenius(a, j = 1)` | \(a^{p^j}\)。\(j\) は符号なし64ビット。 |
| `op.conjugates(a)` | \(a,a^p,a^{p^2},\ldots\) を最初の重複の直前まで並べた列。 |
| `op.in_subfield(a, s)` | \(a\in L\) か。 |
| `op.trace(a)`, `op.norm(a)` | \(K/\mathbb F_p\) のトレース・ノルム。戻り値は基礎体の係数型 `F`。 |
| `op.relative_trace(a, s)`, `op.relative_norm(a, s)` | \(K/L\) のトレース・ノルム。戻り値は **元の体 \(K\) の座標**。 |
| `op.minimal_polynomial(a)` | \(a\) を根とするモニックな最小多項式の係数列（定数項から）。 |

`F` は正確な素体の型で、整数から構築でき、四則演算・等値比較をもつこと。
`F::modulus()` がなければ `op(k,p)` の形で標数を渡す。
**素数性と \(m\) の既約性は呼び出し側の前提**で、構築時に証明しない。元の長さ不一致、無効な \(s\)、基礎体と矛盾すると判別できる標数には `std::invalid_argument`。

## 計算量

基礎体の演算回数。構築は \(O(d^3+d^2\log p)\)、保持領域は \(O(d^2)\)。\(p^d\) 自体を整数型に格納する必要はない。

- フロベニウスは線形写像として適用する。\(r=j\bmod d>0\) なら \(O(rd^2)\)、\(r=0\) ならコピーのみで \(O(d)\)。
- 共役列と最小多項式の計算は、ともに軌道長を \(t=[\mathbb F_p(a):\mathbb F_p]\) として \(O(td^2)\)。前者の出力・後者の作業領域は \(O(td)\)。
- 絶対トレースは \(O(d)\)。相対トレースも \(s=1\) ではこれを使う。絶対ノルム・相対演算は最悪 \(O(d^3)\)、\(s=d\) の相対演算はコピーのみ。

## 仕組み

\(\alpha=X\bmod m\) とすると、\(1,\alpha^p,(\alpha^p)^2,\ldots\) はフロベニウスの行列の列である。
絶対トレースはニュートン和で \(\operatorname{Tr}(\alpha^i)\) を前計算した線形形式。標数で割る処理はない。
相対トレース・ノルムは、\(a,a^{p^s},\ldots\) の **ちょうど \(d/s\) 項**の和・積をとる。\(a\) がより小さな部分体にあっても重複を落とさない。
最小多項式は [MatrixKrylov](../linear-algebra/MatrixKrylov.hpp.html) で \(1,a,a^2,\ldots\) の最初の一次従属関係を求める。

## 使用例

~~~cpp
#include "daily/math/FiniteExtensionTransforms.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using F = ModInt<3>;
    PolynomialExtensionField<F> k({1, 0, 1});  // u^2 = -1
    FiniteExtensionTransforms op(k);
    auto u = k.generator(), a = k.add(k.one(), u);
    assert(op.frobenius(a) == k.sub(k.one(), u));  // (1+u)^3 = 1-u
    assert(op.trace(a) == F(2) && op.norm(a) == F(2));
    assert(op.minimal_polynomial(a) == std::vector<F>({2, 1, 1}));
}
~~~
