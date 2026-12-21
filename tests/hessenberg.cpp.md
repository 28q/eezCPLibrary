---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/linear-algebra/Hessenberg.hpp
    title: "\u4E0A\u30D8\u30C3\u30BB\u30F3\u30D9\u30EB\u30B0\u76F8\u4F3C\u5909\u63DB\
      \u3068\u7279\u6027\u591A\u9805\u5F0F"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/Hessenberg.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/Hessenberg.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct HessenbergForm {\n    std::vector<T> matrix;\
    \               // Row-major H.\n    std::optional<std::vector<T>> basis;  //\
    \ Row-major P; A*P = P*H.\n};\n\nnamespace hessenberg_detail {\ninline void validate(std::size_t\
    \ n, std::size_t count) {\n    if ((n && n > std::numeric_limits<std::size_t>::max()\
    \ / n) || n * n != count)\n        throw std::invalid_argument(\"Hessenberg input\
    \ must be square and row-major\");\n}\n} // namespace hessenberg_detail\n\ntemplate<class\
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
    \ h.matrix, zero, one);\n}\n\n} // namespace eez::daily\n#line 2 \"tests/hessenberg.cpp\"\
    \n#include <bit>\n#include <cassert>\n#line 5 \"tests/hessenberg.cpp\"\n#include\
    \ <iostream>\n#line 7 \"tests/hessenberg.cpp\"\n#include <random>\n#line 10 \"\
    tests/hessenberg.cpp\"\n\nusing namespace eez::daily;\n\ntemplate<int MOD>\nstruct\
    \ Z {\n    int x;\n    explicit Z(int v) : x((v % MOD + MOD) % MOD) {}\n    friend\
    \ bool operator==(Z, Z) = default;\n    friend Z operator+(Z a, Z b) { return\
    \ Z(a.x + b.x); }\n    friend Z operator-(Z a, Z b) { return Z(a.x - b.x); }\n\
    \    friend Z operator*(Z a, Z b) { return Z(a.x * b.x); }\n    Z inv() const\
    \ {\n        for (int j = 1; j < MOD; ++j) if (x * j % MOD == 1) return Z(j);\n\
    \        throw std::domain_error(\"not a unit\");\n    }\n};\n\ntemplate<class\
    \ T>\nstatic std::vector<T> determinant_coeffs(std::size_t n, const std::vector<T>&\
    \ a) {\n    const unsigned m = 1U << n;\n    std::vector<std::vector<T>> dp(m,\
    \ std::vector<T>(n + 1, T(0)));\n    dp[0][0] = T(1);\n    for (unsigned s = 0;\
    \ s + 1 < m; ++s) {\n        const std::size_t row = std::popcount(s);\n     \
    \   for (std::size_t j = 0; j < n; ++j) {\n            if ((s >> j) & 1) continue;\n\
    \            const T sign(std::popcount(s >> (j + 1)) % 2 ? -1 : 1);\n       \
    \     const T constant = T(0) - sign * a[row * n + j];\n            auto& d =\
    \ dp[s | (1U << j)];\n            for (std::size_t k = 0; k <= row; ++k) {\n \
    \               d[k] = d[k] + constant * dp[s][k];\n                if (j == row)\
    \ d[k+1] = d[k+1] + sign * dp[s][k];\n            }\n        }\n    }\n    return\
    \ dp.back();\n}\n\nstatic std::size_t coefficients, similarity_cells;\ntemplate<int\
    \ Mod>\nstatic void field(std::mt19937& rng) {\n    using M = Z<Mod>;\n    for\
    \ (int t = 0; t < 900; ++t) {\n        const std::size_t n = rng() % 9;\n    \
    \    std::vector<M> a(n*n, M(0));\n        for (std::size_t i = 0; i < n; ++i)\n\
    \            for (std::size_t j = 0; j < n; ++j) {\n                // Also cover\
    \ reducible matrices and basis-changing pivot swaps.\n                if (t %\
    \ 6 == 0 && i == j + 1) continue;\n                if (t % 7 == 0 && i >= n/2\
    \ && j < n/2) continue;\n                a[i*n+j] = M(rng() % Mod);\n        \
    \    }\n        const auto inv = [](M x) { return x.inv(); };\n        const auto\
    \ h = upper_hessenberg<M>(n, a, M(0), M(1), inv, true);\n        assert(h.basis);\n\
    \        const auto p = hessenberg_characteristic_polynomial<M>(n, h.matrix, M(0),\
    \ M(1));\n        const auto expected = determinant_coeffs(n, a);\n        assert(p\
    \ == expected);\n        if (t % 6 == 0) assert(characteristic_polynomial<M>(n,\
    \ a, M(0), M(1), inv) == expected);\n        coefficients += p.size();\n     \
    \   const auto& q = *h.basis;\n        assert(!(determinant_coeffs(n, q)[0] ==\
    \ M(0)));\n        for (std::size_t i = 0; i < n; ++i)\n            for (std::size_t\
    \ j = 0; j < n; ++j) {\n                M l(0), r(0);\n                for (std::size_t\
    \ k = 0; k < n; ++k) {\n                    l = l + a[i*n+k] * q[k*n+j];\n   \
    \                 r = r + q[i*n+k] * h.matrix[k*n+j];\n                }\n   \
    \             assert(l == r);\n                ++similarity_cells;\n         \
    \   }\n    }\n}\n\ntemplate<int Mod>\nstatic void ring(std::mt19937& rng) {\n\
    \    using M = Z<Mod>;\n    for (int t = 0; t < 360; ++t) {\n        const std::size_t\
    \ n = rng() % 9;\n        std::vector<M> a(n*n, M(0));\n        for (std::size_t\
    \ i = 0; i < n; ++i)\n            for (std::size_t j = i ? i-1 : 0; j < n; ++j)\n\
    \                a[i*n+j] = M(rng() % Mod);\n        const auto p = hessenberg_characteristic_polynomial<M>(n,\
    \ a, M(0), M(1));\n        assert(p == determinant_coeffs(n, a));\n        coefficients\
    \ += p.size();\n    }\n}\n\nint main() {\n    std::mt19937 rng(81276);\n    field<2>(rng);\
    \ field<3>(rng); field<5>(rng); field<101>(rng);\n    ring<4>(rng); ring<6>(rng);\
    \ ring<8>(rng); ring<9>(rng); ring<15>(rng);\n    using M = Z<4>;\n    const std::vector<M>\
    \ a{M(1),M(2),M(1), M(2),M(1),M(0), M(0),M(2),M(1)};\n    assert(hessenberg_characteristic_polynomial<M>(3,\
    \ a, M(0), M(1)) == determinant_coeffs(3, a));\n    std::vector<M> invalid(9,\
    \ M(0));\n    invalid[6] = M(1);\n    bool bad = false;\n    try { (void)hessenberg_characteristic_polynomial<M>(3,\
    \ invalid, M(0), M(1)); }\n    catch (const std::invalid_argument&) { bad = true;\
    \ }\n    assert(bad);\n    bad = false;\n    try { (void)hessenberg_characteristic_polynomial<M>(std::numeric_limits<std::size_t>::max(),\
    \ {}, M(0), M(1)); }\n    catch (const std::invalid_argument&) { bad = true; }\n\
    \    assert(bad);\n    std::cout << coefficients << \" determinant coefficients\
    \ and \" << similarity_cells << \" AP=PH cells\\n\";\n}\n"
  code: "#include \"../daily/linear-algebra/Hessenberg.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <cstddef>\n#include <iostream>\n#include <limits>\n#include\
    \ <random>\n#include <stdexcept>\n#include <vector>\n\nusing namespace eez::daily;\n\
    \ntemplate<int MOD>\nstruct Z {\n    int x;\n    explicit Z(int v) : x((v % MOD\
    \ + MOD) % MOD) {}\n    friend bool operator==(Z, Z) = default;\n    friend Z\
    \ operator+(Z a, Z b) { return Z(a.x + b.x); }\n    friend Z operator-(Z a, Z\
    \ b) { return Z(a.x - b.x); }\n    friend Z operator*(Z a, Z b) { return Z(a.x\
    \ * b.x); }\n    Z inv() const {\n        for (int j = 1; j < MOD; ++j) if (x\
    \ * j % MOD == 1) return Z(j);\n        throw std::domain_error(\"not a unit\"\
    );\n    }\n};\n\ntemplate<class T>\nstatic std::vector<T> determinant_coeffs(std::size_t\
    \ n, const std::vector<T>& a) {\n    const unsigned m = 1U << n;\n    std::vector<std::vector<T>>\
    \ dp(m, std::vector<T>(n + 1, T(0)));\n    dp[0][0] = T(1);\n    for (unsigned\
    \ s = 0; s + 1 < m; ++s) {\n        const std::size_t row = std::popcount(s);\n\
    \        for (std::size_t j = 0; j < n; ++j) {\n            if ((s >> j) & 1)\
    \ continue;\n            const T sign(std::popcount(s >> (j + 1)) % 2 ? -1 : 1);\n\
    \            const T constant = T(0) - sign * a[row * n + j];\n            auto&\
    \ d = dp[s | (1U << j)];\n            for (std::size_t k = 0; k <= row; ++k) {\n\
    \                d[k] = d[k] + constant * dp[s][k];\n                if (j ==\
    \ row) d[k+1] = d[k+1] + sign * dp[s][k];\n            }\n        }\n    }\n \
    \   return dp.back();\n}\n\nstatic std::size_t coefficients, similarity_cells;\n\
    template<int Mod>\nstatic void field(std::mt19937& rng) {\n    using M = Z<Mod>;\n\
    \    for (int t = 0; t < 900; ++t) {\n        const std::size_t n = rng() % 9;\n\
    \        std::vector<M> a(n*n, M(0));\n        for (std::size_t i = 0; i < n;\
    \ ++i)\n            for (std::size_t j = 0; j < n; ++j) {\n                //\
    \ Also cover reducible matrices and basis-changing pivot swaps.\n            \
    \    if (t % 6 == 0 && i == j + 1) continue;\n                if (t % 7 == 0 &&\
    \ i >= n/2 && j < n/2) continue;\n                a[i*n+j] = M(rng() % Mod);\n\
    \            }\n        const auto inv = [](M x) { return x.inv(); };\n      \
    \  const auto h = upper_hessenberg<M>(n, a, M(0), M(1), inv, true);\n        assert(h.basis);\n\
    \        const auto p = hessenberg_characteristic_polynomial<M>(n, h.matrix, M(0),\
    \ M(1));\n        const auto expected = determinant_coeffs(n, a);\n        assert(p\
    \ == expected);\n        if (t % 6 == 0) assert(characteristic_polynomial<M>(n,\
    \ a, M(0), M(1), inv) == expected);\n        coefficients += p.size();\n     \
    \   const auto& q = *h.basis;\n        assert(!(determinant_coeffs(n, q)[0] ==\
    \ M(0)));\n        for (std::size_t i = 0; i < n; ++i)\n            for (std::size_t\
    \ j = 0; j < n; ++j) {\n                M l(0), r(0);\n                for (std::size_t\
    \ k = 0; k < n; ++k) {\n                    l = l + a[i*n+k] * q[k*n+j];\n   \
    \                 r = r + q[i*n+k] * h.matrix[k*n+j];\n                }\n   \
    \             assert(l == r);\n                ++similarity_cells;\n         \
    \   }\n    }\n}\n\ntemplate<int Mod>\nstatic void ring(std::mt19937& rng) {\n\
    \    using M = Z<Mod>;\n    for (int t = 0; t < 360; ++t) {\n        const std::size_t\
    \ n = rng() % 9;\n        std::vector<M> a(n*n, M(0));\n        for (std::size_t\
    \ i = 0; i < n; ++i)\n            for (std::size_t j = i ? i-1 : 0; j < n; ++j)\n\
    \                a[i*n+j] = M(rng() % Mod);\n        const auto p = hessenberg_characteristic_polynomial<M>(n,\
    \ a, M(0), M(1));\n        assert(p == determinant_coeffs(n, a));\n        coefficients\
    \ += p.size();\n    }\n}\n\nint main() {\n    std::mt19937 rng(81276);\n    field<2>(rng);\
    \ field<3>(rng); field<5>(rng); field<101>(rng);\n    ring<4>(rng); ring<6>(rng);\
    \ ring<8>(rng); ring<9>(rng); ring<15>(rng);\n    using M = Z<4>;\n    const std::vector<M>\
    \ a{M(1),M(2),M(1), M(2),M(1),M(0), M(0),M(2),M(1)};\n    assert(hessenberg_characteristic_polynomial<M>(3,\
    \ a, M(0), M(1)) == determinant_coeffs(3, a));\n    std::vector<M> invalid(9,\
    \ M(0));\n    invalid[6] = M(1);\n    bool bad = false;\n    try { (void)hessenberg_characteristic_polynomial<M>(3,\
    \ invalid, M(0), M(1)); }\n    catch (const std::invalid_argument&) { bad = true;\
    \ }\n    assert(bad);\n    bad = false;\n    try { (void)hessenberg_characteristic_polynomial<M>(std::numeric_limits<std::size_t>::max(),\
    \ {}, M(0), M(1)); }\n    catch (const std::invalid_argument&) { bad = true; }\n\
    \    assert(bad);\n    std::cout << coefficients << \" determinant coefficients\
    \ and \" << similarity_cells << \" AP=PH cells\\n\";\n}\n"
  dependsOn:
  - daily/linear-algebra/Hessenberg.hpp
  isVerificationFile: false
  path: tests/hessenberg.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/hessenberg.cpp
layout: document
redirect_from:
- /library/tests/hessenberg.cpp
- /library/tests/hessenberg.cpp.html
title: tests/hessenberg.cpp
---
