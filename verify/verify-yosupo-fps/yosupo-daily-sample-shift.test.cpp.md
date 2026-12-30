---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/ConsecutiveSampleShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u9023\u7D9A\u30B5\u30F3\u30D7\u30EB\uFF08\u8A55\
      \u4FA1\u5024\uFF09\u306E\u5E73\u884C\u79FB\u52D5"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial
    links:
    - https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial
  bundledCode: "#line 1 \"verify/verify-yosupo-fps/yosupo-daily-sample-shift.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial\"\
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
    \    return out;\n}\n}\n#line 2 \"daily/fps/ConsecutiveSampleShift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/ConsecutiveSampleShift.hpp.html\n\
    #line 5 \"daily/fps/ConsecutiveSampleShift.hpp\"\n#include <limits>\n#line 9 \"\
    daily/fps/ConsecutiveSampleShift.hpp\"\n\nnamespace eez::daily {\n\n// Given f(0),...,f(n-1)\
    \ for deg f<n over a field, find f(c),...,f(c+m-1).\ntemplate<class T,class Convolution,class\
    \ Inverse>\nstd::vector<T> consecutive_sample_shift(std::span<const T> y,const\
    \ T& c,std::size_t m,\n    const T& zero,const T& one,Convolution conv,Inverse\
    \ inv) {\n    const auto n=y.size();\n    if(!m||!n)return std::vector<T>(m,zero);\n\
    \    if(n==1)return std::vector<T>(m,y[0]);\n    if(n>std::numeric_limits<std::size_t>::max()-m)\n\
    \        throw std::length_error(\"sample-shift length overflows\");\n    T factorial=one,idx=one;\n\
    \    for(std::size_t i=1;i<n;++i){\n        factorial=factorial*idx;\n       \
    \ idx=idx+one;\n    }\n    if(factorial==zero)throw std::invalid_argument(\"sample\
    \ points must be distinct\");\n    std::vector<T> invfact(n,one);\n    invfact.back()=inv(factorial);\n\
    \    idx=idx-one;\n    const T start=c-idx;\n    for(std::size_t i=n-1;i>0;--i){invfact[i-1]=invfact[i]*idx;idx=idx-one;}\n\
    \    std::vector<T> weights(n,zero);\n    for(std::size_t i=0;i<n;++i){\n    \
    \    const auto j=n-1-i;\n        weights[i]=y[i]*invfact[i]*invfact[j];\n   \
    \     if(j&1)weights[i]=zero-weights[i];\n    }\n    const auto width=n+m-1;\n\
    \    std::vector<T> terms(width,zero),reciprocal(width,zero);\n    T product=one,t=start;\n\
    \    for(std::size_t i=0;i<width;++i){\n        terms[i]=t;reciprocal[i]=product;\n\
    \        if(!(t==zero))product=product*t;\n        t=t+one;\n    }\n    product=inv(product);\n\
    \    for(std::size_t i=width;i-- >0;){\n        if(terms[i]==zero)reciprocal[i]=zero;\n\
    \        else {\n            reciprocal[i]=reciprocal[i]*product;\n          \
    \  product=product*terms[i];\n        }\n    }\n    auto sum=conv(weights,reciprocal);\n\
    \    std::vector<T> values(m,zero);\n    product=one;\n    std::size_t zeros=0,zero_position=0;\n\
    \    const auto enter=[&](std::size_t i){\n        if(terms[i]==zero){++zeros;zero_position=i;}\n\
    \        else product=product*terms[i];\n    };\n    for(std::size_t i=0;i<n;++i)enter(i);\n\
    \    for(std::size_t j=0;j<m;++j){\n        const auto i=n-1+j;\n        if(zeros)values[j]=y[i-zero_position];\n\
    \        else if(i<sum.size())values[j]=sum[i]*product;\n        if(j+1<m){\n\
    \            if(terms[j]==zero)--zeros;\n            else product=product*reciprocal[j];\n\
    \            enter(i+1);\n        }\n    }\n    return values;\n}\n\n} // namespace\
    \ eez::daily\n#line 5 \"verify/verify-yosupo-fps/yosupo-daily-sample-shift.test.cpp\"\
    \n#include <iostream>\n#line 7 \"verify/verify-yosupo-fps/yosupo-daily-sample-shift.test.cpp\"\
    \n\nint main() {\n    namespace ntt=eez::daily::ntt998;\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n,m;\n    std::uint32_t c;\n    if(!(std::cin>>n>>m>>c))return\
    \ 0;\n    std::vector<ntt::mint> f(n);\n    for(auto& a:f){std::uint32_t x;std::cin>>x;a=x;}\n\
    \    const auto g=eez::daily::consecutive_sample_shift<ntt::mint>(\n        f,c,m,0,1,ntt::convolution,[](ntt::mint\
    \ x){return x.inv();});\n    for(std::size_t i=0;i<g.size();++i)std::cout<<(i?\"\
    \ \":\"\")<<g[i].val();\n    std::cout<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial\"\
    \n#include \"../../daily/convolution/ntt998.hpp\"\n#include \"../../daily/fps/ConsecutiveSampleShift.hpp\"\
    \n#include <cstdint>\n#include <iostream>\n#include <vector>\n\nint main() {\n\
    \    namespace ntt=eez::daily::ntt998;\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n,m;\n    std::uint32_t c;\n    if(!(std::cin>>n>>m>>c))return\
    \ 0;\n    std::vector<ntt::mint> f(n);\n    for(auto& a:f){std::uint32_t x;std::cin>>x;a=x;}\n\
    \    const auto g=eez::daily::consecutive_sample_shift<ntt::mint>(\n        f,c,m,0,1,ntt::convolution,[](ntt::mint\
    \ x){return x.inv();});\n    for(std::size_t i=0;i<g.size();++i)std::cout<<(i?\"\
    \ \":\"\")<<g[i].val();\n    std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/fps/ConsecutiveSampleShift.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-fps/yosupo-daily-sample-shift.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-fps/yosupo-daily-sample-shift.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-fps/yosupo-daily-sample-shift.test.cpp
- /verify/verify/verify-yosupo-fps/yosupo-daily-sample-shift.test.cpp.html
title: verify/verify-yosupo-fps/yosupo-daily-sample-shift.test.cpp
---
