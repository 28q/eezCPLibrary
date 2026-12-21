---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/fps/CyclotomicPolynomial.hpp
    title: "\u5186\u5206\u591A\u9805\u5F0F"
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
  bundledCode: "#line 2 \"daily/fps/CyclotomicPolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/CyclotomicPolynomial.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Monic Phi_n coefficients, stored\
    \ in increasing degree order. Only + and - are needed.\ntemplate<class Ring>\n\
    std::vector<Ring> cyclotomic_polynomial(std::uint32_t n,std::size_t max_degree=1000000)\
    \ {\n    if (!n) throw std::invalid_argument(\"cyclotomic index must be positive\"\
    );\n    std::vector<std::uint32_t> primes;\n    std::uint32_t remaining=n,phi=n;\n\
    \    for (std::uint32_t p=2;p<=remaining/p;++p) if (remaining%p==0) {\n      \
    \  primes.push_back(p);\n        phi-=phi/p;\n        do { remaining/=p; } while\
    \ (remaining%p==0);\n    }\n    if (remaining>1) {\n        primes.push_back(remaining);\n\
    \        phi-=phi/remaining;\n    }\n    if (phi>max_degree || phi>=std::vector<Ring>{}.max_size())\n\
    \        throw std::length_error(\"cyclotomic degree budget\");\n    if (n==1)\
    \ return {Ring{}-Ring{1},Ring{1}};\n    std::vector<std::pair<std::uint32_t,bool>>\
    \ squarefree{{1,true}};\n    for (const auto p:primes) {\n        const auto m=squarefree.size();\n\
    \        for (std::size_t j=0;j<m;++j) {\n            const auto [d,positive]=squarefree[j];\n\
    \            squarefree.emplace_back(d*p,!positive);\n        }\n    }\n    const\
    \ auto degree=static_cast<std::size_t>(phi);\n    std::vector<Ring> result(degree+1);\n\
    \    result[0]=Ring{1};\n    for (const auto& [divisor,positive]:squarefree) {\n\
    \        const auto shift=n/divisor;\n        if (shift>phi) continue;\n     \
    \   if (positive) {\n            // Multiply by 1-x^shift while reading only old\
    \ coefficients.\n            for (std::size_t i=degree+1;i-->shift;) result[i]=result[i]-result[i-shift];\n\
    \        } else {\n            // Divide by 1-x^shift as a formal series, reading\
    \ reconstructed coefficients.\n            for (std::size_t i=shift;i<=degree;++i)\
    \ result[i]=result[i]+result[i-shift];\n        }\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#line 5 \"daily/math/ExtendedGcd.hpp\"\n#include <limits>\n#include <optional>\n\
    #line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 3 \"tests/daily_cyclotomic_polynomial.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/daily_cyclotomic_polynomial.cpp\"\n\nusing\
    \ I=std::int64_t;\nusing V=std::vector<I>;\nusing namespace eez::daily;\n\nstatic\
    \ V quotient(V f,const V& g) {\n    assert(g.back()==1&&f.size()>=g.size());\n\
    \    V q(f.size()+1-g.size());\n    for (auto i=q.size();i-->0;) {\n        q[i]=f[i+g.size()-1];\n\
    \        for (std::size_t j=0;j<g.size();++j) f[i+j]-=q[i]*g[j];\n    }\n    for\
    \ (const auto v:f) assert(v==0);\n    return q;\n}\n\nint main() {\n    std::vector<V>\
    \ known(701);\n    for (std::uint32_t n=1;n<known.size();++n) {\n        V p(n+1);\n\
    \        p[0]=-1;\n        p.back()=1;\n        for (std::uint32_t d=1;d<n;++d)\n\
    \            if (n%d==0) p=quotient(std::move(p),known[d]);\n        known[n]=p;\n\
    \        assert(cyclotomic_polynomial<I>(n)==p);\n        const auto mod=cyclotomic_polynomial<ModInt<8>>(n);\n\
    \        assert(mod.size()==p.size());\n        for (std::size_t k=0;k<p.size();++k)\
    \ assert(mod[k]==ModInt<8>(p[k]));\n    }\n    assert(known[105][7]==-2);\n  \
    \  const auto prime=cyclotomic_polynomial<I>(65537);\n    assert(prime.size()==65537);\n\
    \    for (const auto v:prime) assert(v==1);\n    const auto pow=cyclotomic_polynomial<I>(257*257);\n\
    \    assert(pow.size()==257*256+1);\n    for (std::size_t i=0;i<pow.size();++i)\
    \ assert(pow[i]==(i%257==0?1:0));\n    const auto two=cyclotomic_polynomial<I>(1U<<20);\n\
    \    assert(two.size()==(1U<<19)+1&&two.front()==1&&two.back()==1);\n    for (std::size_t\
    \ i=1;i+1<two.size();++i) assert(two[i]==0);\n    try { (void)cyclotomic_polynomial<I>(0);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n    try { (void)cyclotomic_polynomial<I>(std::numeric_limits<std::uint32_t>::max());\
    \ assert(false); }\n    catch (const std::length_error&) {}\n    try { (void)cyclotomic_polynomial<I>(1,0);\
    \ assert(false); }\n    catch (const std::length_error&) {}\n}\n"
  code: "#include \"../daily/fps/CyclotomicPolynomial.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <cassert>\n#include <cstdint>\n#include <limits>\n\nusing I=std::int64_t;\n\
    using V=std::vector<I>;\nusing namespace eez::daily;\n\nstatic V quotient(V f,const\
    \ V& g) {\n    assert(g.back()==1&&f.size()>=g.size());\n    V q(f.size()+1-g.size());\n\
    \    for (auto i=q.size();i-->0;) {\n        q[i]=f[i+g.size()-1];\n        for\
    \ (std::size_t j=0;j<g.size();++j) f[i+j]-=q[i]*g[j];\n    }\n    for (const auto\
    \ v:f) assert(v==0);\n    return q;\n}\n\nint main() {\n    std::vector<V> known(701);\n\
    \    for (std::uint32_t n=1;n<known.size();++n) {\n        V p(n+1);\n       \
    \ p[0]=-1;\n        p.back()=1;\n        for (std::uint32_t d=1;d<n;++d)\n   \
    \         if (n%d==0) p=quotient(std::move(p),known[d]);\n        known[n]=p;\n\
    \        assert(cyclotomic_polynomial<I>(n)==p);\n        const auto mod=cyclotomic_polynomial<ModInt<8>>(n);\n\
    \        assert(mod.size()==p.size());\n        for (std::size_t k=0;k<p.size();++k)\
    \ assert(mod[k]==ModInt<8>(p[k]));\n    }\n    assert(known[105][7]==-2);\n  \
    \  const auto prime=cyclotomic_polynomial<I>(65537);\n    assert(prime.size()==65537);\n\
    \    for (const auto v:prime) assert(v==1);\n    const auto pow=cyclotomic_polynomial<I>(257*257);\n\
    \    assert(pow.size()==257*256+1);\n    for (std::size_t i=0;i<pow.size();++i)\
    \ assert(pow[i]==(i%257==0?1:0));\n    const auto two=cyclotomic_polynomial<I>(1U<<20);\n\
    \    assert(two.size()==(1U<<19)+1&&two.front()==1&&two.back()==1);\n    for (std::size_t\
    \ i=1;i+1<two.size();++i) assert(two[i]==0);\n    try { (void)cyclotomic_polynomial<I>(0);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n    try { (void)cyclotomic_polynomial<I>(std::numeric_limits<std::uint32_t>::max());\
    \ assert(false); }\n    catch (const std::length_error&) {}\n    try { (void)cyclotomic_polynomial<I>(1,0);\
    \ assert(false); }\n    catch (const std::length_error&) {}\n}\n"
  dependsOn:
  - daily/fps/CyclotomicPolynomial.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_cyclotomic_polynomial.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_cyclotomic_polynomial.cpp
layout: document
redirect_from:
- /library/tests/daily_cyclotomic_polynomial.cpp
- /library/tests/daily_cyclotomic_polynomial.cpp.html
title: tests/daily_cyclotomic_polynomial.cpp
---
