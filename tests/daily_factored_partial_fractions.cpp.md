---
data:
  _extendedDependsOn:
  - icon: ':question:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':x:'
    path: daily/fps/FPS.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u56DB\u5247\u6F14\u7B97\u30FB\
      \u5FAE\u7A4D\u5206\u30FB\u5DE8\u5927\u6307\u6570\u30FB\u591A\u9805\u5F0F\u9664\
      \u7B97"
  - icon: ':warning:'
    path: daily/fps/FactoredPartialFractions.hpp
    title: "\u591A\u9805\u5F0F\u3079\u304D\u306E\u90E8\u5206\u5206\u6570\u5206\u89E3"
  - icon: ':x:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: daily/fps/PolynomialTools.hpp
    title: "\u591A\u9805\u5F0F\u306E Half-GCD\u30FB\u5408\u540C\u5F0F\u3068 CRT\u30FB\
      \u5270\u4F59\u74B0\u306E\u51AA\u30FB\u6709\u7406\u6BCD\u95A2\u6570\u306E\u9023\
      \u7D9A\u9805\u3068\u7D2F\u4E57\u548C"
  - icon: ':x:'
    path: daily/fps/RationalFunctionCoefficient.hpp
    title: "\u6709\u7406\u6BCD\u95A2\u6570\u306E\u6307\u5B9A\u4FC2\u6570"
  - icon: ':x:'
    path: daily/fps/SparseFormalPowerSeries.hpp
    title: "\u975E\u96F6\u9805\u304C\u5C11\u306A\u3044\u5F62\u5F0F\u7684\u51AA\u7D1A\
      \u6570\u306E\u6F14\u7B97"
  - icon: ':x:'
    path: daily/fps/TaylorShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u5E73\u884C\u79FB\u52D5"
  - icon: ':question:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':x:'
    path: daily/math/ModularSquareRoots.hpp
    title: "\u5408\u6210\u6570\u3092\u542B\u3080\u6CD5\u3067\u306E\u5E73\u65B9\u6839"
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
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/fps/FactoredPartialFractions.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/fps/FactoredPartialFractions.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <limits>\n#include <random>\n\nusing namespace eez::daily::fps998;\n\
    using Plan=FactoredPartialFractionPlan;\n\n// Oracle uses only direct coefficient\
    \ multiplication and addition, never CRT or division.\nstatic Series slow(const\
    \ Series& a,const Series& b) {\n    if (a.empty() || b.empty()) return {};\n \
    \   Series c(a.size()+b.size()-1);\n    for (usize i=0;i<a.size();++i) for (usize\
    \ j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];\n    c.trim();return c;\n}\nstatic Series\
    \ power(Series a,usize k) {\n    Series ans{1};while(k--) ans=slow(ans,a);return\
    \ ans;\n}\ntemplate<class E,class Fn> static void throws(Fn fn) {\n    try { fn();\
    \ } catch(const E&) {return;} assert(false);\n}\nstatic void small() {\n    std::mt19937\
    \ rng(123875);\n    for (int rep=0;rep<420;++rep) {\n        usize k=1+rng()%5;\n\
    \        std::vector<Plan::Factor> factors;\n        std::vector<Series> bases;\n\
    \        unsigned root=0;\n        for (usize i=0;i<k;++i) {\n            Series\
    \ b{1+rng()%17};\n            for (usize j=0,d=1+rng()%3;j<d;++j) b=slow(b,Series{-mint(root+i),1});\n\
    \            root+=4;\n            // Factors are pairwise coprime, but may have\
    \ repeated roots themselves.\n            bases.push_back(b); if (rep%2) b.resize(b.size()+2);\n\
    \            factors.push_back({b,1+rng()%5});\n        }\n        Plan plan(factors);\
    \ Series den{1};\n        for (usize i=0;i<k;++i) den=slow(den,power(bases[i],factors[i].order));\n\
    \        assert(plan.denominator()==den);\n        for (int take=0;take<3;++take)\
    \ {\n            Series whole;\n            for (usize j=0,n=rng()%6;j<n;++j)\
    \ whole.push_back(rng()%11);\n            whole.trim();\n            auto p=slow(whole,den);\n\
    \            std::vector<std::vector<Series>> expect(k);\n            for (usize\
    \ i=0;i<k;++i) {\n                Series co{1};\n                for (usize v=0;v<k;++v)\
    \ if (v!=i) co=slow(co,power(bases[v],factors[v].order));\n                expect[i].resize(factors[i].order);\n\
    \                for (usize j=factors[i].order;j>0;--j) {\n                  \
    \  Series a(bases[i].size()-1);\n                    if (take) for (auto& x:a)\
    \ x=mint(int(rng()%11)-5);\n                    a.trim(); expect[i][j-1]=a;\n\
    \                    p+=slow(a,co);\n                    co=slow(co,bases[i]);\n\
    \                }\n            }\n            p.resize(p.size()+2);\n       \
    \     auto z=plan.decompose(p);\n            assert(z.polynomial==whole && z.numerators==expect);\n\
    \        }\n    }\n}\nint main() {\n    small();\n    std::vector<Plan::Factor>\
    \ fs;\n    Plan id(fs); assert(id.denominator()==Series{1});\n    assert(id.decompose({3,0}).polynomial==Series{3}\
    \ && id.decompose({}).numerators.empty());\n    for (auto f:std::vector<Plan::Factor>{{{},1},{{8,0},2},{{1,2},0}})\
    \ {\n        fs={f};throws<std::invalid_argument>([&]{Plan x(fs);});\n    }\n\
    \    fs={{{1,1},2},{{1,2,1},3}};throws<std::invalid_argument>([&]{Plan x(fs);});\n\
    \    fs={{{0,1},std::numeric_limits<usize>::max()}};throws<std::length_error>([&]{Plan\
    \ x(fs);});\n    fs={{{1,0,1},3},{{0,1},2}};  // from the guide; bases need not\
    \ be linear\n    auto z=Plan(fs).decompose({0,0,1});\n    assert(z.numerators[0][2]==Series{1}\
    \ && z.numerators[1][0].empty());\n    // 1 / product (x-i): residue 1/(i! (-1)^(n-1-i)\
    \ (n-1-i)!).\n    constexpr usize n=4096;\n    fs.clear(); std::vector<mint> fact(n,1);\n\
    \    for (usize i=0;i<n;++i) {fs.push_back({{-mint(i),1},1}); if(i)fact[i]=fact[i-1]*i;}\n\
    \    auto a=Plan(fs).decompose({1});\n    for (usize i=0;i<n;++i) {\n        mint\
    \ sign=(n-1-i)%2 ? -1 : 1;\n        assert(a.numerators[i][0].size()==1);\n  \
    \      assert(a.numerators[i][0][0]*fact[i]*fact[n-1-i]==sign);\n    }\n    std::cout<<\"\
    1260 literal partial fractions; 4096 simple residues; empty/noncoprime/order guards\
    \ OK\\n\";\n}\n"
  dependsOn:
  - daily/fps/FactoredPartialFractions.hpp
  - daily/fps/PolynomialTools.hpp
  - daily/fps/FPS.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/SparseFormalPowerSeries.hpp
  - daily/fps/TaylorShift.hpp
  - daily/fps/RationalFunctionCoefficient.hpp
  isVerificationFile: false
  path: tests/daily_factored_partial_fractions.cpp
  requiredBy: []
  timestamp: '2026-12-21 17:25:21+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_factored_partial_fractions.cpp
layout: document
redirect_from:
- /library/tests/daily_factored_partial_fractions.cpp
- /library/tests/daily_factored_partial_fractions.cpp.html
title: tests/daily_factored_partial_fractions.cpp
---
