---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/convolution/subset_convolution.hpp
    title: "\u90E8\u5206\u96C6\u5408\u7573\u307F\u8FBC\u307F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/subset_convolution
    links:
    - https://judge.yosupo.jp/problem/subset_convolution
  bundledCode: "#line 1 \"verify/verify-yosupo-convolution/yosupo-subset-convolution.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/subset_convolution\"\n\n#line\
    \ 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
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
    \    return out;\n}\n}\n#line 2 \"daily/convolution/subset_convolution.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/subset_convolution.hpp.html\n\
    #line 8 \"daily/convolution/subset_convolution.hpp\"\n\nnamespace eez::daily {\n\
    // h[S] = sum_{T subset S} f[T] * g[S ^ T], in that multiplication order.\n//\
    \ Tables index subsets by bitmask. Equal empty tables return an empty table.\n\
    // F is a ring (zero F(0), +=, -=, *) and need not have commutative multiplication.\n\
    template<class F>\nstd::vector<F> subset_convolution(const std::vector<F>& f,\
    \ const std::vector<F>& g) {\n    using Size = std::size_t;\n    const Size m\
    \ = f.size();\n    if (m != g.size() || (m && !std::has_single_bit(m)))\n    \
    \    throw std::invalid_argument(\"expected equal power-of-two table sizes\");\n\
    \    if (!m) return {};\n    const int n = std::bit_width(m) - 1, stride = n +\
    \ 1;\n    std::vector<F> a, b;\n    if (m > a.max_size() / stride) throw std::length_error(\"\
    subset table too large\");\n    a.assign(m * stride, F(0));\n    b.assign(m *\
    \ stride, F(0));\n    std::vector<unsigned char> rank(m);\n    for (Size s = 0;\
    \ s < m; ++s) {\n        rank[s] = std::popcount(s);\n        a[s * stride + rank[s]]\
    \ = f[s];\n        b[s * stride + rank[s]] = g[s];\n    }\n\n    auto blocks =\
    \ [&](auto op) {\n        for (Size h = 1; h < m; h *= 2)\n            for (Size\
    \ base = 0; base < m; base += 2 * h)\n                for (Size s = base; s <\
    \ base + h; ++s) op(s, s + h);\n    };\n    blocks([&](Size s, Size t) {\n   \
    \     const Size i = s * stride, j = t * stride;\n        for (int r = 0; r <=\
    \ rank[s]; ++r) {\n            a[j + r] += a[i + r];\n            b[j + r] +=\
    \ b[i + r];\n        }\n    });\n\n    // High-to-low ranks let products overwrite\
    \ a. Ranks below |s| will not\n    // contribute to any final answer at a superset\
    \ of s.\n    for (Size s = 0; s < m; ++s) {\n        const Size i = s * stride;\n\
    \        const int p = rank[s];\n        for (int r = std::min(n, 2 * p); r >=\
    \ p; --r) {\n            F sum(0);\n            for (int j = r - p; j <= p; ++j)\
    \ sum += a[i + j] * b[i + r - j];\n            a[i + r] = sum;\n        }\n  \
    \  }\n    blocks([&](Size s, Size t) {\n        const Size i = s * stride, j =\
    \ t * stride;\n        for (int r = rank[t]; r <= std::min(n, 2 * int(rank[s]));\
    \ ++r)\n            a[j + r] -= a[i + r];\n    });\n\n    std::vector<F> result(m,\
    \ F(0));\n    for (Size s = 0; s < m; ++s) result[s] = a[s * stride + rank[s]];\n\
    \    return result;\n}\n} // namespace eez::daily\n#line 5 \"verify/verify-yosupo-convolution/yosupo-subset-convolution.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n;\n    if (!(std::cin >> n)) return 0;\n\
    \    using eez::daily::ntt998::mint;\n    std::vector<mint> a(1 << n), b(a.size());\n\
    \    for (auto* v : {&a, &b}) for (auto& x : *v) {\n        int y;\n        std::cin\
    \ >> y;\n        x = y;\n    }\n    auto c = eez::daily::subset_convolution(a,\
    \ b);\n    for (std::size_t i = 0; i < c.size(); ++i)\n        std::cout << c[i].val()\
    \ << (i + 1 == c.size() ? '\\n' : ' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/subset_convolution\"\n\n\
    #include \"../../daily/convolution/ntt998.hpp\"\n#include \"../../daily/convolution/subset_convolution.hpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n;\n    if (!(std::cin >> n)) return 0;\n\
    \    using eez::daily::ntt998::mint;\n    std::vector<mint> a(1 << n), b(a.size());\n\
    \    for (auto* v : {&a, &b}) for (auto& x : *v) {\n        int y;\n        std::cin\
    \ >> y;\n        x = y;\n    }\n    auto c = eez::daily::subset_convolution(a,\
    \ b);\n    for (std::size_t i = 0; i < c.size(); ++i)\n        std::cout << c[i].val()\
    \ << (i + 1 == c.size() ? '\\n' : ' ');\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/convolution/subset_convolution.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-convolution/yosupo-subset-convolution.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-convolution/yosupo-subset-convolution.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-convolution/yosupo-subset-convolution.test.cpp
- /verify/verify/verify-yosupo-convolution/yosupo-subset-convolution.test.cpp.html
title: verify/verify-yosupo-convolution/yosupo-subset-convolution.test.cpp
---
