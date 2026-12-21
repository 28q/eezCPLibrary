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
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':warning:'
    path: daily/math/FiniteExtensionTransforms.hpp
    title: "\u6709\u9650\u4F53\u62E1\u5927\u306E\u5171\u5F79\u30FB\u30C8\u30EC\u30FC\
      \u30B9\u30FB\u30CE\u30EB\u30E0\u30FB\u6700\u5C0F\u591A\u9805\u5F0F"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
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
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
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
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/PolynomialExtensionMap.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionMap.hpp.html\n\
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
    \ }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/PrimeFieldIrreducibility.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/PrimeFieldIrreducibility.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 2 \"daily/math/QuadraticExtension.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtension.hpp.html\n\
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
    \ *this = *this/y; }\n};\n}  // namespace eez::daily\n#line 6 \"tests/field_extensions_interop.cpp\"\
    \n#include <cassert>\n#line 8 \"tests/field_extensions_interop.cpp\"\n\nint main()\
    \ {\n    using F = eez::daily::ModInt<7>;\n    using Q = eez::daily::QuadraticExtension<F,\
    \ 3>;\n    using E = std::vector<F>;\n    const auto a = eez::daily::try_make_prime_field_extension<F>({-3,\
    \ 0, 1});\n    const auto b = eez::daily::try_make_prime_field_extension<F>({-2,\
    \ -2, 1});\n    assert(a && b);\n    eez::daily::FiniteExtensionTransforms tr_a(*a),\
    \ tr_b(*b);\n    const eez::daily::PolynomialExtensionMap xy(*a, *b, b->sub(b->generator(),\
    \ b->one()));\n    const auto inverse = xy.preimage_plan();\n    assert(inverse.is_injective()\
    \ && inverse.is_surjective() && inverse.rank() == 2);\n    for (int x = 0; x <\
    \ 7; ++x) for (int y = 0; y < 7; ++y) {\n        const Q z(x, y), conjugate =\
    \ z.conjugate();\n        const E e{x, y};\n        const auto image = xy.apply(e);\n\
    \        assert(inverse.preimage(image) == e);\n        assert(tr_a.frobenius(e)\
    \ == E({conjugate.a, conjugate.b}));\n        assert(tr_b.frobenius(image) ==\
    \ xy.apply(tr_a.frobenius(e)));\n        assert(tr_a.trace(e) == z.trace() &&\
    \ tr_b.trace(image) == z.trace());\n        assert(tr_a.norm(e) == z.norm() &&\
    \ tr_b.norm(image) == z.norm());\n        assert(tr_b.minimal_polynomial(image)\
    \ == tr_a.minimal_polynomial(e));\n        assert(a->try_inverse(e).has_value()\
    \ == z.try_inverse().has_value());\n        if (const auto q = z.try_inverse())\
    \ assert(a->try_inverse(e) == E({q->a, q->b}));\n    }\n}\n"
  code: "#include \"../daily/math/FiniteExtensionTransforms.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include \"../daily/math/PolynomialExtensionMap.hpp\"\n#include \"../daily/math/PrimeFieldIrreducibility.hpp\"\
    \n#include \"../daily/math/QuadraticExtension.hpp\"\n#include <cassert>\n#include\
    \ <vector>\n\nint main() {\n    using F = eez::daily::ModInt<7>;\n    using Q\
    \ = eez::daily::QuadraticExtension<F, 3>;\n    using E = std::vector<F>;\n   \
    \ const auto a = eez::daily::try_make_prime_field_extension<F>({-3, 0, 1});\n\
    \    const auto b = eez::daily::try_make_prime_field_extension<F>({-2, -2, 1});\n\
    \    assert(a && b);\n    eez::daily::FiniteExtensionTransforms tr_a(*a), tr_b(*b);\n\
    \    const eez::daily::PolynomialExtensionMap xy(*a, *b, b->sub(b->generator(),\
    \ b->one()));\n    const auto inverse = xy.preimage_plan();\n    assert(inverse.is_injective()\
    \ && inverse.is_surjective() && inverse.rank() == 2);\n    for (int x = 0; x <\
    \ 7; ++x) for (int y = 0; y < 7; ++y) {\n        const Q z(x, y), conjugate =\
    \ z.conjugate();\n        const E e{x, y};\n        const auto image = xy.apply(e);\n\
    \        assert(inverse.preimage(image) == e);\n        assert(tr_a.frobenius(e)\
    \ == E({conjugate.a, conjugate.b}));\n        assert(tr_b.frobenius(image) ==\
    \ xy.apply(tr_a.frobenius(e)));\n        assert(tr_a.trace(e) == z.trace() &&\
    \ tr_b.trace(image) == z.trace());\n        assert(tr_a.norm(e) == z.norm() &&\
    \ tr_b.norm(image) == z.norm());\n        assert(tr_b.minimal_polynomial(image)\
    \ == tr_a.minimal_polynomial(e));\n        assert(a->try_inverse(e).has_value()\
    \ == z.try_inverse().has_value());\n        if (const auto q = z.try_inverse())\
    \ assert(a->try_inverse(e) == E({q->a, q->b}));\n    }\n}\n"
  dependsOn:
  - daily/math/FiniteExtensionTransforms.hpp
  - daily/math/PolynomialExtensionField.hpp
  - daily/linear-algebra/MatrixKrylov.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/PolynomialExtensionMap.hpp
  - daily/linear-algebra/LinearConsistencyPlan.hpp
  - daily/math/PrimeFieldIrreducibility.hpp
  - daily/math/QuadraticExtension.hpp
  isVerificationFile: false
  path: tests/field_extensions_interop.cpp
  requiredBy: []
  timestamp: '2026-12-22 03:23:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/field_extensions_interop.cpp
layout: document
redirect_from:
- /library/tests/field_extensions_interop.cpp
- /library/tests/field_extensions_interop.cpp.html
title: tests/field_extensions_interop.cpp
---
