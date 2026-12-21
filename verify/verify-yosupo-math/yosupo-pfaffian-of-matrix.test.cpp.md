---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/AlternatingForm.hpp
    title: "\u4EA4\u4EE3\u5F62\u5F0F\u306E\u6A19\u6E96\u5F62\u30FB\u30E9\u30F3\u30AF\
      \u30FB\u30D1\u30D5\u30A3\u30A2\u30F3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/pfaffian_of_matrix
    links:
    - https://judge.yosupo.jp/problem/pfaffian_of_matrix
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-pfaffian-of-matrix.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/pfaffian_of_matrix\"\n#line\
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
    \    return out;\n}\n}\n#line 2 \"daily/linear-algebra/AlternatingForm.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/AlternatingForm.hpp.html\n\
    #line 4 \"daily/linear-algebra/AlternatingForm.hpp\"\n#include <limits>\n#include\
    \ <optional>\n#line 8 \"daily/linear-algebra/AlternatingForm.hpp\"\n#include <utility>\n\
    #line 10 \"daily/linear-algebra/AlternatingForm.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct AlternatingForm {\n    T pfaffian;\n    std::vector<T>\
    \ pivots;\n    std::optional<std::vector<T>> basis; // Row-major Q, columns are\
    \ the new basis.\n    std::size_t rank() const { return 2 * pivots.size(); }\n\
    };\n\ntemplate<class T, class Inverse>\nAlternatingForm<T> reduce_alternating_form(\n\
    \    std::size_t n, std::span<const T> matrix, const T& zero, const T& one,\n\
    \    Inverse inverse, bool with_basis = false) {\n    using Size = std::size_t;\n\
    \    if ((n && n > std::numeric_limits<Size>::max() / n) || matrix.size() != n\
    \ * n)\n        throw std::invalid_argument(\"alternating form needs a square\
    \ row-major matrix\");\n    for (Size i = 0; i < n; ++i) {\n        if (!(matrix[i\
    \ * n + i] == zero)) throw std::invalid_argument(\"nonzero alternating diagonal\"\
    );\n        for (Size j = i + 1; j < n; ++j)\n            if (!(matrix[j * n +\
    \ i] == zero - matrix[i * n + j]))\n                throw std::invalid_argument(\"\
    alternating entries are not negatives across the diagonal\");\n    }\n    AlternatingForm<T>\
    \ result{one, {}, std::nullopt};\n    if (with_basis) {\n        result.basis.emplace(n\
    \ * n, zero);\n        for (Size i = 0; i < n; ++i) (*result.basis)[i * n + i]\
    \ = one;\n    }\n    std::vector<T> a(matrix.begin(), matrix.end()), u(n, zero),\
    \ v(n, zero);\n    if (n % 2) result.pfaffian = zero;\n    const auto permute\
    \ = [&](Size x, Size y) {\n        if (x == y) return;\n        for (Size j =\
    \ 0; j < n; ++j) std::swap(a[x * n + j], a[y * n + j]);\n        for (Size i =\
    \ 0; i < n; ++i) std::swap(a[i * n + x], a[i * n + y]);\n        if (result.basis)\n\
    \            for (Size i = 0; i < n; ++i)\n                std::swap((*result.basis)[i\
    \ * n + x], (*result.basis)[i * n + y]);\n        result.pfaffian = zero - result.pfaffian;\n\
    \    };\n    for (Size k = 0; k + 1 < n; k += 2) {\n        Size x = k, y = n;\n\
    \        for (; x + 1 < n; ++x) {\n            y = x + 1;\n            while (y\
    \ < n && a[x * n + y] == zero) ++y;\n            if (y < n) break;\n        }\n\
    \        if (y == n) break;\n        permute(k, x);\n        permute(k + 1, y);\n\
    \        const T pivot = a[k * n + k + 1], inv = inverse(pivot);\n        result.pivots.push_back(pivot);\n\
    \        result.pfaffian = result.pfaffian * pivot;\n        for (Size j = k +\
    \ 2; j < n; ++j) {\n            u[j] = a[k * n + j] * inv;\n            v[j] =\
    \ a[(k + 1) * n + j] * inv;\n        }\n        if (result.basis) {\n        \
    \    auto& q = *result.basis;\n            for (Size i = 0; i < n; ++i)\n    \
    \            for (Size j = k + 2; j < n; ++j)\n                    q[i * n + j]\
    \ = q[i * n + j] + q[i * n + k] * v[j] - q[i * n + k + 1] * u[j];\n        }\n\
    \        for (Size i = k + 2; i < n; ++i)\n            for (Size j = i + 1; j\
    \ < n; ++j) {\n                const T value = a[i * n + j] + v[i] * a[k * n +\
    \ j] - u[i] * a[(k + 1) * n + j];\n                a[i * n + j] = value;\n   \
    \             a[j * n + i] = zero - value;\n            }\n        // Earlier\
    \ rows are never read again by a pivot or Schur update.\n    }\n    if (result.rank()\
    \ != n) result.pfaffian = zero;\n    return result;\n}\n\n} // namespace eez::daily\n\
    #line 5 \"verify/verify-yosupo-math/yosupo-pfaffian-of-matrix.test.cpp\"\n#include\
    \ <iostream>\n#line 7 \"verify/verify-yosupo-math/yosupo-pfaffian-of-matrix.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n;\n    if (!(std::cin >> n)) return 0;\n    n *= 2;\n    using\
    \ M = eez::daily::ntt998::mint;\n    std::vector<M> a(n * n);\n    for (auto&\
    \ x : a) {\n        int t;\n        std::cin >> t;\n        x = t;\n    }\n  \
    \  const auto result = eez::daily::reduce_alternating_form<M>(n, a, 0, 1, [](M\
    \ x) { return x.inv(); });\n    std::cout << result.pfaffian.val() << '\\n';\n\
    }\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/pfaffian_of_matrix\"\n\
    #include \"../../daily/convolution/ntt998.hpp\"\n#include \"../../daily/linear-algebra/AlternatingForm.hpp\"\
    \n#include <cstddef>\n#include <iostream>\n#include <vector>\n\nint main() {\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::size_t\
    \ n;\n    if (!(std::cin >> n)) return 0;\n    n *= 2;\n    using M = eez::daily::ntt998::mint;\n\
    \    std::vector<M> a(n * n);\n    for (auto& x : a) {\n        int t;\n     \
    \   std::cin >> t;\n        x = t;\n    }\n    const auto result = eez::daily::reduce_alternating_form<M>(n,\
    \ a, 0, 1, [](M x) { return x.inv(); });\n    std::cout << result.pfaffian.val()\
    \ << '\\n';\n}\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/linear-algebra/AlternatingForm.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-pfaffian-of-matrix.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-pfaffian-of-matrix.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-pfaffian-of-matrix.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-pfaffian-of-matrix.test.cpp.html
title: verify/verify-yosupo-math/yosupo-pfaffian-of-matrix.test.cpp
---
