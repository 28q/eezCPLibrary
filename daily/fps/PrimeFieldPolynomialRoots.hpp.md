---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_exact_structure.cpp
    title: tests/daily_exact_structure.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-daily-prime-polynomial-roots.test.cpp
    title: verify/verify-yosupo-fps/yosupo-daily-prime-polynomial-roots.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/PrimeFieldPolynomialRoots.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PrimeFieldPolynomialRoots.hpp
  bundledCode: "#line 2 \"daily/fps/PrimeFieldPolynomialRoots.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PrimeFieldPolynomialRoots.hpp.html\n\
    #line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\ninline\
    \ Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I = std::int64_t;\n\
    \    constexpr I min = std::numeric_limits<I>::min();\n    if (a == min || b ==\
    \ min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\");\n    I r =\
    \ a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0, v = 1;\n   \
    \ while (s) {\n        const I q = r / s, rem = r % s;\n        const I nx = x\
    \ - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u = nx;\n\
    \        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ? -y : y};\n\
    }\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t a, std::int64_t\
    \ m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive modulus\");\n\
    \    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] = extended_gcd(a,\
    \ m);\n    if (g != 1) return std::nullopt;\n    return x < 0 ? x + m : x;\n}\n\
    \n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\n#include <concepts>\n\
    #line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n#include <ostream>\n#line\
    \ 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily {\n\ntemplate<std::uint32_t\
    \ P>\nclass ModInt {\n    static_assert(P >= 2);\n    std::uint32_t v_ = 0;\n\n\
    public:\n    constexpr ModInt() = default;\n    template<std::integral I>\n  \
    \  constexpr ModInt(I x) {\n        if constexpr (std::signed_integral<I>) {\n\
    \            auto r = static_cast<std::int64_t>(x) % static_cast<std::int64_t>(P);\n\
    \            v_ = static_cast<std::uint32_t>(r < 0 ? r + P : r);\n        } else\
    \ {\n            v_ = static_cast<std::uint64_t>(x) % P;\n        }\n    }\n \
    \   static constexpr std::uint32_t modulus() { return P; }\n    constexpr std::uint32_t\
    \ value() const { return v_; }\n    constexpr ModInt& operator+=(ModInt b) {\n\
    \        const auto s = std::uint64_t(v_) + b.v_;\n        v_ = static_cast<std::uint32_t>(s\
    \ < P ? s : s - P);\n        return *this;\n    }\n    constexpr ModInt& operator-=(ModInt\
    \ b) {\n        v_ = v_ >= b.v_ ? v_ - b.v_ : P - (b.v_ - v_);\n        return\
    \ *this;\n    }\n    constexpr ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"daily/fps/PrimeFieldPolynomialRoots.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#line 7 \"daily/fps/PrimeFieldPolynomialRoots.hpp\"\
    \n#include <random>\n#line 9 \"daily/fps/PrimeFieldPolynomialRoots.hpp\"\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace prime_polynomial_roots_detail\
    \ {\ntemplate<std::uint32_t P>\nclass Arithmetic {\n    using F=ModInt<P>;\n \
    \   using Poly=std::vector<F>;\npublic:\n    static void trim(Poly& a) {\n   \
    \     while(!a.empty()&&a.back()==F{0})a.pop_back();\n    }\n    static std::pair<Poly,Poly>\
    \ div(Poly a,const Poly& b) {\n        if(a.size()<b.size())return {{},std::move(a)};\n\
    \        const F r=b.back()==F{1}?F{1}:b.back().inv();\n        Poly q(a.size()-b.size()+1);\n\
    \        for(std::size_t i=q.size();i-- >0;){\n            const F c=a.back()*r;\n\
    \            q[i]=c;\n            if(c!=F{0})for(std::size_t j=0;j+1<b.size();++j)a[i+j]-=c*b[j];\n\
    \            a.pop_back();\n        }\n        trim(a);\n        return {std::move(q),std::move(a)};\n\
    \    }\n    static Poly gcd(Poly a,Poly b) {\n        while(!b.empty()){\n   \
    \         auto r=div(std::move(a),b).second;\n            a=std::move(b);b=std::move(r);\n\
    \        }\n        if(!a.empty()&&a.back()!=F{1}){\n            const F r=a.back().inv();\n\
    \            for(auto& c:a)c*=r;\n        }\n        return a;\n    }\n    static\
    \ Poly multiply(const Poly& a,const Poly& b,const Poly& mod) {\n        if(a.empty()||b.empty())return\
    \ {};\n        Poly c(a.size()+b.size()-1);\n        if(&a==&b){\n           \
    \ for(std::size_t i=0;i<a.size();++i){\n                c[2*i]+=a[i]*a[i];\n \
    \               const F d=a[i]+a[i];\n                for(std::size_t j=i+1;j<a.size();++j)c[i+j]+=d*a[j];\n\
    \            }\n        }else{\n            for(std::size_t i=0;i<a.size();++i)\n\
    \                for(std::size_t j=0;j<b.size();++j)c[i+j]+=a[i]*b[j];\n     \
    \   }\n        trim(c);\n        return div(std::move(c),mod).second;\n    }\n\
    \    static Poly power(Poly a,std::uint32_t x,const Poly& mod) {\n        a=div(std::move(a),mod).second;\n\
    \        Poly b{1};\n        while(x){\n            if(x&1)b=multiply(b,a,mod);\n\
    \            x>>=1;\n            if(x)a=multiply(a,a,mod);\n        }\n      \
    \  return b;\n    }\n};\n} // namespace prime_polynomial_roots_detail\n\n// P\
    \ is a prime. Always returns exact roots; split search uses randomness.\ntemplate<std::uint32_t\
    \ P,class Random>\nstd::vector<std::uint32_t> prime_field_polynomial_roots(std::vector<ModInt<P>>\
    \ f,\n                                                        Random& rng) {\n\
    \    using F=ModInt<P>;\n    using Arithmetic=prime_polynomial_roots_detail::Arithmetic<P>;\n\
    \    using Poly=std::vector<F>;\n    Arithmetic::trim(f);\n    if(f.empty())throw\
    \ std::invalid_argument(\"all residues are roots of the zero polynomial\");\n\
    \    std::vector<std::uint32_t> ans;\n    if(f.size()==1)return ans;\n    if constexpr(P<=64)\
    \ {\n        for(std::uint32_t a=0;a<P;++a){\n            F v{0};\n          \
    \  for(auto i=f.size();i-- >0;)v=v*F{a}+f[i];\n            if(v==F{0})ans.push_back(a);\n\
    \        }\n        return ans;\n    }else{\n        const F unit=f.back().inv();\n\
    \        for(auto& c:f)c*=unit;\n        auto r=Arithmetic::power(Poly{0,1},P,f);\n\
    \        if(r.size()<2)r.resize(2);\n        r[1]-=F{1};\n        Arithmetic::trim(r);\n\
    \        std::vector<Poly> stack;\n        stack.push_back(Arithmetic::gcd(std::move(f),std::move(r)));\n\
    \        std::uniform_int_distribution<std::uint32_t> residue(0,P-1);\n      \
    \  while(!stack.empty()){\n            auto g=std::move(stack.back());\n     \
    \       stack.pop_back();\n            if(g.size()<=1)continue;\n            if(g.size()==2){ans.push_back((-g[0]).value());continue;}\n\
    \            while(true){\n                Poly a(g.size()-1);\n             \
    \   for(auto& v:a)v=F{residue(rng)};\n                auto h=Arithmetic::power(std::move(a),(P-1)/2,g);\n\
    \                if(h.empty())h.push_back(0);\n                h[0]-=F{1};\n \
    \               Arithmetic::trim(h);\n                auto part=Arithmetic::gcd(g,std::move(h));\n\
    \                if(part.size()<=1||part.size()==g.size())continue;\n        \
    \        auto rest=Arithmetic::div(std::move(g),part).first;\n               \
    \ stack.push_back(std::move(part));\n                stack.push_back(std::move(rest));\n\
    \                break;\n            }\n        }\n        std::sort(ans.begin(),ans.end());\n\
    \        return ans;\n    }\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PrimeFieldPolynomialRoots.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/PrimeFieldPolynomialRoots.hpp.html\n\
    #include \"../math/ModInt.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <random>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nnamespace prime_polynomial_roots_detail\
    \ {\ntemplate<std::uint32_t P>\nclass Arithmetic {\n    using F=ModInt<P>;\n \
    \   using Poly=std::vector<F>;\npublic:\n    static void trim(Poly& a) {\n   \
    \     while(!a.empty()&&a.back()==F{0})a.pop_back();\n    }\n    static std::pair<Poly,Poly>\
    \ div(Poly a,const Poly& b) {\n        if(a.size()<b.size())return {{},std::move(a)};\n\
    \        const F r=b.back()==F{1}?F{1}:b.back().inv();\n        Poly q(a.size()-b.size()+1);\n\
    \        for(std::size_t i=q.size();i-- >0;){\n            const F c=a.back()*r;\n\
    \            q[i]=c;\n            if(c!=F{0})for(std::size_t j=0;j+1<b.size();++j)a[i+j]-=c*b[j];\n\
    \            a.pop_back();\n        }\n        trim(a);\n        return {std::move(q),std::move(a)};\n\
    \    }\n    static Poly gcd(Poly a,Poly b) {\n        while(!b.empty()){\n   \
    \         auto r=div(std::move(a),b).second;\n            a=std::move(b);b=std::move(r);\n\
    \        }\n        if(!a.empty()&&a.back()!=F{1}){\n            const F r=a.back().inv();\n\
    \            for(auto& c:a)c*=r;\n        }\n        return a;\n    }\n    static\
    \ Poly multiply(const Poly& a,const Poly& b,const Poly& mod) {\n        if(a.empty()||b.empty())return\
    \ {};\n        Poly c(a.size()+b.size()-1);\n        if(&a==&b){\n           \
    \ for(std::size_t i=0;i<a.size();++i){\n                c[2*i]+=a[i]*a[i];\n \
    \               const F d=a[i]+a[i];\n                for(std::size_t j=i+1;j<a.size();++j)c[i+j]+=d*a[j];\n\
    \            }\n        }else{\n            for(std::size_t i=0;i<a.size();++i)\n\
    \                for(std::size_t j=0;j<b.size();++j)c[i+j]+=a[i]*b[j];\n     \
    \   }\n        trim(c);\n        return div(std::move(c),mod).second;\n    }\n\
    \    static Poly power(Poly a,std::uint32_t x,const Poly& mod) {\n        a=div(std::move(a),mod).second;\n\
    \        Poly b{1};\n        while(x){\n            if(x&1)b=multiply(b,a,mod);\n\
    \            x>>=1;\n            if(x)a=multiply(a,a,mod);\n        }\n      \
    \  return b;\n    }\n};\n} // namespace prime_polynomial_roots_detail\n\n// P\
    \ is a prime. Always returns exact roots; split search uses randomness.\ntemplate<std::uint32_t\
    \ P,class Random>\nstd::vector<std::uint32_t> prime_field_polynomial_roots(std::vector<ModInt<P>>\
    \ f,\n                                                        Random& rng) {\n\
    \    using F=ModInt<P>;\n    using Arithmetic=prime_polynomial_roots_detail::Arithmetic<P>;\n\
    \    using Poly=std::vector<F>;\n    Arithmetic::trim(f);\n    if(f.empty())throw\
    \ std::invalid_argument(\"all residues are roots of the zero polynomial\");\n\
    \    std::vector<std::uint32_t> ans;\n    if(f.size()==1)return ans;\n    if constexpr(P<=64)\
    \ {\n        for(std::uint32_t a=0;a<P;++a){\n            F v{0};\n          \
    \  for(auto i=f.size();i-- >0;)v=v*F{a}+f[i];\n            if(v==F{0})ans.push_back(a);\n\
    \        }\n        return ans;\n    }else{\n        const F unit=f.back().inv();\n\
    \        for(auto& c:f)c*=unit;\n        auto r=Arithmetic::power(Poly{0,1},P,f);\n\
    \        if(r.size()<2)r.resize(2);\n        r[1]-=F{1};\n        Arithmetic::trim(r);\n\
    \        std::vector<Poly> stack;\n        stack.push_back(Arithmetic::gcd(std::move(f),std::move(r)));\n\
    \        std::uniform_int_distribution<std::uint32_t> residue(0,P-1);\n      \
    \  while(!stack.empty()){\n            auto g=std::move(stack.back());\n     \
    \       stack.pop_back();\n            if(g.size()<=1)continue;\n            if(g.size()==2){ans.push_back((-g[0]).value());continue;}\n\
    \            while(true){\n                Poly a(g.size()-1);\n             \
    \   for(auto& v:a)v=F{residue(rng)};\n                auto h=Arithmetic::power(std::move(a),(P-1)/2,g);\n\
    \                if(h.empty())h.push_back(0);\n                h[0]-=F{1};\n \
    \               Arithmetic::trim(h);\n                auto part=Arithmetic::gcd(g,std::move(h));\n\
    \                if(part.size()<=1||part.size()==g.size())continue;\n        \
    \        auto rest=Arithmetic::div(std::move(g),part).first;\n               \
    \ stack.push_back(std::move(part));\n                stack.push_back(std::move(rest));\n\
    \                break;\n            }\n        }\n        std::sort(ans.begin(),ans.end());\n\
    \        return ans;\n    }\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: daily/fps/PrimeFieldPolynomialRoots.hpp
  requiredBy:
  - tests/daily_exact_structure.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-daily-prime-polynomial-roots.test.cpp
documentation_of: daily/fps/PrimeFieldPolynomialRoots.hpp
layout: document
title: "\u7D20\u4F53\u4E0A\u306E\u591A\u9805\u5F0F\u306E\u6839"
---

素体 $\mathbf F_p$ 上の非零多項式 $f$ に対して、$f(x)=0$ を満たす元を重複なしで求める。

## API

- `prime_field_polynomial_roots<P>(f,rng)`：法 `P` は素数とする（この関数は素数性を検査しない）。係数列は低次順の `vector<ModInt<P>>`。
- 根を昇順の標準剰余の `vector<uint32_t>` で返す。末尾のゼロ係数は取り除いて扱う。
  定数の非零多項式では空、不正な零多項式（空配列を含む）では `std::invalid_argument`。
- `rng` は標準の一様乱数エンジン。乱数は分割に使い、得られる根集合は正確。ただし、同じ分割候補を繰り返す乱数源などに対して終了時間は保証しない。

## 計算量

$x^p-x$ との最大公約数で一次因子だけを残す。長除算と乱択分割により次数 $N$ で期待 $O((N+1)^2\log p)$ 体演算、$O(N+1)$ 領域。これとは別に、末尾の0を取り除くため入力係数数に線形の時間がかかる。$p\le64$ では乱数を消費せず、全点を $O(p(N+1))$ 体演算で直接評価する（定数は特例処理）。

~~~cpp
#include "daily/fps/PrimeFieldPolynomialRoots.hpp"
#include <cassert>
#include <random>
int main() {
    std::mt19937_64 rng(10);
    using F=eez::daily::ModInt<101>;
    const std::vector<F> f{-1,0,1};
    auto r=eez::daily::prime_field_polynomial_roots<101>(f,rng);
    assert(r.size()==2 && r[0]==1 && r[1]==100);
}
~~~
