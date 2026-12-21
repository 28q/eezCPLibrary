---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/AffineFloorMoments.hpp
    title: "\u4E00\u6B21\u5E8A\u95A2\u6570\u306E\u30E2\u30FC\u30E1\u30F3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/sum_of_floor_of_linear
    links:
    - https://judge.yosupo.jp/problem/sum_of_floor_of_linear
  bundledCode: "#line 1 \"verify/verify-yosupo-math/affine_floor_moments.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_floor_of_linear\"\n\
    #include <iostream>\n#include <limits>\n#line 2 \"daily/math/AffineFloorMoments.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/AffineFloorMoments.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 5 \"verify/verify-yosupo-math/affine_floor_moments.test.cpp\"\
    \n\nint main() {\n    using U = std::uint64_t;\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int t;\n    if (!(std::cin >> t)) return 0;\n\
    \    while (t--) {\n        U n,m;\n        std::int64_t a,b;\n        std::cin\
    \ >> n >> m >> a >> b;\n        // The stock problem's nonnegative sum is strictly\
    \ below this modulus.\n        std::cout << eez::daily::affine_floor_moments(n,m,a,b,std::numeric_limits<U>::max()).sum\
    \ << '\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/sum_of_floor_of_linear\"\
    \n#include <iostream>\n#include <limits>\n#include \"../../daily/math/AffineFloorMoments.hpp\"\
    \n\nint main() {\n    using U = std::uint64_t;\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int t;\n    if (!(std::cin >> t)) return 0;\n\
    \    while (t--) {\n        U n,m;\n        std::int64_t a,b;\n        std::cin\
    \ >> n >> m >> a >> b;\n        // The stock problem's nonnegative sum is strictly\
    \ below this modulus.\n        std::cout << eez::daily::affine_floor_moments(n,m,a,b,std::numeric_limits<U>::max()).sum\
    \ << '\\n';\n    }\n}\n"
  dependsOn:
  - daily/math/AffineFloorMoments.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/affine_floor_moments.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/affine_floor_moments.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/affine_floor_moments.test.cpp
- /verify/verify/verify-yosupo-math/affine_floor_moments.test.cpp.html
title: verify/verify-yosupo-math/affine_floor_moments.test.cpp
---
