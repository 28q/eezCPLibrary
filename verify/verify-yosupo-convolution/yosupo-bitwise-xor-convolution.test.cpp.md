---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/WalshHadamard.hpp
    title: "Walsh\u2013Hadamard \u5909\u63DB\u30FBXOR \u7573\u307F\u8FBC\u307F"
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/bitwise_xor_convolution
    links:
    - https://judge.yosupo.jp/problem/bitwise_xor_convolution
  bundledCode: "#line 1 \"verify/verify-yosupo-convolution/yosupo-bitwise-xor-convolution.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/bitwise_xor_convolution\"\n\
    #line 2 \"daily/convolution/WalshHadamard.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/WalshHadamard.hpp.html\n\
    \n#include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Unnormalised transform (its square is N times the\
    \ identity).\ntemplate<class T>\nvoid walsh_hadamard(std::vector<T>& a) {\n  \
    \  const auto n = a.size();\n    if (!n) return;\n    if (!std::has_single_bit(n))\
    \ throw std::invalid_argument(\"WHT size must be a power of two\");\n    for (std::size_t\
    \ k = 1; k < n; k <<= 1) {\n        for (std::size_t i = 0; i < n; i += 2 * k)\
    \ for (std::size_t j = 0; j < k; ++j) {\n            const T x = a[i + j], y =\
    \ a[i + k + j];\n            a[i + j] = x + y;\n            a[i + k + j] = x -\
    \ y;\n        }\n    }\n}\n\ntemplate<class T>\nvoid inverse_walsh_hadamard(std::vector<T>&\
    \ a) {\n    if (a.empty()) return;\n    walsh_hadamard(a);\n    const auto n =\
    \ static_cast<T>(a.size());\n    if constexpr (requires { n.inv(); }) {\n    \
    \    const auto scale = n.inv();\n        for (std::size_t i = 0; i < a.size();\
    \ ++i) a[i] = a[i] * scale;\n    } else {\n        for (std::size_t i = 0; i <\
    \ a.size(); ++i) a[i] = a[i] / n;\n    }\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ xor_convolution(std::vector<T> a, std::vector<T> b) {\n    if (a.size() != b.size())\
    \ throw std::invalid_argument(\"XOR convolution size mismatch\");\n    if (a.empty())\
    \ return a;\n    walsh_hadamard(a);\n    walsh_hadamard(b);\n    for (std::size_t\
    \ i = 0; i < a.size(); ++i) a[i] = a[i] * b[i];\n    inverse_walsh_hadamard(a);\n\
    \    return a;\n}\n\n}  // namespace eez::daily\n#line 2 \"daily/convolution/ntt998.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n#include\
    \ <algorithm>\n#line 5 \"daily/convolution/ntt998.hpp\"\n#include <concepts>\n\
    #line 7 \"daily/convolution/ntt998.hpp\"\n#include <cstdint>\n#include <span>\n\
    #line 11 \"daily/convolution/ntt998.hpp\"\n\nnamespace eez::daily::ntt998 {\n\
    using u32 = std::uint32_t;\nusing u64 = std::uint64_t;\nusing usize = std::size_t;\n\
    inline constexpr u32 mod = 998244353;\ninline constexpr usize max_size = usize{1}\
    \ << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n    constexpr mint() = default;\n\
    \    template<std::integral T> requires (sizeof(T) <= sizeof(u64))\n    constexpr\
    \ mint(T v) {\n        if constexpr (std::signed_integral<T>) {\n            auto\
    \ r = static_cast<std::int64_t>(v) % mod;\n            x = static_cast<u32>(r\
    \ < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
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
    \    return out;\n}\n}\n#line 4 \"verify/verify-yosupo-convolution/yosupo-bitwise-xor-convolution.test.cpp\"\
    \n#include <iostream>\n#include <utility>\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int k;\n    if (!(std::cin>>k)) return 0;\n \
    \   const std::size_t n=std::size_t{1}<<k;\n    std::vector<eez::daily::ntt998::mint>\
    \ a(n),b(n);\n    for (auto* arr : {&a,&b}) for(auto& x:*arr) {\n        std::uint32_t\
    \ u;\n        std::cin>>u;\n        x=u;\n    }\n    auto c=eez::daily::xor_convolution(std::move(a),std::move(b));\n\
    \    for(std::size_t i=0;i<n;++i) std::cout<<c[i].val()<<(i+1==n?'\\n':' ');\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/bitwise_xor_convolution\"\
    \n#include \"../../daily/convolution/WalshHadamard.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\n#include <utility>\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int k;\n    if (!(std::cin>>k)) return 0;\n \
    \   const std::size_t n=std::size_t{1}<<k;\n    std::vector<eez::daily::ntt998::mint>\
    \ a(n),b(n);\n    for (auto* arr : {&a,&b}) for(auto& x:*arr) {\n        std::uint32_t\
    \ u;\n        std::cin>>u;\n        x=u;\n    }\n    auto c=eez::daily::xor_convolution(std::move(a),std::move(b));\n\
    \    for(std::size_t i=0;i<n;++i) std::cout<<c[i].val()<<(i+1==n?'\\n':' ');\n\
    }\n"
  dependsOn:
  - daily/convolution/WalshHadamard.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-convolution/yosupo-bitwise-xor-convolution.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-convolution/yosupo-bitwise-xor-convolution.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-convolution/yosupo-bitwise-xor-convolution.test.cpp
- /verify/verify/verify-yosupo-convolution/yosupo-bitwise-xor-convolution.test.cpp.html
title: verify/verify-yosupo-convolution/yosupo-bitwise-xor-convolution.test.cpp
---
