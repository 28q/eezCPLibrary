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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/affine_floor_moments.cpp\"\n#include <cassert>\n#include\
    \ <cstdint>\n#include <limits>\n#include <random>\n#include <stdexcept>\n#line\
    \ 2 \"daily/math/AffineFloorMoments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/AffineFloorMoments.hpp.html\n\
    // First and quadratic moments of an affine floor sequence modulo any positive\
    \ modulus.\n\n#line 7 \"daily/math/AffineFloorMoments.hpp\"\n#include <utility>\n\
    \nnamespace eez::daily {\n\nstruct AffineFloorMoments {\n    std::uint64_t sum,\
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
    }\n\n} // namespace eez::daily\n#line 7 \"tests/affine_floor_moments.cpp\"\n\n\
    using U = std::uint64_t;\nusing S = std::int64_t;\nusing W = __int128_t;\nusing\
    \ UW = __uint128_t;\nusing eez::daily::affine_floor_moments;\n\nvoid brute(U n,U\
    \ m,S a,S b,U mod) {\n    U sums[4]{};\n    const auto norm = [mod](W x) {\n \
    \       x %= W(mod);\n        return U(x < 0 ? x + mod : x);\n    };\n    for\
    \ (U i=0;i<n;++i) {\n        const W x=W(a)*i+b;\n        const W y=x/W(m)-(x%W(m)<0);\n\
    \        const U r=norm(y), r1=norm(y-1);\n        const U terms[] = {\n     \
    \       r, U(UW(i)*r % mod),\n            y%2==0 ? U(UW(norm(y/2))*r1%mod) : U(UW(r)*norm((y-1)/2)%mod),\n\
    \            U(UW(r)*r % mod)\n        };\n        for (int j=0;j<4;++j) sums[j]=U((UW(sums[j])+terms[j])\
    \ % mod);\n    }\n    const auto r=affine_floor_moments(n,m,a,b,mod);\n    assert(r.sum==sums[0]\
    \ && r.index_weighted==sums[1] &&\n           r.binomial==sums[2] && r.squares==sums[3]);\n\
    }\n\nint main() {\n    constexpr U umax=std::numeric_limits<U>::max();\n    constexpr\
    \ S smin=std::numeric_limits<S>::min(), smax=std::numeric_limits<S>::max();\n\
    \    for (U n=0;n<14;++n)\n      for (U m=1;m<=14;++m)\n        for (S a=-8;a<=8;++a)\n\
    \          for (S b=-8;b<=8;++b)\n            for (U mod : {U(1),U(2),U(8),U(13),umax})\
    \ brute(n,m,a,b,mod);\n    std::mt19937_64 rng(567021);\n    std::uniform_int_distribution<S>\
    \ sd(smin,smax);\n    for (int i=0;i<12000;++i) {\n        const U m=i%2 ? rng()|1\
    \ : 1+rng()%50;\n        brute(rng()%60,m,sd(rng),sd(rng),rng()|1);\n    }\n \
    \   for (S a : {smin,smax})\n      for (S b : {smin,smax})\n        for (U m :\
    \ {U(1),U(2),umax-1,umax}) brute(60,m,a,b,umax);\n\n    const auto minus_one=affine_floor_moments(umax,1,0,-1,umax-1);\n\
    \    assert(minus_one.sum==umax-2 && minus_one.index_weighted==(umax-1)/2 &&\n\
    \           minus_one.binomial==1 && minus_one.squares==1);\n    const auto high=affine_floor_moments(umax,umax,1,0,umax);\n\
    \    assert(high.sum==0 && high.index_weighted==0 && high.squares==0);\n    try\
    \ { (void)affine_floor_moments(0,0,0,0,1); assert(false); }\n    catch (const\
    \ std::invalid_argument&) {}\n    try { (void)affine_floor_moments(1,1,0,0,0);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n}\n"
  code: "#include <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    #include <stdexcept>\n#include \"../daily/math/AffineFloorMoments.hpp\"\n\nusing\
    \ U = std::uint64_t;\nusing S = std::int64_t;\nusing W = __int128_t;\nusing UW\
    \ = __uint128_t;\nusing eez::daily::affine_floor_moments;\n\nvoid brute(U n,U\
    \ m,S a,S b,U mod) {\n    U sums[4]{};\n    const auto norm = [mod](W x) {\n \
    \       x %= W(mod);\n        return U(x < 0 ? x + mod : x);\n    };\n    for\
    \ (U i=0;i<n;++i) {\n        const W x=W(a)*i+b;\n        const W y=x/W(m)-(x%W(m)<0);\n\
    \        const U r=norm(y), r1=norm(y-1);\n        const U terms[] = {\n     \
    \       r, U(UW(i)*r % mod),\n            y%2==0 ? U(UW(norm(y/2))*r1%mod) : U(UW(r)*norm((y-1)/2)%mod),\n\
    \            U(UW(r)*r % mod)\n        };\n        for (int j=0;j<4;++j) sums[j]=U((UW(sums[j])+terms[j])\
    \ % mod);\n    }\n    const auto r=affine_floor_moments(n,m,a,b,mod);\n    assert(r.sum==sums[0]\
    \ && r.index_weighted==sums[1] &&\n           r.binomial==sums[2] && r.squares==sums[3]);\n\
    }\n\nint main() {\n    constexpr U umax=std::numeric_limits<U>::max();\n    constexpr\
    \ S smin=std::numeric_limits<S>::min(), smax=std::numeric_limits<S>::max();\n\
    \    for (U n=0;n<14;++n)\n      for (U m=1;m<=14;++m)\n        for (S a=-8;a<=8;++a)\n\
    \          for (S b=-8;b<=8;++b)\n            for (U mod : {U(1),U(2),U(8),U(13),umax})\
    \ brute(n,m,a,b,mod);\n    std::mt19937_64 rng(567021);\n    std::uniform_int_distribution<S>\
    \ sd(smin,smax);\n    for (int i=0;i<12000;++i) {\n        const U m=i%2 ? rng()|1\
    \ : 1+rng()%50;\n        brute(rng()%60,m,sd(rng),sd(rng),rng()|1);\n    }\n \
    \   for (S a : {smin,smax})\n      for (S b : {smin,smax})\n        for (U m :\
    \ {U(1),U(2),umax-1,umax}) brute(60,m,a,b,umax);\n\n    const auto minus_one=affine_floor_moments(umax,1,0,-1,umax-1);\n\
    \    assert(minus_one.sum==umax-2 && minus_one.index_weighted==(umax-1)/2 &&\n\
    \           minus_one.binomial==1 && minus_one.squares==1);\n    const auto high=affine_floor_moments(umax,umax,1,0,umax);\n\
    \    assert(high.sum==0 && high.index_weighted==0 && high.squares==0);\n    try\
    \ { (void)affine_floor_moments(0,0,0,0,1); assert(false); }\n    catch (const\
    \ std::invalid_argument&) {}\n    try { (void)affine_floor_moments(1,1,0,0,0);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/math/AffineFloorMoments.hpp
  isVerificationFile: false
  path: tests/affine_floor_moments.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/affine_floor_moments.cpp
layout: document
redirect_from:
- /library/tests/affine_floor_moments.cpp
- /library/tests/affine_floor_moments.cpp.html
title: tests/affine_floor_moments.cpp
---
