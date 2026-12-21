---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/Montgomery64.hpp
    title: "64 \u30D3\u30C3\u30C8\u5947\u6570\u6CD5\u306E Montgomery \u7B97\u8853"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/Montgomery64.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/Montgomery64.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\nclass Montgomery64 {\n    using U=std::uint64_t;\n    struct Wide { U hi,lo;\
    \ };\n    U m_,neg_inverse_=1,radix2_=0,one_=0;\n\n    static constexpr Wide wide_product(U\
    \ x,U y) noexcept {\n        const U x0=static_cast<std::uint32_t>(x),y0=static_cast<std::uint32_t>(y);\n\
    \        const U z=x0*y0,t=(x>>32)*y0+(z>>32);\n        const U s=x0*(y>>32)+static_cast<std::uint32_t>(t);\n\
    \        return {(x>>32)*(y>>32)+(t>>32)+(s>>32),(s<<32)|static_cast<std::uint32_t>(z)};\n\
    \    }\n\n    constexpr U reduce(Wide x) const noexcept {\n        const auto\
    \ offset=wide_product(x.lo*neg_inverse_,m_);\n        const bool carry=x.lo+offset.lo<x.lo;\n\
    \        const U hi=x.hi+offset.hi;\n        const U raw=hi+carry;\n        //\
    \ The quotient of (x + offset) by 2^64 can be 65 bits for large m.\n        const\
    \ bool overflow=hi<x.hi||raw<hi;\n        return overflow||raw>=m_?raw-m_:raw;\n\
    \    }\n\n    constexpr U add_raw(U a,U b) const noexcept { return a>=m_-b?a-(m_-b):a+b;\
    \ }\n\npublic:\n    class Residue {\n        U data_=0;\n        explicit constexpr\
    \ Residue(U x):data_(x) {}\n        friend class Montgomery64;\n    public:\n\
    \        constexpr Residue()=default;\n        friend constexpr bool operator==(Residue,Residue)=default;\n\
    \    };\n\n    explicit constexpr Montgomery64(U modulus):m_(modulus) {\n    \
    \    if (!(m_&1)) throw std::invalid_argument(\"Montgomery modulus must be positive\
    \ and odd\");\n        U inverse=1;\n        for (unsigned i=0;i<6;++i) inverse*=2-m_*inverse;\n\
    \        neg_inverse_=U{0}-inverse;\n        one_=(U{0}-m_)%m_;\n        radix2_=one_;\n\
    \        for (unsigned i=0;i<64;++i) radix2_=add_raw(radix2_,radix2_);\n    }\n\
    \n    constexpr U modulus() const noexcept { return m_; }\n    constexpr Residue\
    \ one() const noexcept { return Residue(one_); }\n\n    // Only combine residues\
    \ made for the same modulus.\n    constexpr Residue encode(U x) const noexcept\
    \ { return Residue(reduce(wide_product(x%m_,radix2_))); }\n    constexpr Residue\
    \ encode_signed(std::int64_t x) const noexcept {\n        const auto u=static_cast<U>(x);\n\
    \        if (x>=0) return encode(u);\n        const auto v=(U{0}-u)%m_;\n    \
    \    return encode(v?m_-v:0);\n    }\n    constexpr U decode(Residue x) const\
    \ noexcept { return reduce({0,x.data_}); }\n\n    constexpr Residue add(Residue\
    \ a,Residue b) const noexcept {\n        return Residue(add_raw(a.data_,b.data_));\n\
    \    }\n    constexpr Residue subtract(Residue a,Residue b) const noexcept {\n\
    \        return Residue(a.data_>=b.data_?a.data_-b.data_:m_-(b.data_-a.data_));\n\
    \    }\n    constexpr Residue multiply(Residue a,Residue b) const noexcept {\n\
    \        return Residue(reduce(wide_product(a.data_,b.data_)));\n    }\n\n   \
    \ constexpr Residue power(Residue a,U exponent) const noexcept {\n        auto\
    \ r=one();\n        for (;exponent;exponent>>=1,a=multiply(a,a))\n           \
    \ if (exponent&1) r=multiply(r,a);\n        return r;\n    }\n\n    constexpr\
    \ std::optional<Residue> inverse(Residue a) const noexcept {\n        U x=m_,y=decode(a);\n\
    \        Residue p{},q=one();\n        while (y) {\n            const auto quotient=x/y,rem=x%y;\n\
    \            const auto next=subtract(p,multiply(encode(quotient),q));\n     \
    \       x=y;y=rem;p=q;q=next;\n        }\n        if (x!=1) return std::nullopt;\n\
    \        return p;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_montgomery64.cpp\"\
    \n#include <cassert>\n#include <limits>\n#include <numeric>\n#include <random>\n\
    \nusing namespace eez::daily;\nusing U=std::uint64_t;\n\nint main() {\n    static_assert(Montgomery64(9).decode(*Montgomery64(9).inverse(Montgomery64(9).encode(2)))==5);\n\
    \    for (U mod=1;mod<210;mod+=2) {\n        const Montgomery64 ctx(mod);\n  \
    \      for (U a=0;a<mod;++a) {\n            const auto x=ctx.encode(a);\n    \
    \        assert(ctx.decode(x)==a);\n            const auto inv=ctx.inverse(x);\n\
    \            assert(bool(inv)==(std::gcd(a,mod)==1));\n            if (inv) assert(ctx.decode(*inv)*a%mod==1%mod);\n\
    \            for (U b=0;b<mod;++b) {\n                const auto y=ctx.encode(b);\n\
    \                assert(ctx.decode(ctx.add(x,y))==(a+b)%mod);\n              \
    \  assert(ctx.decode(ctx.subtract(x,y))==(a+mod-b)%mod);\n                assert(ctx.decode(ctx.multiply(x,y))==a*b%mod);\n\
    \            }\n        }\n    }\n    std::mt19937_64 rng(7084034);\n    const\
    \ auto reference_add=[](U a,U b,U m) {\n        // Independent wrap-aware formulation\
    \ for already reduced arguments.\n        const U s=a+b;\n        if (s<a) return\
    \ s+(U{0}-m);\n        return s%m;\n    };\n    for (int z=0;z<21000;++z) {\n\
    \        const U m=rng()|1,a=rng(),b=rng(),k=rng()%173;\n        const Montgomery64\
    \ ctx(m);\n        const auto x=ctx.encode(a),y=ctx.encode(b);\n        const\
    \ auto mul=[&](U a0,U b0) {\n            U c=0;\n            for (a0%=m,b0%=m;b0;b0>>=1,a0=reference_add(a0,a0,m))\n\
    \                if (b0&1) c=reference_add(c,a0,m);\n            return c;\n \
    \       };\n        assert(ctx.decode(ctx.multiply(x,y))==mul(a,b));\n       \
    \ U expected=1%m;\n        for (U i=0;i<k;++i) expected=mul(expected,a);\n   \
    \     assert(ctx.decode(ctx.power(x,k))==expected);\n        const auto inv=ctx.inverse(y);\n\
    \        assert(bool(inv)==(std::gcd(b,m)==1));\n        if (inv) assert(mul(b,ctx.decode(*inv))==1%m);\n\
    \    }\n    const U max=std::numeric_limits<U>::max();\n    const Montgomery64\
    \ full(max);\n    const auto a=full.encode(max-1),b=full.encode(U{1}<<63);\n \
    \   assert(full.decode(full.multiply(a,a))==1);\n    assert(full.decode(full.multiply(b,full.encode(2)))==1);\n\
    \    assert(full.decode(full.encode_signed(std::numeric_limits<std::int64_t>::min()))==(U{1}<<63)-1);\n\
    \    assert(!full.inverse(full.encode(3)));\n    try { (void)Montgomery64(0);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)Montgomery64(2);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/math/Montgomery64.hpp\"\n#include <cassert>\n#include\
    \ <limits>\n#include <numeric>\n#include <random>\n\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\n\nint main() {\n    static_assert(Montgomery64(9).decode(*Montgomery64(9).inverse(Montgomery64(9).encode(2)))==5);\n\
    \    for (U mod=1;mod<210;mod+=2) {\n        const Montgomery64 ctx(mod);\n  \
    \      for (U a=0;a<mod;++a) {\n            const auto x=ctx.encode(a);\n    \
    \        assert(ctx.decode(x)==a);\n            const auto inv=ctx.inverse(x);\n\
    \            assert(bool(inv)==(std::gcd(a,mod)==1));\n            if (inv) assert(ctx.decode(*inv)*a%mod==1%mod);\n\
    \            for (U b=0;b<mod;++b) {\n                const auto y=ctx.encode(b);\n\
    \                assert(ctx.decode(ctx.add(x,y))==(a+b)%mod);\n              \
    \  assert(ctx.decode(ctx.subtract(x,y))==(a+mod-b)%mod);\n                assert(ctx.decode(ctx.multiply(x,y))==a*b%mod);\n\
    \            }\n        }\n    }\n    std::mt19937_64 rng(7084034);\n    const\
    \ auto reference_add=[](U a,U b,U m) {\n        // Independent wrap-aware formulation\
    \ for already reduced arguments.\n        const U s=a+b;\n        if (s<a) return\
    \ s+(U{0}-m);\n        return s%m;\n    };\n    for (int z=0;z<21000;++z) {\n\
    \        const U m=rng()|1,a=rng(),b=rng(),k=rng()%173;\n        const Montgomery64\
    \ ctx(m);\n        const auto x=ctx.encode(a),y=ctx.encode(b);\n        const\
    \ auto mul=[&](U a0,U b0) {\n            U c=0;\n            for (a0%=m,b0%=m;b0;b0>>=1,a0=reference_add(a0,a0,m))\n\
    \                if (b0&1) c=reference_add(c,a0,m);\n            return c;\n \
    \       };\n        assert(ctx.decode(ctx.multiply(x,y))==mul(a,b));\n       \
    \ U expected=1%m;\n        for (U i=0;i<k;++i) expected=mul(expected,a);\n   \
    \     assert(ctx.decode(ctx.power(x,k))==expected);\n        const auto inv=ctx.inverse(y);\n\
    \        assert(bool(inv)==(std::gcd(b,m)==1));\n        if (inv) assert(mul(b,ctx.decode(*inv))==1%m);\n\
    \    }\n    const U max=std::numeric_limits<U>::max();\n    const Montgomery64\
    \ full(max);\n    const auto a=full.encode(max-1),b=full.encode(U{1}<<63);\n \
    \   assert(full.decode(full.multiply(a,a))==1);\n    assert(full.decode(full.multiply(b,full.encode(2)))==1);\n\
    \    assert(full.decode(full.encode_signed(std::numeric_limits<std::int64_t>::min()))==(U{1}<<63)-1);\n\
    \    assert(!full.inverse(full.encode(3)));\n    try { (void)Montgomery64(0);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    try { (void)Montgomery64(2);assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/math/Montgomery64.hpp
  isVerificationFile: false
  path: tests/daily_montgomery64.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_montgomery64.cpp
layout: document
redirect_from:
- /library/tests/daily_montgomery64.cpp
- /library/tests/daily_montgomery64.cpp.html
title: tests/daily_montgomery64.cpp
---
