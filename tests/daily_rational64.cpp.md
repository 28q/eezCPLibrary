---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/fps/PadeApproximant.hpp
    title: "Pad\xE9 \u8FD1\u4F3C"
  - icon: ':warning:'
    path: daily/math/Rational64.hpp
    title: "64 \u30D3\u30C3\u30C8\u6574\u6570\u3067\u4FDD\u6301\u3059\u308B\u53B3\u5BC6\
      \u306A\u6709\u7406\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/Rational64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Rational64.hpp.html\n\
    #include <compare>\n#include <concepts>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\nclass Rational64 {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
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
    \ }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/fps/PadeApproximant.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/fps/PadeApproximant.hpp.html\n#include\
    \ <cstddef>\n#line 5 \"daily/fps/PadeApproximant.hpp\"\n#include <optional>\n\
    #include <span>\n#line 9 \"daily/fps/PadeApproximant.hpp\"\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class Field>\nstruct PadeApproximant {\n\
    \    std::vector<Field> numerator,denominator; // Low degree first; zero numerator\
    \ is empty.\n};\n\n// Find normalized Q(0)=1 with deg P<=L, deg Q<=M, and Q*f=P\
    \ mod x^(L+M+1).\ntemplate<class Field>\nstd::optional<PadeApproximant<Field>>\
    \ pade_approximant(\n        std::span<const Field> series,std::size_t L,std::size_t\
    \ M) {\n    const auto max=std::numeric_limits<std::size_t>::max();\n    if (M>max-2||L>max-2-M)\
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
    }\n\n} // namespace eez::daily\n#line 3 \"tests/daily_rational64.cpp\"\n#include\
    \ <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using U=std::uint64_t;\nusing Q=Rational64;\n\nint main() {\n    static_assert(Q(2,-4)==Q(-1,2));\n\
    \    static_assert(Q(13,6)+Q(-6,5)==Q(29,30));\n    static_assert(Q(12,35)/Q(-4,7)==Q(-3,5));\n\
    \    const I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const U max=std::numeric_limits<U>::max();\n    assert(Q(lo)-Q(lo)==Q{});\n\
    \    assert(Q(lo)/Q(lo)==Q(1));\n    assert(Q(hi,max)+Q(-hi,max)==Q{});\n    assert(Q(hi-1,max)*Q(hi,hi-1)==Q(hi,max));\n\
    \    assert(Q(max,max)==Q(1));\n    assert(Q(lo,lo)==Q(1));\n    assert(Q(lo,max)<Q(-1,2)&&Q(1,max)<Q(1,hi));\n\
    \    assert(Q(hi,2)+Q(hi,2)==Q(hi));\n    assert(Q(lo,2)+Q(lo,2)==Q(lo));\n  \
    \  assert(Q(hi,2)-Q(lo+1,2)==Q(hi));\n    assert(Q(1,max)*Q(0)==Q{});\n    try\
    \ { (void)-Q(lo);assert(false); }\n    catch (const std::overflow_error&) {}\n\
    \    try { (void)(Q(hi)+Q(1));assert(false); }\n    catch (const std::overflow_error&)\
    \ {}\n    try { (void)(Q(1,max)*Q(1,2));assert(false); }\n    catch (const std::overflow_error&)\
    \ {}\n    try { (void)(Q(1)/Q(0));assert(false); }\n    catch (const std::domain_error&)\
    \ {}\n    try { (void)Q(1,0);assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n\n    // Integration: generic exact-field Pad\xE9 succeeds over the rationals,\
    \ not just prime fields.\n    const std::vector<Q> f{Q(1),Q(2,3),Q(4,9)};\n  \
    \  const auto p=pade_approximant<Q>(f,0,1);\n    assert(p&&p->numerator==std::vector<Q>{1}&&(p->denominator==std::vector<Q>{1,Q(-2,3)}));\n\
    \n    std::mt19937 rng(699187);\n    for (int i=0;i<28000;++i) {\n        const\
    \ I a=I(rng()%100001)-50000,b=I(rng()%100001)-50000;\n        const U c=1+rng()%50000,d=1+rng()%50000;\n\
    \        const Q x(a,c),y(b,d);\n        const I p1=a*static_cast<I>(d),p2=b*static_cast<I>(c);\n\
    \        assert(x+y==Q(p1+p2,c*d));\n        assert(x-y==Q(p1-p2,c*d));\n    \
    \    assert(x*y==Q(a*b,c*d));\n        if (b) assert(x/y==Q(p1,p2));\n       \
    \ assert((x<=>y)==(p1<=>p2));\n        auto z=x;\n        z+=y;\n        assert(z==x+y);\n\
    \    }\n}\n"
  code: "#include \"../daily/math/Rational64.hpp\"\n#include \"../daily/fps/PadeApproximant.hpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ I=std::int64_t;\nusing U=std::uint64_t;\nusing Q=Rational64;\n\nint main() {\n\
    \    static_assert(Q(2,-4)==Q(-1,2));\n    static_assert(Q(13,6)+Q(-6,5)==Q(29,30));\n\
    \    static_assert(Q(12,35)/Q(-4,7)==Q(-3,5));\n    const I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const U max=std::numeric_limits<U>::max();\n    assert(Q(lo)-Q(lo)==Q{});\n\
    \    assert(Q(lo)/Q(lo)==Q(1));\n    assert(Q(hi,max)+Q(-hi,max)==Q{});\n    assert(Q(hi-1,max)*Q(hi,hi-1)==Q(hi,max));\n\
    \    assert(Q(max,max)==Q(1));\n    assert(Q(lo,lo)==Q(1));\n    assert(Q(lo,max)<Q(-1,2)&&Q(1,max)<Q(1,hi));\n\
    \    assert(Q(hi,2)+Q(hi,2)==Q(hi));\n    assert(Q(lo,2)+Q(lo,2)==Q(lo));\n  \
    \  assert(Q(hi,2)-Q(lo+1,2)==Q(hi));\n    assert(Q(1,max)*Q(0)==Q{});\n    try\
    \ { (void)-Q(lo);assert(false); }\n    catch (const std::overflow_error&) {}\n\
    \    try { (void)(Q(hi)+Q(1));assert(false); }\n    catch (const std::overflow_error&)\
    \ {}\n    try { (void)(Q(1,max)*Q(1,2));assert(false); }\n    catch (const std::overflow_error&)\
    \ {}\n    try { (void)(Q(1)/Q(0));assert(false); }\n    catch (const std::domain_error&)\
    \ {}\n    try { (void)Q(1,0);assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n\n    // Integration: generic exact-field Pad\xE9 succeeds over the rationals,\
    \ not just prime fields.\n    const std::vector<Q> f{Q(1),Q(2,3),Q(4,9)};\n  \
    \  const auto p=pade_approximant<Q>(f,0,1);\n    assert(p&&p->numerator==std::vector<Q>{1}&&(p->denominator==std::vector<Q>{1,Q(-2,3)}));\n\
    \n    std::mt19937 rng(699187);\n    for (int i=0;i<28000;++i) {\n        const\
    \ I a=I(rng()%100001)-50000,b=I(rng()%100001)-50000;\n        const U c=1+rng()%50000,d=1+rng()%50000;\n\
    \        const Q x(a,c),y(b,d);\n        const I p1=a*static_cast<I>(d),p2=b*static_cast<I>(c);\n\
    \        assert(x+y==Q(p1+p2,c*d));\n        assert(x-y==Q(p1-p2,c*d));\n    \
    \    assert(x*y==Q(a*b,c*d));\n        if (b) assert(x/y==Q(p1,p2));\n       \
    \ assert((x<=>y)==(p1<=>p2));\n        auto z=x;\n        z+=y;\n        assert(z==x+y);\n\
    \    }\n}\n"
  dependsOn:
  - daily/math/Rational64.hpp
  - daily/fps/PadeApproximant.hpp
  isVerificationFile: false
  path: tests/daily_rational64.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rational64.cpp
layout: document
redirect_from:
- /library/tests/daily_rational64.cpp
- /library/tests/daily_rational64.cpp.html
title: tests/daily_rational64.cpp
---
