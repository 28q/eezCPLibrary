---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/PolynomialProductMany.hpp
    title: "\u591A\u9805\u5F0F\u5217\u306E\u4E00\u62EC\u7A4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/product_of_polynomial_sequence
    links:
    - https://judge.yosupo.jp/problem/product_of_polynomial_sequence
  bundledCode: "#line 1 \"verify/verify-yosupo-fps/yosupo-daily-polynomial-product-many.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/product_of_polynomial_sequence\"\
    \n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    using usize = std::size_t;\ninline constexpr u32 mod = 998244353;\ninline constexpr\
    \ usize max_size = usize{1} << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n\
    \    constexpr mint() = default;\n    template<std::integral T> requires (sizeof(T)\
    \ <= sizeof(u64))\n    constexpr mint(T v) {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            auto r = static_cast<std::int64_t>(v) % mod;\n            x =\
    \ static_cast<u32>(r < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
    \ % mod);\n    }\n    constexpr u32 val() const { return x; }\n    constexpr mint&\
    \ operator+=(mint b) { x += b.x; if (x >= mod) x -= mod; return *this; }\n   \
    \ constexpr mint& operator-=(mint b) { x += mod - b.x; if (x >= mod) x -= mod;\
    \ return *this; }\n    constexpr mint& operator*=(mint b) { x = static_cast<u32>(u64{x}\
    \ * b.x % mod); return *this; }\n    friend constexpr mint operator+(mint a, mint\
    \ b) { return a += b; }\n    friend constexpr mint operator-(mint a, mint b) {\
    \ return a -= b; }\n    friend constexpr mint operator*(mint a, mint b) { return\
    \ a *= b; }\n    friend constexpr bool operator==(mint, mint) = default;\n   \
    \ constexpr mint operator-() const { return mint{} - *this; }\n    constexpr mint\
    \ pow(u64 n) const {\n        mint a = *this, r = 1;\n        for (; n; n >>=\
    \ 1, a *= a) if (n & 1) r *= a;\n        return r;\n    }\n    constexpr mint\
    \ inv() const {\n        if (!x) throw std::domain_error(\"inverse of zero\");\n\
    \        return pow(mod - 2);\n    }\n};\n\nnamespace detail {\n// DIF forward\
    \ and DIT inverse: internal bit-reversed order, no permutation pass.\ntemplate<bool\
    \ inverse> void transform(std::span<mint> a) {\n    const usize n = a.size();\n\
    \    for (usize len = inverse ? 2 : n; len >= 2 && len <= n; len = inverse ? len\
    \ * 2 : len / 2) {\n        const usize h = len / 2;\n        const mint step\
    \ = mint{3}.pow(inverse ? mod - 1 - (mod - 1) / len : (mod - 1) / len);\n    \
    \    for (usize i = 0; i < n; i += len) {\n            mint w = 1;\n         \
    \   for (usize j = 0; j < h; ++j, w *= step) {\n                const mint x =\
    \ a[i+j], y = a[i+j+h];\n                if constexpr (inverse) {\n          \
    \          a[i+j] = x + y*w; a[i+j+h] = x - y*w;\n                } else {\n \
    \                   a[i+j] = x + y; a[i+j+h] = (x - y)*w;\n                }\n\
    \            }\n        }\n    }\n    if constexpr (inverse) {\n        const\
    \ mint scale = mint{n}.inv();\n        for (auto& x : a) x *= scale;\n    }\n\
    }\n}\n\ninline std::vector<mint> convolution(std::span<const mint> a, std::span<const\
    \ mint> b) {\n    if (a.empty() || b.empty()) return {};\n    if (b.size() > max_size\
    \ || a.size() > max_size - b.size() + 1)\n        throw std::length_error(\"daily\
    \ NTT result exceeds 2^23\");\n    const usize need = a.size() + b.size() - 1;\n\
    \    if (std::min(a.size(), b.size()) <= 32) {\n        std::vector<mint> c(need);\n\
    \        if (a.size() > b.size()) std::swap(a, b);\n        for (usize i = 0;\
    \ i < a.size(); ++i)\n            for (usize j = 0; j < b.size(); ++j) c[i+j]\
    \ += a[i] * b[j];\n        return c;\n    }\n    const usize n = std::bit_ceil(need);\n\
    \    std::vector<mint> x(a.begin(), a.end());\n    x.resize(n);\n    detail::transform<false>(x);\n\
    \    if (a.data() == b.data() && a.size() == b.size()) {\n        for (auto& v\
    \ : x) v *= v;\n    } else {\n        std::vector<mint> y(b.begin(), b.end());\n\
    \        y.resize(n);\n        detail::transform<false>(y);\n        for (usize\
    \ i = 0; i < n; ++i) x[i] *= y[i];\n    }\n    detail::transform<true>(x);\n \
    \   x.resize(need);\n    return x;\n}\n\ninline std::vector<mint> square(std::span<const\
    \ mint> a) { return convolution(a, a); }\n\ntemplate<std::integral T, std::integral\
    \ U>\nrequires (sizeof(T) <= sizeof(u64) && sizeof(U) <= sizeof(u64))\nstd::vector<int>\
    \ convolution_mod(const std::vector<T>& a, const std::vector<U>& b) {\n    const\
    \ auto c = convolution(std::vector<mint>(a.begin(), a.end()),\n              \
    \                 std::vector<mint>(b.begin(), b.end()));\n    std::vector<int>\
    \ out;\n    out.reserve(c.size());\n    for (auto x : c) out.push_back(static_cast<int>(x.val()));\n\
    \    return out;\n}\n}\n#line 2 \"daily/fps/PolynomialProductMany.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialProductMany.hpp.html\n\
    #line 5 \"daily/fps/PolynomialProductMany.hpp\"\n#include <limits>\n#include <map>\n\
    #line 8 \"daily/fps/PolynomialProductMany.hpp\"\n#include <utility>\n#line 10\
    \ \"daily/fps/PolynomialProductMany.hpp\"\n\nnamespace eez::daily {\n\n// The\
    \ coefficient ring must be commutative: factors may be reordered.\ntemplate<class\
    \ F,class Multiply>\nstd::vector<F> polynomial_product_many(std::vector<std::vector<F>>\
    \ factors,Multiply multiply,\n    std::size_t limit=std::numeric_limits<std::size_t>::max())\
    \ {\n    using Poly=std::vector<F>;\n    if(!limit) return {};\n    F scale{1};\n\
    \    std::multimap<std::size_t,Poly> pending;\n    for(auto& f:factors) {\n  \
    \      if(f.empty()) return {};\n        if(f.size()>limit) f.resize(limit);\n\
    \        if(f.size()==1) scale=scale*f[0];\n        else pending.emplace(f.size(),std::move(f));\n\
    \    }\n    if(pending.empty()) return {scale};\n    while(pending.size()>1) {\n\
    \        auto a=pending.extract(pending.begin()),b=pending.extract(pending.begin());\n\
    \        const auto as=a.key(),bs=b.key();\n        if(as>std::numeric_limits<std::size_t>::max()-(bs-1))\n\
    \            throw std::length_error(\"polynomial product size overflows\");\n\
    \        auto c=multiply(a.mapped(),b.mapped());\n        // Trailing zeroes may\
    \ be omitted by the supplied multiplier.\n        c.resize(std::min(limit,as+bs-1),F{0});\n\
    \        const auto size=c.size();\n        pending.emplace(size,std::move(c));\n\
    \    }\n    auto p=std::move(pending.begin()->second);\n    if(!(scale==F{1}))\
    \ for(auto& x:p) x=x*scale;\n    return p;\n}\n}  // namespace eez::daily\n#line\
    \ 4 \"verify/verify-yosupo-fps/yosupo-daily-polynomial-product-many.test.cpp\"\
    \n\n#line 7 \"verify/verify-yosupo-fps/yosupo-daily-polynomial-product-many.test.cpp\"\
    \n#include <iostream>\n#line 10 \"verify/verify-yosupo-fps/yosupo-daily-polynomial-product-many.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n;\n    if(!(std::cin>>n)) return 0;\n    namespace ntt=eez::daily::ntt998;\n\
    \    std::vector<std::vector<ntt::mint>> f(n);\n    for(auto& a:f) {\n       \
    \ std::size_t d;std::cin>>d;\n        a.resize(d+1);\n        for(auto& x:a) {\
    \ std::uint32_t v;std::cin>>v;x=ntt::mint(v); }\n    }\n    const auto g=eez::daily::polynomial_product_many(std::move(f),ntt::convolution);\n\
    \    for(std::size_t i=0;i<g.size();++i) std::cout<<g[i].val()<<(i+1==g.size()?'\\\
    n':' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/product_of_polynomial_sequence\"\
    \n#include \"../../daily/convolution/ntt998.hpp\"\n#include \"../../daily/fps/PolynomialProductMany.hpp\"\
    \n\n#include <cstddef>\n#include <cstdint>\n#include <iostream>\n#include <utility>\n\
    #include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n   \
    \ std::cin.tie(nullptr);\n    std::size_t n;\n    if(!(std::cin>>n)) return 0;\n\
    \    namespace ntt=eez::daily::ntt998;\n    std::vector<std::vector<ntt::mint>>\
    \ f(n);\n    for(auto& a:f) {\n        std::size_t d;std::cin>>d;\n        a.resize(d+1);\n\
    \        for(auto& x:a) { std::uint32_t v;std::cin>>v;x=ntt::mint(v); }\n    }\n\
    \    const auto g=eez::daily::polynomial_product_many(std::move(f),ntt::convolution);\n\
    \    for(std::size_t i=0;i<g.size();++i) std::cout<<g[i].val()<<(i+1==g.size()?'\\\
    n':' ');\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/fps/PolynomialProductMany.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-fps/yosupo-daily-polynomial-product-many.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-fps/yosupo-daily-polynomial-product-many.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-fps/yosupo-daily-polynomial-product-many.test.cpp
- /verify/verify/verify-yosupo-fps/yosupo-daily-polynomial-product-many.test.cpp.html
title: verify/verify-yosupo-fps/yosupo-daily-polynomial-product-many.test.cpp
---
