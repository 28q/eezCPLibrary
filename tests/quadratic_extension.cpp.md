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
  bundledCode: "#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 2 \"daily/math/QuadraticExtension.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtension.hpp.html\n\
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
    \ *this = *this/y; }\n};\n}  // namespace eez::daily\n#line 3 \"tests/quadratic_extension.cpp\"\
    \n#include <array>\n#include <cassert>\n#line 8 \"tests/quadratic_extension.cpp\"\
    \n#include <type_traits>\n\nnamespace {\nusing Matrix = std::array<int,4>;\ntemplate<int\
    \ P> int mod(int x) { return (x%P + P)%P; }\ntemplate<int P> Matrix product(Matrix\
    \ x, Matrix y) {\n    Matrix z{};\n    for (int i=0;i<2;i++) for (int j=0;j<2;j++)\
    \ for (int k=0;k<2;k++)\n        z[2*i+j] = mod<P>(z[2*i+j] + x[2*i+k]*y[2*k+j]);\n\
    \    return z;\n}\ntemplate<int P> Matrix power(Matrix x, std::uint64_t n) {\n\
    \    Matrix z{1,0,0,1};\n    while(n) { if(n&1) z=product<P>(z,x); n>>=1; x=product<P>(x,x);\
    \ }\n    return z;\n}\n\ntemplate<int P, int D> void check() {\n    using F=eez::daily::ModInt<P>;\n\
    \    using Q=eez::daily::QuadraticExtension<F,D>;\n    const Matrix I{1,0,0,1};\n\
    \    // Multiplication acts on the coefficient column in the basis (1,u).\n  \
    \  auto matrix = [](Q x) -> Matrix {\n        auto a=static_cast<int>(x.a.value()),\
    \ b=static_cast<int>(x.b.value());\n        return {a,mod<P>(D*b),b,a};\n    };\n\
    \    auto u=Q::generator();\n    assert(u==Q(0,1) && u*u==Q(F(D)));\n    assert(Q()==Q(0,0));\n\
    \    for(int a=0;a<P;a++) for(int b=0;b<P;b++) {\n        Q x(a,b);\n        auto\
    \ X=matrix(x);\n        assert(x.conjugate()==Q(a,-b));\n        assert(x.conjugate().conjugate()==x);\n\
    \        assert(x.trace()==F(X[0]+X[3]));\n        assert(x.norm()==F(X[0]*X[3]-X[1]*X[2]));\n\
    \        assert(matrix(x.square()) == product<P>(X,X));\n        auto xx=x; xx*=xx;\n\
    \        assert(xx==x.square());\n        auto inv=x.try_inverse();\n        int\
    \ witnesses=0;\n        for(int c=0;c<P;c++) for(int d=0;d<P;d++) {\n        \
    \    Q y(c,d);\n            auto M=product<P>(X,matrix(y));\n            assert(matrix(x*y)==M);\n\
    \            if(M==I) { assert(inv && *inv==y); ++witnesses; }\n            assert(x+y==Q(a+c,b+d)\
    \ && x-y==Q(a-c,b-d));\n            auto t=x; t+=y; t-=y; assert(t==x);\n    \
    \        if(inv) {\n                auto z=y; z/=x;\n                assert(z*x==y\
    \ && z==y/x);\n            }\n        }\n        assert(witnesses==static_cast<int>(inv.has_value()));\n\
    \        if (!inv) {\n            auto t=Q(1);\n            bool threw=false;\n\
    \            try { t/=x; } catch(const std::domain_error&) { threw=true; }\n \
    \           assert(threw && t==Q(1));\n        }\n        for (auto e: std::array<std::uint64_t,7>{0,1,2,3,43,101,std::numeric_limits<std::uint64_t>::max()})\n\
    \            assert(matrix(x.pow(e))==power<P>(X,e));\n    }\n}\n}\nint main()\
    \ {\n    check<3,0>(); check<3,1>(); check<3,-1>();\n    check<5,2>(); check<5,-1>();\
    \ check<5,-5>();\n    check<7,3>(); check<7,1>(); check<7,0>();\n    check<11,9>();\
    \ check<11,-2>();\n    using F=eez::daily::ModInt<7>;\n    using Q=eez::daily::QuadraticExtension<F,3>;\n\
    \    static_assert(std::is_trivially_copyable_v<Q>);\n    static_assert(Q(2,1).pow(3)==Q(26,15));\n\
    \    using Large=eez::daily::QuadraticExtension<F,std::numeric_limits<std::int64_t>::min()>;\n\
    \    assert(Large::generator().square()==Large(F(std::numeric_limits<std::int64_t>::min())));\n\
    }\n"
  code: "#include \"../daily/math/ModInt.hpp\"\n#include \"../daily/math/QuadraticExtension.hpp\"\
    \n#include <array>\n#include <cassert>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <type_traits>\n\nnamespace {\nusing Matrix = std::array<int,4>;\n\
    template<int P> int mod(int x) { return (x%P + P)%P; }\ntemplate<int P> Matrix\
    \ product(Matrix x, Matrix y) {\n    Matrix z{};\n    for (int i=0;i<2;i++) for\
    \ (int j=0;j<2;j++) for (int k=0;k<2;k++)\n        z[2*i+j] = mod<P>(z[2*i+j]\
    \ + x[2*i+k]*y[2*k+j]);\n    return z;\n}\ntemplate<int P> Matrix power(Matrix\
    \ x, std::uint64_t n) {\n    Matrix z{1,0,0,1};\n    while(n) { if(n&1) z=product<P>(z,x);\
    \ n>>=1; x=product<P>(x,x); }\n    return z;\n}\n\ntemplate<int P, int D> void\
    \ check() {\n    using F=eez::daily::ModInt<P>;\n    using Q=eez::daily::QuadraticExtension<F,D>;\n\
    \    const Matrix I{1,0,0,1};\n    // Multiplication acts on the coefficient column\
    \ in the basis (1,u).\n    auto matrix = [](Q x) -> Matrix {\n        auto a=static_cast<int>(x.a.value()),\
    \ b=static_cast<int>(x.b.value());\n        return {a,mod<P>(D*b),b,a};\n    };\n\
    \    auto u=Q::generator();\n    assert(u==Q(0,1) && u*u==Q(F(D)));\n    assert(Q()==Q(0,0));\n\
    \    for(int a=0;a<P;a++) for(int b=0;b<P;b++) {\n        Q x(a,b);\n        auto\
    \ X=matrix(x);\n        assert(x.conjugate()==Q(a,-b));\n        assert(x.conjugate().conjugate()==x);\n\
    \        assert(x.trace()==F(X[0]+X[3]));\n        assert(x.norm()==F(X[0]*X[3]-X[1]*X[2]));\n\
    \        assert(matrix(x.square()) == product<P>(X,X));\n        auto xx=x; xx*=xx;\n\
    \        assert(xx==x.square());\n        auto inv=x.try_inverse();\n        int\
    \ witnesses=0;\n        for(int c=0;c<P;c++) for(int d=0;d<P;d++) {\n        \
    \    Q y(c,d);\n            auto M=product<P>(X,matrix(y));\n            assert(matrix(x*y)==M);\n\
    \            if(M==I) { assert(inv && *inv==y); ++witnesses; }\n            assert(x+y==Q(a+c,b+d)\
    \ && x-y==Q(a-c,b-d));\n            auto t=x; t+=y; t-=y; assert(t==x);\n    \
    \        if(inv) {\n                auto z=y; z/=x;\n                assert(z*x==y\
    \ && z==y/x);\n            }\n        }\n        assert(witnesses==static_cast<int>(inv.has_value()));\n\
    \        if (!inv) {\n            auto t=Q(1);\n            bool threw=false;\n\
    \            try { t/=x; } catch(const std::domain_error&) { threw=true; }\n \
    \           assert(threw && t==Q(1));\n        }\n        for (auto e: std::array<std::uint64_t,7>{0,1,2,3,43,101,std::numeric_limits<std::uint64_t>::max()})\n\
    \            assert(matrix(x.pow(e))==power<P>(X,e));\n    }\n}\n}\nint main()\
    \ {\n    check<3,0>(); check<3,1>(); check<3,-1>();\n    check<5,2>(); check<5,-1>();\
    \ check<5,-5>();\n    check<7,3>(); check<7,1>(); check<7,0>();\n    check<11,9>();\
    \ check<11,-2>();\n    using F=eez::daily::ModInt<7>;\n    using Q=eez::daily::QuadraticExtension<F,3>;\n\
    \    static_assert(std::is_trivially_copyable_v<Q>);\n    static_assert(Q(2,1).pow(3)==Q(26,15));\n\
    \    using Large=eez::daily::QuadraticExtension<F,std::numeric_limits<std::int64_t>::min()>;\n\
    \    assert(Large::generator().square()==Large(F(std::numeric_limits<std::int64_t>::min())));\n\
    }\n"
  dependsOn:
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  - daily/math/QuadraticExtension.hpp
  isVerificationFile: false
  path: tests/quadratic_extension.cpp
  requiredBy: []
  timestamp: '2026-12-22 03:23:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/quadratic_extension.cpp
layout: document
redirect_from:
- /library/tests/quadratic_extension.cpp
- /library/tests/quadratic_extension.cpp.html
title: tests/quadratic_extension.cpp
---
