---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/Hessenberg.hpp
    title: "\u4E0A\u30D8\u30C3\u30BB\u30F3\u30D9\u30EB\u30B0\u76F8\u4F3C\u5909\u63DB\
      \u3068\u7279\u6027\u591A\u9805\u5F0F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/characteristic_polynomial
    links:
    - https://judge.yosupo.jp/problem/characteristic_polynomial
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-characteristic-polynomial.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/characteristic_polynomial\"\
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
    \    return out;\n}\n}\n#line 2 \"daily/linear-algebra/Hessenberg.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/Hessenberg.hpp.html\n\
    #line 4 \"daily/linear-algebra/Hessenberg.hpp\"\n#include <limits>\n#include <optional>\n\
    #line 8 \"daily/linear-algebra/Hessenberg.hpp\"\n#include <utility>\n#line 10\
    \ \"daily/linear-algebra/Hessenberg.hpp\"\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T>\nstruct HessenbergForm {\n    std::vector<T> matrix;               // Row-major\
    \ H.\n    std::optional<std::vector<T>> basis;  // Row-major P; A*P = P*H.\n};\n\
    \nnamespace hessenberg_detail {\ninline void validate(std::size_t n, std::size_t\
    \ count) {\n    if ((n && n > std::numeric_limits<std::size_t>::max() / n) ||\
    \ n * n != count)\n        throw std::invalid_argument(\"Hessenberg input must\
    \ be square and row-major\");\n}\n} // namespace hessenberg_detail\n\ntemplate<class\
    \ T, class Inverse>\nHessenbergForm<T> upper_hessenberg(std::size_t n, std::span<const\
    \ T> matrix,\n                                  const T& zero, const T& one, Inverse\
    \ inverse,\n                                  bool with_basis = false) {\n   \
    \ using Size = std::size_t;\n    hessenberg_detail::validate(n, matrix.size());\n\
    \    HessenbergForm<T> result{std::vector<T>(matrix.begin(), matrix.end()), std::nullopt};\n\
    \    if (with_basis) {\n        result.basis.emplace(n * n, zero);\n        for\
    \ (Size i = 0; i < n; ++i) (*result.basis)[i * n + i] = one;\n    }\n    auto&\
    \ h = result.matrix;\n    for (Size k = 1; k + 1 < n; ++k) {\n        const Size\
    \ col = k - 1;\n        Size pivot = k;\n        while (pivot < n && h[pivot *\
    \ n + col] == zero) ++pivot;\n        if (pivot == n) continue;\n        if (pivot\
    \ != k) {\n            for (Size j = 0; j < n; ++j) std::swap(h[k * n + j], h[pivot\
    \ * n + j]);\n            for (Size i = 0; i < n; ++i) std::swap(h[i * n + k],\
    \ h[i * n + pivot]);\n            if (result.basis)\n                for (Size\
    \ i = 0; i < n; ++i)\n                    std::swap((*result.basis)[i * n + k],\
    \ (*result.basis)[i * n + pivot]);\n        }\n        const T inv = inverse(h[k\
    \ * n + col]);\n        for (Size i = k + 1; i < n; ++i) {\n            if (h[i\
    \ * n + col] == zero) continue;\n            const T a = h[i * n + col] * inv;\n\
    \            for (Size j = col; j < n; ++j)\n                h[i * n + j] = h[i\
    \ * n + j] - a * h[k * n + j];\n            // Column update uses H after the\
    \ row update.\n            for (Size j = 0; j < n; ++j)\n                h[j *\
    \ n + k] = h[j * n + k] + a * h[j * n + i];\n            if (result.basis)\n \
    \               for (Size j = 0; j < n; ++j) {\n                    auto& p =\
    \ *result.basis;\n                    p[j * n + k] = p[j * n + k] + a * p[j *\
    \ n + i];\n                }\n        }\n    }\n    return result;\n}\n\ntemplate<class\
    \ T>\nstd::vector<T> hessenberg_characteristic_polynomial(\n    std::size_t n,\
    \ std::span<const T> h, const T& zero, const T& one) {\n    using Size = std::size_t;\n\
    \    hessenberg_detail::validate(n, h.size());\n    for (Size i = 2; i < n; ++i)\n\
    \        for (Size j = 0; j + 1 < i; ++j)\n            if (!(h[i * n + j] == zero))\
    \ throw std::invalid_argument(\"matrix is not upper Hessenberg\");\n    std::vector<std::vector<T>>\
    \ q;\n    q.reserve(n + 1);\n    q.push_back({one});\n    for (Size i = 0; i <\
    \ n; ++i) {\n        auto& p = q.emplace_back(i + 2, zero);\n        const T diag\
    \ = h[i * n + i];\n        for (Size j = 0; j <= i; ++j) {\n            p[j] =\
    \ p[j] - diag * q[i][j];\n            p[j + 1] = p[j + 1] + q[i][j];\n       \
    \ }\n        T sub = one;\n        for (Size j = i; j-- > 0;) {\n            sub\
    \ = sub * h[(j + 1) * n + j];\n            if (sub == zero) break;\n         \
    \   const T scale = sub * h[j * n + i];\n            if (scale == zero) continue;\n\
    \            for (Size k = 0; k <= j; ++k) p[k] = p[k] - scale * q[j][k];\n  \
    \      }\n    }\n    return std::move(q.back());\n}\n\ntemplate<class T, class\
    \ Inverse>\nstd::vector<T> characteristic_polynomial(std::size_t n, std::span<const\
    \ T> matrix,\n                                         const T& zero, const T&\
    \ one, Inverse inverse) {\n    const auto h = upper_hessenberg<T>(n, matrix, zero,\
    \ one, std::move(inverse));\n    return hessenberg_characteristic_polynomial<T>(n,\
    \ h.matrix, zero, one);\n}\n\n} // namespace eez::daily\n#line 5 \"verify/verify-yosupo-math/yosupo-characteristic-polynomial.test.cpp\"\
    \n#include <iostream>\n#line 7 \"verify/verify-yosupo-math/yosupo-characteristic-polynomial.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n;\n    if (!(std::cin >> n)) return 0;\n    using M = eez::daily::ntt998::mint;\n\
    \    std::vector<M> a(n * n);\n    for (auto& x : a) {\n        int t;\n     \
    \   std::cin >> t;\n        x = t;\n    }\n    const auto p = eez::daily::characteristic_polynomial<M>(n,\
    \ a, 0, 1, [](M x) { return x.inv(); });\n    for (std::size_t i = 0; i < p.size();\
    \ ++i) std::cout << p[i].val() << (i + 1 == p.size() ? '\\n' : ' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/characteristic_polynomial\"\
    \n#include \"../../daily/convolution/ntt998.hpp\"\n#include \"../../daily/linear-algebra/Hessenberg.hpp\"\
    \n#include <cstddef>\n#include <iostream>\n#include <vector>\n\nint main() {\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::size_t\
    \ n;\n    if (!(std::cin >> n)) return 0;\n    using M = eez::daily::ntt998::mint;\n\
    \    std::vector<M> a(n * n);\n    for (auto& x : a) {\n        int t;\n     \
    \   std::cin >> t;\n        x = t;\n    }\n    const auto p = eez::daily::characteristic_polynomial<M>(n,\
    \ a, 0, 1, [](M x) { return x.inv(); });\n    for (std::size_t i = 0; i < p.size();\
    \ ++i) std::cout << p[i].val() << (i + 1 == p.size() ? '\\n' : ' ');\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/linear-algebra/Hessenberg.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-characteristic-polynomial.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-characteristic-polynomial.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-characteristic-polynomial.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-characteristic-polynomial.test.cpp.html
title: verify/verify-yosupo-math/yosupo-characteristic-polynomial.test.cpp
---
