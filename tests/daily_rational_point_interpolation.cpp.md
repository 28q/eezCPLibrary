---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/fps/RationalPointInterpolation.hpp
    title: "\u6709\u7406\u95A2\u6570\u306E\u70B9\u88DC\u9593"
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
  bundledCode: "#line 2 \"daily/fps/RationalPointInterpolation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/RationalPointInterpolation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Field>\nstruct RationalPointInterpolant {\n    std::vector<Field>\
    \ numerator,denominator; // Low degree first, denominator monic.\n};\n\n// Exact-field\
    \ interpolation with distinct x and degree bounds p+q<n.\ntemplate<class Field>\n\
    std::optional<RationalPointInterpolant<Field>> rational_point_interpolation(\n\
    \    std::span<const Field> x,std::span<const Field> y,std::size_t p,std::size_t\
    \ q) {\n    const auto n=x.size();\n    if (y.size()!=n||p>=n||q>=n-p) throw std::invalid_argument(\"\
    rational interpolation dimensions\");\n    using Poly=std::vector<Field>;\n  \
    \  auto trim=[](Poly& f) { while (!f.empty()&&f.back()==Field{}) f.pop_back();\
    \ };\n    auto evaluate=[](const Poly& f,const Field& a) {\n        Field value{};\n\
    \        for (std::size_t i=f.size();i>0;--i) value=value*a+f[i-1];\n        return\
    \ value;\n    };\n    Poly vanishing{Field{1}},values(n);\n    for (std::size_t\
    \ i=0;i<n;++i) {\n        const Field gap=evaluate(vanishing,x[i]);\n        if\
    \ (gap==Field{}) throw std::invalid_argument(\"repeated rational interpolation\
    \ point\");\n        const Field c=(y[i]-evaluate(values,x[i]))/gap;\n       \
    \ for (std::size_t j=0;j<=i;++j) values[j]=values[j]+vanishing[j]*c;\n       \
    \ vanishing.push_back(Field{});\n        for (std::size_t j=vanishing.size()-1;j>0;--j)\n\
    \            vanishing[j]=vanishing[j-1]-vanishing[j]*x[i];\n        vanishing[0]=Field{}-vanishing[0]*x[i];\n\
    \    }\n    trim(values);\n    if (values.empty()) return RationalPointInterpolant<Field>{{},{Field{1}}};\n\
    \    Poly prev=std::move(vanishing),r=std::move(values),prev_s,s{Field{1}};\n\
    \    while (r.size()-1>p) {\n        const Field inv=Field{1}/r.back();\n    \
    \    const auto count=prev.size()-r.size()+1;\n        Poly next_s=std::move(prev_s);\n\
    \        next_s.resize(std::max(next_s.size(),s.size()+count-1));\n        for\
    \ (std::size_t i=count;i>0;--i) {\n            const auto k=i-1;\n           \
    \ const Field a=prev[k+r.size()-1]*inv;\n            for (std::size_t j=0;j<r.size();++j)\
    \ prev[k+j]=prev[k+j]-a*r[j];\n            for (std::size_t j=0;j<s.size();++j)\
    \ next_s[k+j]=next_s[k+j]-a*s[j];\n        }\n        trim(prev);\n        if\
    \ (prev.empty()) return std::nullopt;\n        trim(next_s);\n        prev.swap(r);\n\
    \        prev_s=std::move(s);\n        s=std::move(next_s);\n    }\n    if (s.size()-1>q)\
    \ return std::nullopt;\n    for (const auto& a:x) if (evaluate(s,a)==Field{})\
    \ return std::nullopt;\n    const Field scale=Field{1}/s.back();\n    for (auto&\
    \ c:r) c=c*scale;\n    for (auto& c:s) c=c*scale;\n    return RationalPointInterpolant<Field>{std::move(r),std::move(s)};\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#include <limits>\n#line 8 \"daily/math/ExtendedGcd.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\n\
    inline Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I =\
    \ std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n    if\
    \ (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 3 \"tests/daily_rational_point_interpolation.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing eez::daily::rational_point_interpolation;\n\
    template<class F> F eval(const std::vector<F>& a,F x) {\n    F val{},power{1};\n\
    \    for (F u:a) { val+=u*power; power*=x; }\n    return val;\n}\nint pow_int(int\
    \ a,int e) { int v=1; while (e--) v*=a; return v; }\ntemplate<int M> void exhaustive()\
    \ {\n    using F=eez::daily::ModInt<M>;\n    for (int n=1;n<=std::min(M,5);++n)\
    \ {\n        std::vector<F> x(n);\n        for (int i=0;i<n;++i) x[i]=i;\n   \
    \     for (int p=0;p<n;++p) for (int q=0;q<n-p;++q) {\n            std::vector<bool>\
    \ possible(pow_int(M,n),false);\n            // Generate all rational functions\
    \ with monic bounded denominator.\n            for (int deg=0;deg<=q;++deg) for(int\
    \ j=0;j<pow_int(M,deg);++j) {\n                std::vector<F> d(deg+1,F{1}),inv(n);\n\
    \                int code=j;\n                for (int k=0;k<deg;++k) { d[k]=code%M;\
    \ code/=M; }\n                bool good=true;\n                for(int k=0;k<n;++k)\
    \ {\n                    auto v=eval(d,x[k]);\n                    if(v==F{})\
    \ { good=false; break; }\n                    inv[k]=F{1}/v;\n               \
    \ }\n                if(!good) continue;\n                for(int k=0;k<pow_int(M,p+1);++k)\
    \ {\n                    std::vector<F> a(p+1);\n                    int c=k;\n\
    \                    for(auto& v:a) { v=c%M; c/=M; }\n                    int\
    \ key=0;\n                    for(int l=n-1;l>=0;--l) key=key*M+(eval(a,x[l])*inv[l]).value();\n\
    \                    possible[key]=true;\n                }\n            }\n \
    \           for(int j=0;j<pow_int(M,n);++j) {\n                std::vector<F>\
    \ y(n);\n                int c=j;\n                for(auto& v:y) { v=c%M; c/=M;\
    \ }\n                const auto r=rational_point_interpolation<F>(x,y,p,q);\n\
    \                assert(r.has_value()==possible[j]);\n                if(!r) continue;\n\
    \                assert(r->numerator.size()<=static_cast<unsigned>(p+1) &&\n \
    \                      r->denominator.size()<=static_cast<unsigned>(q+1) &&\n\
    \                       r->denominator.back()==F{1});\n                for(int\
    \ k=0;k<n;++k) assert(eval(r->denominator,x[k])!=F{} &&\n                    eval(r->numerator,x[k])==y[k]*eval(r->denominator,x[k]));\n\
    \            }\n        }\n    }\n}\nint main() {\n    exhaustive<2>(); exhaustive<3>();\
    \ exhaustive<5>(); exhaustive<7>();\n    using F=eez::daily::ModInt<998244353>;\n\
    \    std::mt19937 rng(5916743);\n    for(int t=0;t<1200;++t) {\n        int p=rng()%15,q=rng()%15,n=p+q+1+rng()%8;\n\
    \        std::vector<F> a(p+1),b(q+1),x(n),y(n);\n        for(auto& u:a) u=rng()%41;\n\
    \        for(auto& u:b) u=rng()%41;\n        b.back()=1;\n        int point=0;\n\
    \        for(int i=0;i<n;++i) {\n            do { ++point; } while(eval(b,F{point})==F{});\n\
    \            x[i]=point;\n            y[i]=eval(a,x[i])/eval(b,x[i]);\n      \
    \  }\n        auto r=rational_point_interpolation<F>(x,y,p,q);\n        assert(r&&r->denominator.back()==F{1});\n\
    \        // Extra points verify equality of the recovered rational functions.\n\
    \        for(int i=51;i<51+p+q+1;++i)\n            assert(eval(a,F{i})*eval(r->denominator,F{i})==eval(b,F{i})*eval(r->numerator,F{i}));\n\
    \    }\n    std::vector<F> x{0,1,2}, y{1,2,2};\n    assert(!rational_point_interpolation<F>(x,y,1,1));\
    \ // A forced removable pole at x=0.\n    try { (void)rational_point_interpolation<F>(x,y,2,1);\
    \ assert(false); }\n    catch(const std::invalid_argument&) {}\n    x[0]=x[2];\n\
    \    try { (void)rational_point_interpolation<F>(x,y,0,1); assert(false); }\n\
    \    catch(const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/fps/RationalPointInterpolation.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <cassert>\n#include <random>\n\nusing eez::daily::rational_point_interpolation;\n\
    template<class F> F eval(const std::vector<F>& a,F x) {\n    F val{},power{1};\n\
    \    for (F u:a) { val+=u*power; power*=x; }\n    return val;\n}\nint pow_int(int\
    \ a,int e) { int v=1; while (e--) v*=a; return v; }\ntemplate<int M> void exhaustive()\
    \ {\n    using F=eez::daily::ModInt<M>;\n    for (int n=1;n<=std::min(M,5);++n)\
    \ {\n        std::vector<F> x(n);\n        for (int i=0;i<n;++i) x[i]=i;\n   \
    \     for (int p=0;p<n;++p) for (int q=0;q<n-p;++q) {\n            std::vector<bool>\
    \ possible(pow_int(M,n),false);\n            // Generate all rational functions\
    \ with monic bounded denominator.\n            for (int deg=0;deg<=q;++deg) for(int\
    \ j=0;j<pow_int(M,deg);++j) {\n                std::vector<F> d(deg+1,F{1}),inv(n);\n\
    \                int code=j;\n                for (int k=0;k<deg;++k) { d[k]=code%M;\
    \ code/=M; }\n                bool good=true;\n                for(int k=0;k<n;++k)\
    \ {\n                    auto v=eval(d,x[k]);\n                    if(v==F{})\
    \ { good=false; break; }\n                    inv[k]=F{1}/v;\n               \
    \ }\n                if(!good) continue;\n                for(int k=0;k<pow_int(M,p+1);++k)\
    \ {\n                    std::vector<F> a(p+1);\n                    int c=k;\n\
    \                    for(auto& v:a) { v=c%M; c/=M; }\n                    int\
    \ key=0;\n                    for(int l=n-1;l>=0;--l) key=key*M+(eval(a,x[l])*inv[l]).value();\n\
    \                    possible[key]=true;\n                }\n            }\n \
    \           for(int j=0;j<pow_int(M,n);++j) {\n                std::vector<F>\
    \ y(n);\n                int c=j;\n                for(auto& v:y) { v=c%M; c/=M;\
    \ }\n                const auto r=rational_point_interpolation<F>(x,y,p,q);\n\
    \                assert(r.has_value()==possible[j]);\n                if(!r) continue;\n\
    \                assert(r->numerator.size()<=static_cast<unsigned>(p+1) &&\n \
    \                      r->denominator.size()<=static_cast<unsigned>(q+1) &&\n\
    \                       r->denominator.back()==F{1});\n                for(int\
    \ k=0;k<n;++k) assert(eval(r->denominator,x[k])!=F{} &&\n                    eval(r->numerator,x[k])==y[k]*eval(r->denominator,x[k]));\n\
    \            }\n        }\n    }\n}\nint main() {\n    exhaustive<2>(); exhaustive<3>();\
    \ exhaustive<5>(); exhaustive<7>();\n    using F=eez::daily::ModInt<998244353>;\n\
    \    std::mt19937 rng(5916743);\n    for(int t=0;t<1200;++t) {\n        int p=rng()%15,q=rng()%15,n=p+q+1+rng()%8;\n\
    \        std::vector<F> a(p+1),b(q+1),x(n),y(n);\n        for(auto& u:a) u=rng()%41;\n\
    \        for(auto& u:b) u=rng()%41;\n        b.back()=1;\n        int point=0;\n\
    \        for(int i=0;i<n;++i) {\n            do { ++point; } while(eval(b,F{point})==F{});\n\
    \            x[i]=point;\n            y[i]=eval(a,x[i])/eval(b,x[i]);\n      \
    \  }\n        auto r=rational_point_interpolation<F>(x,y,p,q);\n        assert(r&&r->denominator.back()==F{1});\n\
    \        // Extra points verify equality of the recovered rational functions.\n\
    \        for(int i=51;i<51+p+q+1;++i)\n            assert(eval(a,F{i})*eval(r->denominator,F{i})==eval(b,F{i})*eval(r->numerator,F{i}));\n\
    \    }\n    std::vector<F> x{0,1,2}, y{1,2,2};\n    assert(!rational_point_interpolation<F>(x,y,1,1));\
    \ // A forced removable pole at x=0.\n    try { (void)rational_point_interpolation<F>(x,y,2,1);\
    \ assert(false); }\n    catch(const std::invalid_argument&) {}\n    x[0]=x[2];\n\
    \    try { (void)rational_point_interpolation<F>(x,y,0,1); assert(false); }\n\
    \    catch(const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/fps/RationalPointInterpolation.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_rational_point_interpolation.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rational_point_interpolation.cpp
layout: document
redirect_from:
- /library/tests/daily_rational_point_interpolation.cpp
- /library/tests/daily_rational_point_interpolation.cpp.html
title: tests/daily_rational_point_interpolation.cpp
---
