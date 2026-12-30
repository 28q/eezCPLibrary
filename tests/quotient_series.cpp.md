---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: fast/math/QuotientAlgebra.hpp
    title: "\u5546\u96C6\u5408\u4E0A\u306E Dirichlet \u7573\u307F\u8FBC\u307F\u30FB\
      \u9664\u7B97\u3068\u7D2F\u7A4D\u548C"
  - icon: ':warning:'
    path: fast/math/QuotientSeries.hpp
    title: "\u5546\u96C6\u5408\u4E0A\u306E\u30C7\u30A3\u30EA\u30AF\u30EC\u7573\u307F\
      \u8FBC\u307F\u30FB\u9006\u5143\u30FB\u51AA\u30FB\u5BFE\u6570\u30FB\u6307\u6570\
      \uFF08\u5BFE\u6570 NTT\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 400, in update\n    raise BundleErrorAt(path, i + 1, \"unable to process\
    \ #include in #if / #ifdef / #ifndef other than include guards\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ tests/quotient_series.cpp: line 2: unable to process #include in #if / #ifdef\
    \ / #ifndef other than include guards\n"
  code: "#ifdef EEZ_TEST_AVX2\n#include \"../fast/math/QuotientSeriesAvx2.hpp\"\n\
    using Series = eez::fast::QuotientSeriesAvx2;\nusing F = eez::ntt998::mint;\n\
    #else\n#include \"../fast/math/QuotientSeries.hpp\"\nusing Series = eez::fast::QuotientSeries998;\n\
    using F = eez::daily::ntt998::mint;\n#endif\n#include <cassert>\n#include <iostream>\n\
    #include <limits>\n#include <random>\n\nusing namespace eez::fast;\nusing V =\
    \ std::vector<F>;\n\ntemplate<class T>\nstruct Naive {\n    using W = std::vector<T>;\n\
    \    W operator()(const W& x,const W& y) const {\n        W z(x.size()+y.size()-1,T(0));\n\
    \        for (int i = 0; i < int(x.size()); ++i)\n            for (int j = 0;\
    \ j < int(y.size()); ++j) z[i+j] = z[i+j]+x[i]*y[j];\n        return z;\n    }\n\
    };\n\nstruct Matrix {\n    F a,b,c,d;\n    Matrix(int t) : a(t), b(0), c(0), d(t)\
    \ {}\n    Matrix(F w,F x,F y,F z) : a(w), b(x), c(y), d(z) {}\n    Matrix operator+(Matrix\
    \ y) const { return {a+y.a,b+y.b,c+y.c,d+y.d}; }\n    Matrix operator-(Matrix\
    \ y) const { return {a-y.a,b-y.b,c-y.c,d-y.d}; }\n    Matrix operator*(Matrix\
    \ y) const {\n        return {a*y.a+b*y.c,a*y.b+b*y.d,c*y.a+d*y.c,c*y.b+d*y.d};\n\
    \    }\n    bool operator==(const Matrix&) const = default;\n};\n\nvoid matrices(std::mt19937&\
    \ rng) {\n    for (int n : {1,2,7,24,25,63,64,65,1000,7777}) {\n        QuotientAlgebra<Matrix>\
    \ ref(n);\n        QuotientSeries<Matrix,Naive<Matrix>> q(n,{},64);\n        auto\
    \ f = q.zero(), g = q.zero();\n        for (auto* v : {&f,&g}) for (auto& x :\
    \ *v) x = Matrix(rng(),rng(),rng(),rng());\n        f[0] = Matrix(1,2,0,1);\n\
    \        Matrix inv(1,-2,0,1);\n        auto l = ref.product(f,g), r = ref.product(g,f);\n\
    \        assert(l == q.product(f,g) && r == q.product(g,f));\n        assert(q.solve_left(f,l,inv)\
    \ == g && q.solve_right(f,r,inv) == g);\n        assert(q.inverse(f,inv) == ref.inverse(f,inv));\n\
    \        auto x = f;\n        x[0] = Matrix(0);\n        auto y = q.compose(g,x),\
    \ z = q.zero();\n        for (auto it = g.rbegin(); it != g.rend(); ++it) {\n\
    \            z = ref.product(z,x);\n            for (auto& a : z) a = a+*it;\n\
    \        }\n        assert(y == z);\n    }\n}\n\nvoid compare(std::uint64_t n,std::mt19937&\
    \ rng,int limit = 1<<23) {\n    QuotientAlgebra<F> ref(n);\n    Series q(n,{},limit);\n\
    \    V a = q.zero(), b = a;\n    for (auto* v : {&a,&b}) for (F& x : *v) x = rng();\n\
    \    if (a[0] == F(0)) a[0] = 7;\n    V c = ref.product(a,b);\n    assert(q.product(a,b)\
    \ == c);\n    assert(q.square(a) == ref.product(a,a));\n    assert(q.solve_left(a,c)\
    \ == b);\n    assert(q.solve_right(a,c) == b);\n    assert(q.inverse(a) == ref.inverse(a,a[0].inv()));\n\
    }\n\ntemplate<class Q>\nvoid fps(const Q& q,std::mt19937& rng) {\n    auto add\
    \ = [](V a,const V& b) {\n        for (int i = 0; i < int(a.size()); ++i) a[i]\
    \ += b[i];\n        return a;\n    };\n    V f = q.zero();\n    for (F& x : f)\
    \ x = rng();\n    f[0] = 0;\n    auto g = add(q.one(),f);\n    assert(q.exp(q.log(g))\
    \ == g && q.log(q.exp(f)) == f);\n    assert(q.square(q.sqrt(g)) == g && q.pow(q.root(g,3),3)\
    \ == g);\n    assert(q.pow_unit(g,13) == q.pow(g,13));\n    assert(q.pow(f,0)\
    \ == q.one() && q.pow(f,q.degree()+1) == q.zero());\n    assert(q.pow(g,-3) ==\
    \ q.inverse(q.pow(g,3)));\n    assert(q.pow(q.one(),std::numeric_limits<long long>::min())\
    \ == q.one());\n    assert(add(q.square(q.sin(f)),q.square(q.cos(f))) == q.one());\n\
    \    assert(q.compose({},f) == q.zero());\n    V c(q.degree()+6), y = q.zero();\n\
    \    for (F& t : c) t = rng();\n    for (auto it = c.rbegin(); it != c.rend();\
    \ ++it) {\n        y = q.product(y,f);\n        for (F& v : y) v += *it;\n   \
    \ }\n    assert(q.compose(c,f) == y);\n    g[0] = 3;\n    for (auto& x : {g,f})\
    \ {\n        V sum = q.zero(), p = q.one();\n        for (int k = 0; k <= 18;\
    \ ++k) {\n            assert(q.geometric_sum(x,k) == sum);\n            assert(q.pow(x,k)\
    \ == p);\n            sum = add(sum,p);\n            p = q.product(p,x);\n   \
    \     }\n    }\n}\n\nint main() {\n    std::mt19937 rng(46819);\n    for (int\
    \ n = 1; n <= 1000; ++n) compare(n,rng);\n    for (int i = 0; i < 100; ++i) compare(1+rng()%50000,rng);\n\
    \    for (int m : {32,64,100,255,512,1000}) {\n        for (int u : {m*m,m*(m+1)})\
    \ for (int n : {u-1,u,u+1}) compare(n,rng);\n    }\n    compare(1000003,rng,512);\n\
    \    compare(100000000,rng);\n    matrices(rng);\n    for (int n : {1,2,9,23,64,100,1000,2026})\
    \ {\n        fps(Series(n),rng);\n        fps(QuotientSeries<F>(n),rng);\n   \
    \ }\n    Series q(123);\n    auto fails = [](auto f) {\n        try { f(); assert(false);\
    \ } catch (const std::invalid_argument&) {}\n    };\n    fails([&]{ q.product(q.one(),{});\
    \ });\n    fails([&]{ q.log(q.zero()); });\n    fails([&]{ q.exp(q.one()); });\n\
    \    fails([&]{ q.compose({},q.one()); });\n    fails([&]{ q.inverse(q.one(),2);\
    \ });\n    fails([&]{ q.inverse({}); });\n    fails([&]{ q.pow({},0); });\n  \
    \  fails([&]{ Series bad(5,{},32); });\n    try { q.inverse(q.zero()); assert(false);\
    \ } catch (const std::domain_error&) {}\n    std::cout << \"quotient series passed\\\
    n\";\n}\n"
  dependsOn:
  - fast/math/QuotientSeries.hpp
  - fast/math/QuotientAlgebra.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: tests/quotient_series.cpp
  requiredBy: []
  timestamp: '2026-12-30 19:08:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/quotient_series.cpp
layout: document
redirect_from:
- /library/tests/quotient_series.cpp
- /library/tests/quotient_series.cpp.html
title: tests/quotient_series.cpp
---
