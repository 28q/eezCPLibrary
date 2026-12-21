---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/DualNumber.hpp
    title: "\u53CC\u5BFE\u6570\u306B\u3088\u308B\u524D\u5411\u304D\u81EA\u52D5\u5FAE\
      \u5206"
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
  bundledCode: "#line 2 \"daily/math/DualNumber.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/DualNumber.hpp.html\n\
    #include <array>\n#include <cmath>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\n// First-order forward automatic differentiation with N independent tangent\
    \ directions.\ntemplate<class T,std::size_t N=1>\nclass DualNumber {\npublic:\n\
    \    using Gradient=std::array<T,N>;\n\nprivate:\n    T value_{};\n    Gradient\
    \ tangent_{};\n\n    static DualNumber chain(const DualNumber& a,T value,const\
    \ T& derivative) {\n        Gradient out{};\n        for (std::size_t i=0;i<N;++i)\
    \ out[i]=derivative*a.tangent_[i];\n        return {std::move(value),std::move(out)};\n\
    \    }\n\npublic:\n    DualNumber()=default;\n    DualNumber(T value,Gradient\
    \ tangent={}):value_(std::move(value)),tangent_(std::move(tangent)) {}\n\n   \
    \ static DualNumber variable(T value,std::size_t direction=0) {\n        if (direction>=N)\
    \ throw std::out_of_range(\"dual-number direction\");\n        Gradient out{};\n\
    \        out[direction]=T{1};\n        return {std::move(value),std::move(out)};\n\
    \    }\n\n    const T& value() const noexcept { return value_; }\n    const Gradient&\
    \ gradient() const noexcept { return tangent_; }\n\n    DualNumber operator-()\
    \ const {\n        Gradient out{};\n        for (std::size_t i=0;i<N;++i) out[i]=T{}-tangent_[i];\n\
    \        return {T{}-value_,std::move(out)};\n    }\n\n    friend DualNumber operator+(const\
    \ DualNumber& a,const DualNumber& b) {\n        Gradient out{};\n        for (std::size_t\
    \ i=0;i<N;++i) out[i]=a.tangent_[i]+b.tangent_[i];\n        return {a.value_+b.value_,std::move(out)};\n\
    \    }\n    friend DualNumber operator-(const DualNumber& a,const DualNumber&\
    \ b) {\n        Gradient out{};\n        for (std::size_t i=0;i<N;++i) out[i]=a.tangent_[i]-b.tangent_[i];\n\
    \        return {a.value_-b.value_,std::move(out)};\n    }\n    friend DualNumber\
    \ operator*(const DualNumber& a,const DualNumber& b) {\n        Gradient out{};\n\
    \        for (std::size_t i=0;i<N;++i)\n            out[i]=a.tangent_[i]*b.value_+a.value_*b.tangent_[i];\n\
    \        return {a.value_*b.value_,std::move(out)};\n    }\n    friend DualNumber\
    \ operator/(const DualNumber& a,const DualNumber& b) {\n        const T quotient=a.value_/b.value_;\n\
    \        Gradient out{};\n        for (std::size_t i=0;i<N;++i) out[i]=(a.tangent_[i]-quotient*b.tangent_[i])/b.value_;\n\
    \        return {quotient,std::move(out)};\n    }\n\n    DualNumber& operator+=(const\
    \ DualNumber& b) { return *this=*this+b; }\n    DualNumber& operator-=(const DualNumber&\
    \ b) { return *this=*this-b; }\n    DualNumber& operator*=(const DualNumber& b)\
    \ { return *this=*this*b; }\n    DualNumber& operator/=(const DualNumber& b) {\
    \ return *this=*this/b; }\n\n    template<std::unsigned_integral U> requires (sizeof(U)<=sizeof(std::uint64_t))\n\
    \    friend DualNumber integer_power(DualNumber a,U exponent) {\n        std::uint64_t\
    \ n=exponent;\n        DualNumber out(T{1});\n        for (;n;n>>=1) {\n     \
    \       if (n&1) out*=a;\n            if (n>1) a*=a;\n        }\n        return\
    \ out;\n    }\n    friend DualNumber integer_power(DualNumber a,std::int64_t exponent)\
    \ {\n        using U=std::uint64_t;\n        U n=static_cast<U>(exponent);\n \
    \       if (exponent<0) { a=DualNumber(T{1})/a;n=U{0}-n; }\n        return integer_power(std::move(a),n);\n\
    \    }\n\n    friend DualNumber sin(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        return chain(a,std::sin(a.value_),std::cos(a.value_));\n    }\n \
    \   friend DualNumber cos(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        return chain(a,std::cos(a.value_),-std::sin(a.value_));\n    }\n\
    \    friend DualNumber tan(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        const T v=std::tan(a.value_);\n        return chain(a,v,T{1}+v*v);\n\
    \    }\n    friend DualNumber exp(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        const T v=std::exp(a.value_);\n        return chain(a,v,v);\n   \
    \ }\n    friend DualNumber expm1(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        return chain(a,std::expm1(a.value_),std::exp(a.value_));\n    }\n\
    \    friend DualNumber log(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        return chain(a,std::log(a.value_),T{1}/a.value_);\n    }\n    friend\
    \ DualNumber log1p(const DualNumber& a) requires std::floating_point<T> {\n  \
    \      return chain(a,std::log1p(a.value_),T{1}/(T{1}+a.value_));\n    }\n   \
    \ friend DualNumber sqrt(const DualNumber& a) requires std::floating_point<T>\
    \ {\n        const T v=std::sqrt(a.value_);\n        return chain(a,v,T{0.5}/v);\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\n#line 2 \"\
    daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 3 \"tests/daily_dual_number.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#line 6 \"tests/daily_dual_number.cpp\"\
    \n#include <random>\n\nusing namespace eez::daily;\nusing R=long double;\n\nstatic\
    \ bool close(R a,R b) {\n    return std::abs(a-b)<3e-13L*std::max({1.L,std::abs(a),std::abs(b)});\n\
    }\n\nint main() {\n    std::mt19937 rng(484574);\n    using D=DualNumber<R,3>;\n\
    \    for (int j=0;j<5000;++j) {\n        const R x=(int(rng()%2001)-1000)/1300.L;\n\
    \        const R y=(1+rng()%1300)/1000.L;\n        const R z=(1+rng()%1300)/1000.L;\n\
    \        const D a=D::variable(x,0),b=D::variable(y,1),c=D::variable(z,2);\n \
    \       const auto v=integer_power(a,3)*b+sin(a*c)+exp(a*b)+b/c+sqrt(c)+log1p(b);\n\
    \        const R ex=std::exp(x*y),co=std::cos(x*z),rt=std::sqrt(z);\n        const\
    \ R expected=x*x*x*y+std::sin(x*z)+ex+y/z+rt+std::log1p(y);\n        assert(close(v.value(),expected));\n\
    \        assert(close(v.gradient()[0],3*x*x*y+z*co+y*ex));\n        assert(close(v.gradient()[1],x*x*x+x*ex+1/z+1/(1+y)));\n\
    \        assert(close(v.gradient()[2],x*co-y/(z*z)+1/(2*rt)));\n        const\
    \ auto u=cos(a)-tan(a)+expm1(b)+log(b)+integer_power(c,-3);\n        const R t=std::tan(x);\n\
    \        assert(close(u.value(),std::cos(x)-t+std::expm1(y)+std::log(y)+1/(z*z*z)));\n\
    \        assert(close(u.gradient()[0],-std::sin(x)-1-t*t));\n        assert(close(u.gradient()[1],std::exp(y)+1/y));\n\
    \        assert(close(u.gradient()[2],-3/(z*z*z*z)));\n    }\n    using F=ModInt<998244353>;\n\
    \    using A=DualNumber<F,2>;\n    for (int j=0;j<4000;++j) {\n        const F\
    \ x(rng()),y(1+rng()%1000000);\n        auto a=A::variable(x,0);\n        const\
    \ auto b=A::variable(y,1);\n        auto power=integer_power(a,7);\n        a+=b;\n\
    \        a*=a;\n        power/=b;\n        const auto q=power+a;\n        assert(q.value()==x.pow(7)/y+(x+y)*(x+y));\n\
    \        assert(q.gradient()[0]==F(7)*x.pow(6)/y+F(2)*(x+y));\n        assert(q.gradient()[1]==F(0)-x.pow(7)/(y*y)+F(2)*(x+y));\n\
    \    }\n    const D one=D::variable(1,1);\n    const auto min=std::numeric_limits<std::int64_t>::min();\n\
    \    assert(integer_power(one,min).gradient()[1]==static_cast<R>(min));\n    const\
    \ auto maximum=std::numeric_limits<std::uint64_t>::max();\n    assert(integer_power(one,maximum).gradient()[1]==static_cast<R>(maximum));\n\
    \    const auto zero=integer_power(D::variable(0,0),0);\n    assert(zero.value()==1&&zero.gradient()==D::Gradient{});\n\
    \    const D parameter(2,{3,4,5});\n    assert((R{4}*parameter-1).value()==7&&(R{4}*parameter-1).gradient()[1]==16);\n\
    \    try { (void)D::variable(1,3);assert(false); }\n    catch (const std::out_of_range&)\
    \ {}\n}\n"
  code: "#include \"../daily/math/DualNumber.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <limits>\n#include <random>\n\
    \nusing namespace eez::daily;\nusing R=long double;\n\nstatic bool close(R a,R\
    \ b) {\n    return std::abs(a-b)<3e-13L*std::max({1.L,std::abs(a),std::abs(b)});\n\
    }\n\nint main() {\n    std::mt19937 rng(484574);\n    using D=DualNumber<R,3>;\n\
    \    for (int j=0;j<5000;++j) {\n        const R x=(int(rng()%2001)-1000)/1300.L;\n\
    \        const R y=(1+rng()%1300)/1000.L;\n        const R z=(1+rng()%1300)/1000.L;\n\
    \        const D a=D::variable(x,0),b=D::variable(y,1),c=D::variable(z,2);\n \
    \       const auto v=integer_power(a,3)*b+sin(a*c)+exp(a*b)+b/c+sqrt(c)+log1p(b);\n\
    \        const R ex=std::exp(x*y),co=std::cos(x*z),rt=std::sqrt(z);\n        const\
    \ R expected=x*x*x*y+std::sin(x*z)+ex+y/z+rt+std::log1p(y);\n        assert(close(v.value(),expected));\n\
    \        assert(close(v.gradient()[0],3*x*x*y+z*co+y*ex));\n        assert(close(v.gradient()[1],x*x*x+x*ex+1/z+1/(1+y)));\n\
    \        assert(close(v.gradient()[2],x*co-y/(z*z)+1/(2*rt)));\n        const\
    \ auto u=cos(a)-tan(a)+expm1(b)+log(b)+integer_power(c,-3);\n        const R t=std::tan(x);\n\
    \        assert(close(u.value(),std::cos(x)-t+std::expm1(y)+std::log(y)+1/(z*z*z)));\n\
    \        assert(close(u.gradient()[0],-std::sin(x)-1-t*t));\n        assert(close(u.gradient()[1],std::exp(y)+1/y));\n\
    \        assert(close(u.gradient()[2],-3/(z*z*z*z)));\n    }\n    using F=ModInt<998244353>;\n\
    \    using A=DualNumber<F,2>;\n    for (int j=0;j<4000;++j) {\n        const F\
    \ x(rng()),y(1+rng()%1000000);\n        auto a=A::variable(x,0);\n        const\
    \ auto b=A::variable(y,1);\n        auto power=integer_power(a,7);\n        a+=b;\n\
    \        a*=a;\n        power/=b;\n        const auto q=power+a;\n        assert(q.value()==x.pow(7)/y+(x+y)*(x+y));\n\
    \        assert(q.gradient()[0]==F(7)*x.pow(6)/y+F(2)*(x+y));\n        assert(q.gradient()[1]==F(0)-x.pow(7)/(y*y)+F(2)*(x+y));\n\
    \    }\n    const D one=D::variable(1,1);\n    const auto min=std::numeric_limits<std::int64_t>::min();\n\
    \    assert(integer_power(one,min).gradient()[1]==static_cast<R>(min));\n    const\
    \ auto maximum=std::numeric_limits<std::uint64_t>::max();\n    assert(integer_power(one,maximum).gradient()[1]==static_cast<R>(maximum));\n\
    \    const auto zero=integer_power(D::variable(0,0),0);\n    assert(zero.value()==1&&zero.gradient()==D::Gradient{});\n\
    \    const D parameter(2,{3,4,5});\n    assert((R{4}*parameter-1).value()==7&&(R{4}*parameter-1).gradient()[1]==16);\n\
    \    try { (void)D::variable(1,3);assert(false); }\n    catch (const std::out_of_range&)\
    \ {}\n}\n"
  dependsOn:
  - daily/math/DualNumber.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_dual_number.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dual_number.cpp
layout: document
redirect_from:
- /library/tests/daily_dual_number.cpp
- /library/tests/daily_dual_number.cpp.html
title: tests/daily_dual_number.cpp
---
