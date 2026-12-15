---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/affine_floor_moments.cpp
    title: tests/affine_floor_moments.cpp
  _extendedVerifiedWith:
  - icon: ':x:'
    path: verify/verify-yosupo-math/affine_floor_moments.test.cpp
    title: verify/verify-yosupo-math/affine_floor_moments.test.cpp
  _isVerificationFailed: true
  _pathExtension: hpp
  _verificationStatusIcon: ':x:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/math/AffineFloorMoments.hpp\"\n// First and quadratic\
    \ moments of an affine floor sequence modulo any positive modulus.\n\n#include\
    \ <cstdint>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\nstruct AffineFloorMoments {\n    std::uint64_t sum, index_weighted, binomial,\
    \ squares;\n};\n\nnamespace affine_floor_moments_detail {\nusing U = std::uint64_t;\n\
    using W = __int128_t;\nusing UW = __uint128_t;\n\nclass Solver {\n    struct Three\
    \ { U sum, weighted, binomial; };\n    U mod;\n\n    U reduce(W x) const {\n \
    \       x %= W(mod);\n        return U(x < 0 ? x + mod : x);\n    }\n    U add(U\
    \ x, U y) const { return U((UW(x) + y) % mod); }\n    U sub(U x, U y) const {\
    \ return x >= y ? x-y : mod-(y-x); }\n    U mul(U x, U y) const { return U(UW(x)*y\
    \ % mod); }\n\n    U choose2(W x) const {\n        W y = x - 1;\n        if (x\
    \ % 2 == 0) x /= 2;\n        else y /= 2;\n        return mul(reduce(x), reduce(y));\n\
    \    }\n    U choose3(U n) const {\n        if (n < 3) return 0;\n        U x\
    \ = n, y = n-1, z = n-2;\n        if (x % 2 == 0) x /= 2;\n        else if (y\
    \ % 2 == 0) y /= 2;\n        else z /= 2;\n        if (x % 3 == 0) x /= 3;\n \
    \       else if (y % 3 == 0) y /= 3;\n        else z /= 3;\n        return mul(mul(x\
    \ % mod, y % mod), z % mod);\n    }\n\n    static std::pair<W,U> normalize(W x,\
    \ U m) {\n        W q = x / W(m), r = x % W(m);\n        if (r < 0) { --q; r +=\
    \ m; }\n        return {q, U(r)};\n    }\n\n    Three recurse(U n, U m, W a, W\
    \ b) const {\n        const auto [A, ar] = normalize(a, m);\n        const auto\
    \ [B, br] = normalize(b, m);\n        const U h = U((UW(ar)*(n-1)+br) / m);\n\
    \        const U nn = n % mod, n2 = choose2(n);\n        Three z{};\n        if\
    \ (h != 0) {\n            // The j-th positive layer first appears at t_j.\n \
    \           const Three t = recurse(h, ar, m, W(m)-br+ar-1);\n            z.sum\
    \ = sub(mul(nn, h % mod), t.sum);\n            z.weighted = sub(mul(n2, h % mod),\
    \ t.binomial);\n            z.binomial = sub(mul(nn, choose2(h)), t.weighted);\n\
    \        }\n\n        if (A == 0 && B == 0) return z;\n        const U qa = reduce(A),\
    \ qb = reduce(B), n3 = choose3(n);\n        const U s = add(z.sum, add(mul(qa,n2),mul(qb,nn)));\n\
    \        const U g = add(z.weighted, add(mul(qa,add(add(n3,n3),n2)),mul(qb,n2)));\n\
    \        U c = add(z.binomial, add(mul(qa,z.weighted),mul(qb,z.sum)));\n     \
    \   c = add(c, mul(mul(qa,qa),n3));\n        c = add(c, mul(add(choose2(A),mul(qa,qb)),n2));\n\
    \        c = add(c, mul(nn,choose2(B)));\n        return {s,g,c};\n    }\n\npublic:\n\
    \    explicit Solver(U mod_) : mod(mod_) {}\n    AffineFloorMoments run(U n, U\
    \ m, W a, W b) const {\n        const Three z = recurse(n, m, a, b);\n       \
    \ return {z.sum,z.weighted,z.binomial,add(add(z.binomial,z.binomial),z.sum)};\n\
    \    }\n};\n} // namespace affine_floor_moments_detail\n\ninline AffineFloorMoments\
    \ affine_floor_moments(std::uint64_t n, std::uint64_t m,\n                   \
    \                            std::int64_t a, std::int64_t b,\n               \
    \                                std::uint64_t modulus) {\n    if (m == 0 || modulus\
    \ == 0) throw std::invalid_argument(\"zero floor moment modulus\");\n    if (n\
    \ == 0 || modulus == 1) return {};\n    return affine_floor_moments_detail::Solver(modulus).run(n,m,a,b);\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once\n// First and quadratic moments of an affine floor sequence\
    \ modulo any positive modulus.\n\n#include <cstdint>\n#include <stdexcept>\n#include\
    \ <utility>\n\nnamespace eez::daily {\n\nstruct AffineFloorMoments {\n    std::uint64_t\
    \ sum, index_weighted, binomial, squares;\n};\n\nnamespace affine_floor_moments_detail\
    \ {\nusing U = std::uint64_t;\nusing W = __int128_t;\nusing UW = __uint128_t;\n\
    \nclass Solver {\n    struct Three { U sum, weighted, binomial; };\n    U mod;\n\
    \n    U reduce(W x) const {\n        x %= W(mod);\n        return U(x < 0 ? x\
    \ + mod : x);\n    }\n    U add(U x, U y) const { return U((UW(x) + y) % mod);\
    \ }\n    U sub(U x, U y) const { return x >= y ? x-y : mod-(y-x); }\n    U mul(U\
    \ x, U y) const { return U(UW(x)*y % mod); }\n\n    U choose2(W x) const {\n \
    \       W y = x - 1;\n        if (x % 2 == 0) x /= 2;\n        else y /= 2;\n\
    \        return mul(reduce(x), reduce(y));\n    }\n    U choose3(U n) const {\n\
    \        if (n < 3) return 0;\n        U x = n, y = n-1, z = n-2;\n        if\
    \ (x % 2 == 0) x /= 2;\n        else if (y % 2 == 0) y /= 2;\n        else z /=\
    \ 2;\n        if (x % 3 == 0) x /= 3;\n        else if (y % 3 == 0) y /= 3;\n\
    \        else z /= 3;\n        return mul(mul(x % mod, y % mod), z % mod);\n \
    \   }\n\n    static std::pair<W,U> normalize(W x, U m) {\n        W q = x / W(m),\
    \ r = x % W(m);\n        if (r < 0) { --q; r += m; }\n        return {q, U(r)};\n\
    \    }\n\n    Three recurse(U n, U m, W a, W b) const {\n        const auto [A,\
    \ ar] = normalize(a, m);\n        const auto [B, br] = normalize(b, m);\n    \
    \    const U h = U((UW(ar)*(n-1)+br) / m);\n        const U nn = n % mod, n2 =\
    \ choose2(n);\n        Three z{};\n        if (h != 0) {\n            // The j-th\
    \ positive layer first appears at t_j.\n            const Three t = recurse(h,\
    \ ar, m, W(m)-br+ar-1);\n            z.sum = sub(mul(nn, h % mod), t.sum);\n \
    \           z.weighted = sub(mul(n2, h % mod), t.binomial);\n            z.binomial\
    \ = sub(mul(nn, choose2(h)), t.weighted);\n        }\n\n        if (A == 0 &&\
    \ B == 0) return z;\n        const U qa = reduce(A), qb = reduce(B), n3 = choose3(n);\n\
    \        const U s = add(z.sum, add(mul(qa,n2),mul(qb,nn)));\n        const U\
    \ g = add(z.weighted, add(mul(qa,add(add(n3,n3),n2)),mul(qb,n2)));\n        U\
    \ c = add(z.binomial, add(mul(qa,z.weighted),mul(qb,z.sum)));\n        c = add(c,\
    \ mul(mul(qa,qa),n3));\n        c = add(c, mul(add(choose2(A),mul(qa,qb)),n2));\n\
    \        c = add(c, mul(nn,choose2(B)));\n        return {s,g,c};\n    }\n\npublic:\n\
    \    explicit Solver(U mod_) : mod(mod_) {}\n    AffineFloorMoments run(U n, U\
    \ m, W a, W b) const {\n        const Three z = recurse(n, m, a, b);\n       \
    \ return {z.sum,z.weighted,z.binomial,add(add(z.binomial,z.binomial),z.sum)};\n\
    \    }\n};\n} // namespace affine_floor_moments_detail\n\ninline AffineFloorMoments\
    \ affine_floor_moments(std::uint64_t n, std::uint64_t m,\n                   \
    \                            std::int64_t a, std::int64_t b,\n               \
    \                                std::uint64_t modulus) {\n    if (m == 0 || modulus\
    \ == 0) throw std::invalid_argument(\"zero floor moment modulus\");\n    if (n\
    \ == 0 || modulus == 1) return {};\n    return affine_floor_moments_detail::Solver(modulus).run(n,m,a,b);\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/AffineFloorMoments.hpp
  requiredBy:
  - tests/affine_floor_moments.cpp
  timestamp: '2026-12-16 03:29:00+09:00'
  verificationStatus: LIBRARY_ALL_WA
  verifiedWith:
  - verify/verify-yosupo-math/affine_floor_moments.test.cpp
documentation_of: daily/math/AffineFloorMoments.hpp
layout: document
redirect_from:
- /library/daily/math/AffineFloorMoments.hpp
- /library/daily/math/AffineFloorMoments.hpp.html
title: daily/math/AffineFloorMoments.hpp
---
