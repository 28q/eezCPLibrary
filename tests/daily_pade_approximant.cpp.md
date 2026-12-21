---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/fps/PadeApproximant.hpp
    title: "Pad\xE9 \u8FD1\u4F3C"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/fps/PadeApproximant.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PadeApproximant.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Field>\nstruct PadeApproximant {\n    std::vector<Field>\
    \ numerator,denominator; // Low degree first; zero numerator is empty.\n};\n\n\
    // Find normalized Q(0)=1 with deg P<=L, deg Q<=M, and Q*f=P mod x^(L+M+1).\n\
    template<class Field>\nstd::optional<PadeApproximant<Field>> pade_approximant(\n\
    \        std::span<const Field> series,std::size_t L,std::size_t M) {\n    const\
    \ auto max=std::numeric_limits<std::size_t>::max();\n    if (M>max-2||L>max-2-M)\
    \ throw std::length_error(\"Pade degree bounds\");\n    const auto n=L+M+1;\n\
    \    if (series.size()<n) throw std::invalid_argument(\"Pade needs L+M+1 coefficients\"\
    );\n    const Field zero{},one{1};\n    const auto trim=[&](std::vector<Field>&\
    \ p) {\n        while (!p.empty()&&p.back()==zero) p.pop_back();\n    };\n   \
    \ std::vector<Field> r0(n+1),r1(series.first(n).begin(),series.first(n).end());\n\
    \    r0.back()=one;\n    std::vector<Field> q0,q1{one};\n    trim(r1);\n    while\
    \ (r1.size()>L+1) {\n        const Field inv=one/r1.back();\n        // Apply\
    \ each term of the quotient to both halves of the Euclid pair.\n        while\
    \ (r0.size()>=r1.size()) {\n            const auto offset=r0.size()-r1.size();\n\
    \            const Field coefficient=r0.back()*inv;\n            for (std::size_t\
    \ j=0;j<r1.size();++j)\n                r0[offset+j]=r0[offset+j]-coefficient*r1[j];\n\
    \            if (q0.size()<offset+q1.size()) q0.resize(offset+q1.size());\n  \
    \          for (std::size_t j=0;j<q1.size();++j)\n                q0[offset+j]=q0[offset+j]-coefficient*q1[j];\n\
    \            trim(r0);\n        }\n        trim(q0);\n        r0.swap(r1);\n \
    \       q0.swap(q1);\n    }\n    if (q1.empty()||q1.front()==zero) return std::nullopt;\n\
    \    const Field scale=one/q1.front();\n    for (auto& x:r1) x=x*scale;\n    for\
    \ (auto& x:q1) x=x*scale;\n    return PadeApproximant<Field>{std::move(r1),std::move(q1)};\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t\
    \ a, std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 3 \"tests/daily_pade_approximant.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_pade_approximant.cpp\"\n#include <random>\n\
    \nusing namespace eez::daily;\n\ntemplate<class F>\nstd::vector<F> mul(std::span<const\
    \ F> a,std::span<const F> b) {\n    if (a.empty()||b.empty()) return {};\n   \
    \ std::vector<F> c(a.size()+b.size()-1);\n    for (std::size_t i=0;i<a.size();++i)\n\
    \        for (std::size_t j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];\n    while (!c.empty()&&c.back()==F{})\
    \ c.pop_back();\n    return c;\n}\n\ntemplate<class F>\nbool matches(const std::vector<F>&\
    \ f,const std::vector<F>& p,const std::vector<F>& q,\n             std::size_t\
    \ L,std::size_t M) {\n    if (q.empty()||q.front()!=F{1}||q.size()>M+1||p.size()>L+1)\
    \ return false;\n    for (std::size_t i=0;i<=L+M;++i) {\n        F c{};\n    \
    \    for (std::size_t j=0;j<q.size()&&j<=i;++j) c+=q[j]*f[i-j];\n        if (c!=(i<p.size()?p[i]:F{}))\
    \ return false;\n    }\n    return true;\n}\n\ntemplate<std::uint32_t Prime>\n\
    void exhaustive(std::size_t max_degree) {\n    using F=ModInt<Prime>;\n    for\
    \ (std::size_t L=0;L<=max_degree;++L)\n        for (std::size_t M=0;L+M<=max_degree;++M)\
    \ {\n            const auto n=L+M+1;\n            std::size_t inputs=1,options=1;\n\
    \            for (std::size_t i=0;i<n;++i) inputs*=Prime;\n            for (std::size_t\
    \ i=0;i<M;++i) options*=Prime;\n            for (std::size_t s=0;s<inputs;++s)\
    \ {\n                std::vector<F> f(n);\n                auto x=s;\n       \
    \         for (auto& v:f) { v=F(x%Prime);x/=Prime; }\n                const auto\
    \ got=pade_approximant<F>(f,L,M);\n                if (got) assert(matches(f,got->numerator,got->denominator,L,M));\n\
    \                bool found=false;\n                for (std::size_t mask=0;mask<options;++mask)\
    \ {\n                    std::vector<F> q(M+1),p(L+1);\n                    q[0]=1;\n\
    \                    auto y=mask;\n                    for (std::size_t j=1;j<=M;++j)\
    \ { q[j]=F(y%Prime);y/=Prime; }\n                    for (std::size_t i=0;i<=L;++i)\n\
    \                        for (std::size_t j=0;j<=M&&j<=i;++j) p[i]+=q[j]*f[i-j];\n\
    \                    if (!matches(f,p,q,L,M)) continue;\n                    found=true;\n\
    \                    assert(got&&mul<F>(p,got->denominator)==mul<F>(got->numerator,q));\n\
    \                    break;\n                }\n                assert(found==bool(got));\n\
    \            }\n        }\n}\n\nint main() {\n    exhaustive<2>(8);\n    exhaustive<3>(5);\n\
    \    using F=ModInt<998244353>;\n    std::mt19937 rng(2487019);\n    for (int\
    \ z=0;z<3000;++z) {\n        const auto L=rng()%36,M=rng()%36;\n        std::vector<F>\
    \ p(L+1),q(M+1),f(L+M+5);\n        for (auto& x:p) x=rng()%23;\n        for (auto&\
    \ x:q) x=rng()%23;\n        q[0]=1;\n        if (z%5==0) for (auto& x:p) x=0;\n\
    \        if (z%7==0 && M) q.back()=0;\n        for (std::size_t i=0;i<f.size();++i)\
    \ {\n            if (i<p.size()) f[i]=p[i];\n            for (std::size_t j=1;j<q.size()&&j<=i;++j)\
    \ f[i]-=f[i-j]*q[j];\n        }\n        const auto got=pade_approximant<F>(f,L,M);\n\
    \        assert(got&&matches(f,got->numerator,got->denominator,L,M));\n      \
    \  assert(mul<F>(p,got->denominator)==mul<F>(got->numerator,q));\n    }\n    assert(!pade_approximant<F>(std::vector<F>{0,1},0,1));\n\
    \    try { (void)pade_approximant<F>(std::vector<F>{1},1,1); assert(false); }\n\
    \    catch (const std::invalid_argument&) {}\n    try { (void)pade_approximant<F>({},0,std::numeric_limits<std::size_t>::max());\
    \ assert(false); }\n    catch (const std::length_error&) {}\n}\n"
  code: "#include \"../daily/fps/PadeApproximant.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <cassert>\n#include <cstdint>\n#include <random>\n\nusing namespace\
    \ eez::daily;\n\ntemplate<class F>\nstd::vector<F> mul(std::span<const F> a,std::span<const\
    \ F> b) {\n    if (a.empty()||b.empty()) return {};\n    std::vector<F> c(a.size()+b.size()-1);\n\
    \    for (std::size_t i=0;i<a.size();++i)\n        for (std::size_t j=0;j<b.size();++j)\
    \ c[i+j]+=a[i]*b[j];\n    while (!c.empty()&&c.back()==F{}) c.pop_back();\n  \
    \  return c;\n}\n\ntemplate<class F>\nbool matches(const std::vector<F>& f,const\
    \ std::vector<F>& p,const std::vector<F>& q,\n             std::size_t L,std::size_t\
    \ M) {\n    if (q.empty()||q.front()!=F{1}||q.size()>M+1||p.size()>L+1) return\
    \ false;\n    for (std::size_t i=0;i<=L+M;++i) {\n        F c{};\n        for\
    \ (std::size_t j=0;j<q.size()&&j<=i;++j) c+=q[j]*f[i-j];\n        if (c!=(i<p.size()?p[i]:F{}))\
    \ return false;\n    }\n    return true;\n}\n\ntemplate<std::uint32_t Prime>\n\
    void exhaustive(std::size_t max_degree) {\n    using F=ModInt<Prime>;\n    for\
    \ (std::size_t L=0;L<=max_degree;++L)\n        for (std::size_t M=0;L+M<=max_degree;++M)\
    \ {\n            const auto n=L+M+1;\n            std::size_t inputs=1,options=1;\n\
    \            for (std::size_t i=0;i<n;++i) inputs*=Prime;\n            for (std::size_t\
    \ i=0;i<M;++i) options*=Prime;\n            for (std::size_t s=0;s<inputs;++s)\
    \ {\n                std::vector<F> f(n);\n                auto x=s;\n       \
    \         for (auto& v:f) { v=F(x%Prime);x/=Prime; }\n                const auto\
    \ got=pade_approximant<F>(f,L,M);\n                if (got) assert(matches(f,got->numerator,got->denominator,L,M));\n\
    \                bool found=false;\n                for (std::size_t mask=0;mask<options;++mask)\
    \ {\n                    std::vector<F> q(M+1),p(L+1);\n                    q[0]=1;\n\
    \                    auto y=mask;\n                    for (std::size_t j=1;j<=M;++j)\
    \ { q[j]=F(y%Prime);y/=Prime; }\n                    for (std::size_t i=0;i<=L;++i)\n\
    \                        for (std::size_t j=0;j<=M&&j<=i;++j) p[i]+=q[j]*f[i-j];\n\
    \                    if (!matches(f,p,q,L,M)) continue;\n                    found=true;\n\
    \                    assert(got&&mul<F>(p,got->denominator)==mul<F>(got->numerator,q));\n\
    \                    break;\n                }\n                assert(found==bool(got));\n\
    \            }\n        }\n}\n\nint main() {\n    exhaustive<2>(8);\n    exhaustive<3>(5);\n\
    \    using F=ModInt<998244353>;\n    std::mt19937 rng(2487019);\n    for (int\
    \ z=0;z<3000;++z) {\n        const auto L=rng()%36,M=rng()%36;\n        std::vector<F>\
    \ p(L+1),q(M+1),f(L+M+5);\n        for (auto& x:p) x=rng()%23;\n        for (auto&\
    \ x:q) x=rng()%23;\n        q[0]=1;\n        if (z%5==0) for (auto& x:p) x=0;\n\
    \        if (z%7==0 && M) q.back()=0;\n        for (std::size_t i=0;i<f.size();++i)\
    \ {\n            if (i<p.size()) f[i]=p[i];\n            for (std::size_t j=1;j<q.size()&&j<=i;++j)\
    \ f[i]-=f[i-j]*q[j];\n        }\n        const auto got=pade_approximant<F>(f,L,M);\n\
    \        assert(got&&matches(f,got->numerator,got->denominator,L,M));\n      \
    \  assert(mul<F>(p,got->denominator)==mul<F>(got->numerator,q));\n    }\n    assert(!pade_approximant<F>(std::vector<F>{0,1},0,1));\n\
    \    try { (void)pade_approximant<F>(std::vector<F>{1},1,1); assert(false); }\n\
    \    catch (const std::invalid_argument&) {}\n    try { (void)pade_approximant<F>({},0,std::numeric_limits<std::size_t>::max());\
    \ assert(false); }\n    catch (const std::length_error&) {}\n}\n"
  dependsOn:
  - daily/fps/PadeApproximant.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_pade_approximant.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_pade_approximant.cpp
layout: document
redirect_from:
- /library/tests/daily_pade_approximant.cpp
- /library/tests/daily_pade_approximant.cpp.html
title: tests/daily_pade_approximant.cpp
---
