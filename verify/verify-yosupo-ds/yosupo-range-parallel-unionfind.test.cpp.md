---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/range_parallel_union.hpp
    title: "\u533A\u9593\u306E\u5BFE\u5FDC\u4F4D\u7F6E\u3092\u4E00\u62EC\u7D50\u5408"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/range_parallel_unionfind
    links:
    - https://judge.yosupo.jp/problem/range_parallel_unionfind
  bundledCode: "#line 1 \"verify/verify-yosupo-ds/yosupo-range-parallel-unionfind.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/range_parallel_unionfind\"\
    \n\n#line 2 \"daily/data-structure/range_parallel_union.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/range_parallel_union.hpp.html\n\
    #include <bit>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::daily {\nclass RangeParallelUnion {\n    int n_;\n    std::vector<std::vector<int>>\
    \ parent_;\n\n    static int root(std::vector<int>& p, int x) {\n        while\
    \ (p[x] >= 0) {\n            const int y = p[x];\n            if (p[y] >= 0) p[x]\
    \ = p[y];\n            x = y;\n        }\n        return x;\n    }\n\n    template<class\
    \ Hook>\n    int unite_block(int a, int b, int level, Hook& on_merge) {\n    \
    \    auto& p = parent_[level];\n        int x = root(p, a), y = root(p, b);\n\
    \        if (x == y) return 0;\n        if (p[x] > p[y]) std::swap(x, y);\n  \
    \      p[x] += p[y];\n        p[y] = x;\n        if (!level) {\n            on_merge(x,\
    \ y);\n            return 1;\n        }\n        const int half = 1 << (level\
    \ - 1);\n        const int left = unite_block(a, b, level - 1, on_merge);\n  \
    \      return left + unite_block(a + half, b + half, level - 1, on_merge);\n \
    \   }\n\npublic:\n    explicit RangeParallelUnion(int n) : n_(n) {\n        if\
    \ (n < 0) throw std::invalid_argument(\"negative vertex count\");\n        for\
    \ (int len = 1; len <= n;) {\n            parent_.emplace_back(n - len + 1, -1);\n\
    \            if (len > n / 2) break;\n            len *= 2;\n        }\n    }\n\
    \n    int leader(int i) {\n        if (i < 0 || i >= n_) throw std::out_of_range(\"\
    vertex index\");\n        return root(parent_[0], i);\n    }\n\n    bool same(int\
    \ a, int b) { return leader(a) == leader(b); }\n    int size(int i) {\n      \
    \  const int r = leader(i);\n        return -parent_[0][r];\n    }\n\n    // Merge\
    \ a+i with b+i for 0 <= i < len; return the number of new vertex unions.\n   \
    \ // on_merge(winner, loser) runs after each new vertex union. It must not throw\n\
    \    // or call merge on this structure. Old component data can be kept externally.\n\
    \    template<class Hook>\n    int merge(int a, int b, int len, Hook&& on_merge)\
    \ {\n        if (len < 0 || len > n_ || a < 0 || b < 0 || a > n_ - len || b >\
    \ n_ - len)\n            throw std::out_of_range(\"range or length\");\n     \
    \   if (!len || a == b) return 0;\n        const int level = std::bit_width(static_cast<unsigned>(len))\
    \ - 1;\n        const int tail = len - (1 << level);\n        const int first\
    \ = unite_block(a, b, level, on_merge);\n        return first + (tail ? unite_block(a\
    \ + tail, b + tail, level, on_merge) : 0);\n    }\n\n    int merge(int a, int\
    \ b, int len) {\n        return merge(a, b, len, [](int, int) {});\n    }\n};\n\
    } // namespace eez::daily\n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #include <algorithm>\n#line 5 \"daily/convolution/ntt998.hpp\"\n#include <concepts>\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#line 11 \"daily/convolution/ntt998.hpp\"\
    \n\nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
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
    \    return out;\n}\n}\n#line 5 \"verify/verify-yosupo-ds/yosupo-range-parallel-unionfind.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n, q;\n    if (!(std::cin >> n >> q)) return\
    \ 0;\n    using eez::daily::ntt998::mint;\n    std::vector<mint> sum(n);\n   \
    \ for (auto& w : sum) {\n        int x;\n        std::cin >> x;\n        w = x;\n\
    \    }\n    eez::daily::RangeParallelUnion uf(n);\n    mint ans = 0;\n    while\
    \ (q--) {\n        int k, a, b;\n        std::cin >> k >> a >> b;\n        uf.merge(a,\
    \ b, k, [&](int x, int y) {\n            ans += sum[x] * sum[y];\n           \
    \ sum[x] += sum[y];\n        });\n        std::cout << ans.val() << '\\n';\n \
    \   }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/range_parallel_unionfind\"\
    \n\n#include \"../../daily/data-structure/range_parallel_union.hpp\"\n#include\
    \ \"../../daily/convolution/ntt998.hpp\"\n#include <iostream>\n\nint main() {\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int n,\
    \ q;\n    if (!(std::cin >> n >> q)) return 0;\n    using eez::daily::ntt998::mint;\n\
    \    std::vector<mint> sum(n);\n    for (auto& w : sum) {\n        int x;\n  \
    \      std::cin >> x;\n        w = x;\n    }\n    eez::daily::RangeParallelUnion\
    \ uf(n);\n    mint ans = 0;\n    while (q--) {\n        int k, a, b;\n       \
    \ std::cin >> k >> a >> b;\n        uf.merge(a, b, k, [&](int x, int y) {\n  \
    \          ans += sum[x] * sum[y];\n            sum[x] += sum[y];\n        });\n\
    \        std::cout << ans.val() << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/data-structure/range_parallel_union.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-range-parallel-unionfind.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-range-parallel-unionfind.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-range-parallel-unionfind.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-range-parallel-unionfind.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-range-parallel-unionfind.test.cpp
---
