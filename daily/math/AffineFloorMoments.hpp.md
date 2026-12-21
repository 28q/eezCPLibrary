---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/affine_floor_moments.cpp
    title: tests/affine_floor_moments.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/affine_floor_moments.test.cpp
    title: verify/verify-yosupo-math/affine_floor_moments.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/AffineFloorMoments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/AffineFloorMoments.hpp
  bundledCode: "#line 2 \"daily/math/AffineFloorMoments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/AffineFloorMoments.hpp.html\n\
    // First and quadratic moments of an affine floor sequence modulo any positive\
    \ modulus.\n\n#include <cstdint>\n#include <stdexcept>\n#include <utility>\n\n\
    namespace eez::daily {\n\nstruct AffineFloorMoments {\n    std::uint64_t sum,\
    \ index_weighted, binomial, squares;\n};\n\nnamespace affine_floor_moments_detail\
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/AffineFloorMoments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/AffineFloorMoments.hpp.html\n\
    // First and quadratic moments of an affine floor sequence modulo any positive\
    \ modulus.\n\n#include <cstdint>\n#include <stdexcept>\n#include <utility>\n\n\
    namespace eez::daily {\n\nstruct AffineFloorMoments {\n    std::uint64_t sum,\
    \ index_weighted, binomial, squares;\n};\n\nnamespace affine_floor_moments_detail\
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
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/affine_floor_moments.test.cpp
documentation_of: daily/math/AffineFloorMoments.hpp
layout: document
title: "\u4E00\u6B21\u5E8A\u95A2\u6570\u306E\u30E2\u30FC\u30E1\u30F3\u30C8"
---

長さ $n$ の床関数列 $y_i=\lfloor(ai+b)/m\rfloor$（$0\le i<n$）と出力の法に対して、値の和、添字を重みとする和、二次の和を剰余で求める。

## API

- `affine_floor_moments(n,m,a,b,modulus)`：
  `n,m,modulus` は符号なし64ビット、`a,b` は符号付き64ビットです。
  `m` と `modulus` は正でなければならず、0なら `invalid_argument`。
  `n==0` または `modulus==1` なら、正の法を確認したうえで全フィールド0。$m$ は床の分母、`modulus` は出力だけに適用する法。負の分子の床は負の無限大方向に丸める。
- 結果の `sum` は $\sum_i y_i$、`index_weighted` は $\sum_i i y_i$、
  `binomial` は $\sum_i y_i(y_i-1)/2$、`squares` は $\sum_i y_i^2$。
  各値は `[0,modulus)` の剰余です。偶数法・合成数法も使えます。

係数を m でユークリッド除算し、正規化した単調列を等高線の位置で数え直します。
位置の列も一次床関数で、再帰ごとに法がユークリッドの互除法と同じ順に減ります。
時間と追加領域は $m\ge2$ で $O(\log m)$、$m=1$ は定数。内部計算には GCC / Clang の128ビット整数型を使う。
2や3で割る場合は整数の因子を先に割るため、法の下で逆元を必要としません。

```cpp
#include <cassert>
#include "daily/math/AffineFloorMoments.hpp"

int main() {
    // Floors: -1, 1, 2.
    const auto r = eez::daily::affine_floor_moments(3, 2, 3, -1, 12);
    assert(r.sum == 2 && r.index_weighted == 5);
    assert(r.binomial == 2 && r.squares == 6);
}
```

Library Checker の [Sum of Floor of Linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear)
で確認できるのは `sum` の射影です。他の項は直接計算との比較で検証します。
