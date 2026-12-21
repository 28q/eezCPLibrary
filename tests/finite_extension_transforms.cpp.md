---
data:
  _extendedDependsOn:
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 3 \"tests/finite_extension_transforms.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#line 6 \"tests/finite_extension_transforms.cpp\"\
    \n#include <iostream>\n#line 8 \"tests/finite_extension_transforms.cpp\"\n#include\
    \ <numeric>\n#line 11 \"tests/finite_extension_transforms.cpp\"\n\nusing namespace\
    \ eez::daily;\n\nstatic int ipow(int b, int e) { int r = 1; while (e--) r *= b;\
    \ return r; }\nstatic std::vector<int> digits(int n, int p, int d) {\n    std::vector<int>\
    \ a(d);\n    for (auto& x : a) { x=n%p; n/=p; }\n    return a;\n}\nstatic bool\
    \ irreducible(const std::vector<int>& m, int p) {\n    const int d=int(m.size())-1;\n\
    \    for (int e=1; 2*e<=d; ++e) for (int z=0; z<ipow(p,e); ++z) {\n        auto\
    \ t=digits(z,p,e); t.push_back(1);\n        auto r=m;\n        for (int i=d; i>=e;\
    \ --i) {\n            const int q=r[i];\n            for (int j=0; j<=e; ++j)\
    \ r[i-e+j]=(r[i-e+j]+q*(p-t[j]))%p;\n        }\n        if (std::all_of(r.begin(),r.end(),[](int\
    \ x){return x==0;})) return false;\n    }\n    return true;\n}\n\n// Independent\
    \ small-field oracle: packed base-p digits, successive multiplication by X.\n\
    struct Reference {\n    const std::vector<int> m;\n    int p, d;\n    int pack(const\
    \ std::vector<int>& a) const {\n        int x=0;\n        for (int i=d; i--;)\
    \ x=x*p+a[i];\n        return x;\n    }\n    int add(int a,int b) const {\n  \
    \      int z=0, place=1;\n        for(int i=0;i<d;++i,place*=p,a/=p,b/=p) z+=place*((a%p+b%p)%p);\n\
    \        return z;\n    }\n    int mul(int a,int b) const {\n        auto t=digits(a,p,d);\n\
    \        std::vector<int> r(d);\n        while(b) {\n            for(int i=0;i<d;++i)\
    \ r[i]=(r[i]+(b%p)*t[i])%p;\n            const int q=t.back();\n            for(int\
    \ i=d;i--;) t[i]=((i?t[i-1]:0)+q*(p-m[i]))%p;\n            b/=p;\n        }\n\
    \        return pack(r);\n    }\n    int pow(int a,int e) const {\n        int\
    \ r=1;\n        for(;e;e/=2,a=mul(a,a)) if(e%2) r=mul(r,a);\n        return r;\n\
    \    }\n};\nstatic std::size_t cases=0;\ntemplate<unsigned P> void check(const\
    \ std::vector<int>& m) {\n    using F=ModInt<P>; using E=std::vector<F>;\n   \
    \ const int d=int(m.size())-1, q=ipow(P,d);\n    const Reference ref{m,P,d};\n\
    \    const PolynomialExtensionField<F> k(E(m.begin(),m.end()));\n    const FiniteExtensionTransforms\
    \ op(k);\n    auto elem=[&](int x){ auto z=digits(x,P,d); return E(z.begin(),z.end());\
    \ };\n    for(int v=0;v<q;++v) {\n        ++cases;\n        const E a=elem(v);\n\
    \        int y=v;\n        std::vector<E> orbit; std::vector<int> codes;\n   \
    \     do { orbit.push_back(elem(y)); codes.push_back(y); y=ref.pow(y,P); } while(y!=v);\n\
    \        assert(op.conjugates(a)==orbit);\n        assert(op.frobenius(a)==orbit[1%orbit.size()]);\n\
    \        for(auto step:{std::uint64_t(0),std::uint64_t(d),std::uint64_t(d+1),std::numeric_limits<std::uint64_t>::max()})\n\
    \            assert(op.frobenius(a,step)==orbit[step%orbit.size()]);\n       \
    \ // Multiply (T-a^(p^i)) in the reference field; the distinct roots force minimality.\n\
    \        std::vector<int> poly{1};\n        for(int root:codes) {\n          \
    \  auto digit=digits(root,P,d); for(auto& c:digit) c=(P-c)%P;\n            const\
    \ int neg=ref.pack(digit);\n            std::vector<int> next(poly.size()+1);\n\
    \            for(std::size_t i=0;i<poly.size();++i) {\n                next[i]=ref.add(next[i],ref.mul(neg,poly[i]));\
    \ next[i+1]=poly[i];\n            }\n            poly.swap(next);\n        }\n\
    \        for(int c:poly) assert(c<int(P));\n        assert(op.minimal_polynomial(a)==E(poly.begin(),poly.end()));\n\
    \        for(int s=1;s<=d;++s) if(d%s==0) {\n            const int qs=ipow(P,s);\n\
    \            int tr=0, y1=v;\n            for(int i=0;i<d/s;++i) { tr=ref.add(tr,y1);\
    \ y1=ref.pow(y1,qs); }\n            int no=ref.pow(v,(q-1)/(qs-1));\n        \
    \    assert(op.in_subfield(a,s)==(ref.pow(v,qs)==v));\n            assert(op.relative_norm(a,s)==elem(no));\n\
    \            assert(op.relative_trace(a,s)==elem(tr));\n            if(s==1) {\n\
    \                assert(no<int(P) && tr<int(P));\n                assert(op.trace(a)==F(tr));\
    \ assert(op.norm(a)==F(no));\n            }\n        }\n    }\n}\ntemplate<unsigned\
    \ P> void exhaust(int max_d) {\n    for(int d=1;d<=max_d;++d) for(int z=0;z<ipow(P,d);++z)\
    \ {\n        auto m=digits(z,P,d);m.push_back(1); if(irreducible(m,P)) check<P>(m);\n\
    \    }\n}\ntemplate<class Fn> static void rejects(Fn fn) {\n    try { fn(); }\
    \ catch(const std::invalid_argument&) { return; } assert(false);\n}\nint main()\
    \ {\n    exhaust<2>(4); exhaust<3>(3); exhaust<5>(2);\n    check<2>({1,1,0,0,0,0,1});\
    \ // degree 6, several proper subfields\n    using F=ModInt<998244353>; using\
    \ E=std::vector<F>;\n    // 3 is a quadratic nonresidue, p=1 mod 4, hence X^4-3\
    \ is irreducible.\n    const PolynomialExtensionField<F> k({-3,0,0,0,1});\n  \
    \  const FiniteExtensionTransforms op(k);\n    assert(k.generator()==E({0,1,0,0}));\n\
    \    const F c=F(3).pow((F::modulus()-1)/4);\n    assert(c*c==F(-1));\n    assert(op.frobenius(k.generator())==E({0,c,0,0}));\n\
    \    assert(op.norm(k.generator())==F(-3) && op.trace(k.generator())==F(0));\n\
    \    assert(op.trace(k.constant(9))==F(36) && op.norm(k.constant(9))==F(9).pow(4));\n\
    \    assert(op.minimal_polynomial(k.generator())==k.modulus());\n    rejects([&]{FiniteExtensionTransforms\
    \ bad(k, 2);});\n    rejects([&]{FiniteExtensionTransforms bad(k, 2ULL*F::modulus());});\n\
    \    rejects([&]{op.frobenius({},0);});\n    rejects([&]{op.in_subfield(k.one(),0);});\n\
    \    rejects([&]{op.relative_trace(k.one(),3);});\n    rejects([&]{op.relative_norm({},1);});\n\
    \    rejects([&]{op.conjugates({});});\n    rejects([&]{op.minimal_polynomial({});});\n\
    \    rejects([&]{op.trace({});});\n    std::cout<<cases<<\" exhaustive elements\
    \ passed\\n\";\n}\n"
  code: "#include \"../daily/math/FiniteExtensionTransforms.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\
    \nusing namespace eez::daily;\n\nstatic int ipow(int b, int e) { int r = 1; while\
    \ (e--) r *= b; return r; }\nstatic std::vector<int> digits(int n, int p, int\
    \ d) {\n    std::vector<int> a(d);\n    for (auto& x : a) { x=n%p; n/=p; }\n \
    \   return a;\n}\nstatic bool irreducible(const std::vector<int>& m, int p) {\n\
    \    const int d=int(m.size())-1;\n    for (int e=1; 2*e<=d; ++e) for (int z=0;\
    \ z<ipow(p,e); ++z) {\n        auto t=digits(z,p,e); t.push_back(1);\n       \
    \ auto r=m;\n        for (int i=d; i>=e; --i) {\n            const int q=r[i];\n\
    \            for (int j=0; j<=e; ++j) r[i-e+j]=(r[i-e+j]+q*(p-t[j]))%p;\n    \
    \    }\n        if (std::all_of(r.begin(),r.end(),[](int x){return x==0;})) return\
    \ false;\n    }\n    return true;\n}\n\n// Independent small-field oracle: packed\
    \ base-p digits, successive multiplication by X.\nstruct Reference {\n    const\
    \ std::vector<int> m;\n    int p, d;\n    int pack(const std::vector<int>& a)\
    \ const {\n        int x=0;\n        for (int i=d; i--;) x=x*p+a[i];\n       \
    \ return x;\n    }\n    int add(int a,int b) const {\n        int z=0, place=1;\n\
    \        for(int i=0;i<d;++i,place*=p,a/=p,b/=p) z+=place*((a%p+b%p)%p);\n   \
    \     return z;\n    }\n    int mul(int a,int b) const {\n        auto t=digits(a,p,d);\n\
    \        std::vector<int> r(d);\n        while(b) {\n            for(int i=0;i<d;++i)\
    \ r[i]=(r[i]+(b%p)*t[i])%p;\n            const int q=t.back();\n            for(int\
    \ i=d;i--;) t[i]=((i?t[i-1]:0)+q*(p-m[i]))%p;\n            b/=p;\n        }\n\
    \        return pack(r);\n    }\n    int pow(int a,int e) const {\n        int\
    \ r=1;\n        for(;e;e/=2,a=mul(a,a)) if(e%2) r=mul(r,a);\n        return r;\n\
    \    }\n};\nstatic std::size_t cases=0;\ntemplate<unsigned P> void check(const\
    \ std::vector<int>& m) {\n    using F=ModInt<P>; using E=std::vector<F>;\n   \
    \ const int d=int(m.size())-1, q=ipow(P,d);\n    const Reference ref{m,P,d};\n\
    \    const PolynomialExtensionField<F> k(E(m.begin(),m.end()));\n    const FiniteExtensionTransforms\
    \ op(k);\n    auto elem=[&](int x){ auto z=digits(x,P,d); return E(z.begin(),z.end());\
    \ };\n    for(int v=0;v<q;++v) {\n        ++cases;\n        const E a=elem(v);\n\
    \        int y=v;\n        std::vector<E> orbit; std::vector<int> codes;\n   \
    \     do { orbit.push_back(elem(y)); codes.push_back(y); y=ref.pow(y,P); } while(y!=v);\n\
    \        assert(op.conjugates(a)==orbit);\n        assert(op.frobenius(a)==orbit[1%orbit.size()]);\n\
    \        for(auto step:{std::uint64_t(0),std::uint64_t(d),std::uint64_t(d+1),std::numeric_limits<std::uint64_t>::max()})\n\
    \            assert(op.frobenius(a,step)==orbit[step%orbit.size()]);\n       \
    \ // Multiply (T-a^(p^i)) in the reference field; the distinct roots force minimality.\n\
    \        std::vector<int> poly{1};\n        for(int root:codes) {\n          \
    \  auto digit=digits(root,P,d); for(auto& c:digit) c=(P-c)%P;\n            const\
    \ int neg=ref.pack(digit);\n            std::vector<int> next(poly.size()+1);\n\
    \            for(std::size_t i=0;i<poly.size();++i) {\n                next[i]=ref.add(next[i],ref.mul(neg,poly[i]));\
    \ next[i+1]=poly[i];\n            }\n            poly.swap(next);\n        }\n\
    \        for(int c:poly) assert(c<int(P));\n        assert(op.minimal_polynomial(a)==E(poly.begin(),poly.end()));\n\
    \        for(int s=1;s<=d;++s) if(d%s==0) {\n            const int qs=ipow(P,s);\n\
    \            int tr=0, y1=v;\n            for(int i=0;i<d/s;++i) { tr=ref.add(tr,y1);\
    \ y1=ref.pow(y1,qs); }\n            int no=ref.pow(v,(q-1)/(qs-1));\n        \
    \    assert(op.in_subfield(a,s)==(ref.pow(v,qs)==v));\n            assert(op.relative_norm(a,s)==elem(no));\n\
    \            assert(op.relative_trace(a,s)==elem(tr));\n            if(s==1) {\n\
    \                assert(no<int(P) && tr<int(P));\n                assert(op.trace(a)==F(tr));\
    \ assert(op.norm(a)==F(no));\n            }\n        }\n    }\n}\ntemplate<unsigned\
    \ P> void exhaust(int max_d) {\n    for(int d=1;d<=max_d;++d) for(int z=0;z<ipow(P,d);++z)\
    \ {\n        auto m=digits(z,P,d);m.push_back(1); if(irreducible(m,P)) check<P>(m);\n\
    \    }\n}\ntemplate<class Fn> static void rejects(Fn fn) {\n    try { fn(); }\
    \ catch(const std::invalid_argument&) { return; } assert(false);\n}\nint main()\
    \ {\n    exhaust<2>(4); exhaust<3>(3); exhaust<5>(2);\n    check<2>({1,1,0,0,0,0,1});\
    \ // degree 6, several proper subfields\n    using F=ModInt<998244353>; using\
    \ E=std::vector<F>;\n    // 3 is a quadratic nonresidue, p=1 mod 4, hence X^4-3\
    \ is irreducible.\n    const PolynomialExtensionField<F> k({-3,0,0,0,1});\n  \
    \  const FiniteExtensionTransforms op(k);\n    assert(k.generator()==E({0,1,0,0}));\n\
    \    const F c=F(3).pow((F::modulus()-1)/4);\n    assert(c*c==F(-1));\n    assert(op.frobenius(k.generator())==E({0,c,0,0}));\n\
    \    assert(op.norm(k.generator())==F(-3) && op.trace(k.generator())==F(0));\n\
    \    assert(op.trace(k.constant(9))==F(36) && op.norm(k.constant(9))==F(9).pow(4));\n\
    \    assert(op.minimal_polynomial(k.generator())==k.modulus());\n    rejects([&]{FiniteExtensionTransforms\
    \ bad(k, 2);});\n    rejects([&]{FiniteExtensionTransforms bad(k, 2ULL*F::modulus());});\n\
    \    rejects([&]{op.frobenius({},0);});\n    rejects([&]{op.in_subfield(k.one(),0);});\n\
    \    rejects([&]{op.relative_trace(k.one(),3);});\n    rejects([&]{op.relative_norm({},1);});\n\
    \    rejects([&]{op.conjugates({});});\n    rejects([&]{op.minimal_polynomial({});});\n\
    \    rejects([&]{op.trace({});});\n    std::cout<<cases<<\" exhaustive elements\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/math/FiniteExtensionTransforms.hpp
  - daily/math/PolynomialExtensionField.hpp
  - daily/linear-algebra/MatrixKrylov.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/finite_extension_transforms.cpp
  requiredBy: []
  timestamp: '2026-12-22 03:23:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/finite_extension_transforms.cpp
layout: document
redirect_from:
- /library/tests/finite_extension_transforms.cpp
- /library/tests/finite_extension_transforms.cpp.html
title: tests/finite_extension_transforms.cpp
---
