---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/data-structure/BitSegmentTree.hpp
    title: "\u70B9\u4EE3\u5165\u3068\u975E\u53EF\u63DB\u533A\u9593\u7A4D\u306E\u30D3\
      \u30C3\u30C8\u30BB\u30B0\u30E1\u30F3\u30C8\u6728"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/point_set_range_composite
    links:
    - https://judge.yosupo.jp/problem/point_set_range_composite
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
    \ fast/data-structure/BitSegmentTree.hpp: line 2: #pragma once found in a non-first\
    \ line\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/point_set_range_composite\"\
    \n#include \"../../fast/data-structure/BitSegmentTree.hpp\"\n#include <iostream>\n\
    #include <vector>\nstruct Affine{unsigned a,b;};\nconstexpr unsigned P=998244353;\n\
    Affine concat(Affine f,Affine g){\n    return {static_cast<unsigned>(1ull*f.a*g.a%P),static_cast<unsigned>((1ull*f.b*g.a+g.b)%P)};\n\
    }\nAffine identity(){return {1,0};}\nint main(){\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \    int n,q;std::cin>>n>>q;\n    std::vector<Affine> a(n);\n    for(auto& f:a)std::cin>>f.a>>f.b;\n\
    \    eez::fast::BitSegmentTree<Affine,concat,identity> tree(a);\n    while(q--){\n\
    \        int t,l;unsigned r,x;std::cin>>t>>l>>r>>x;\n        if(!t)tree.set(l,{r,x});\n\
    \        else{const auto f=tree.prod(l,static_cast<int>(r));std::cout<<(1ull*x*f.a+f.b)%P<<'\\\
    n';}\n    }\n}\n"
  dependsOn:
  - fast/data-structure/BitSegmentTree.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-ds/yosupo-point-set-range-composite-bit-segment.test.cpp
  requiredBy: []
  timestamp: '2026-12-18 18:04:05+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-ds/yosupo-point-set-range-composite-bit-segment.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-ds/yosupo-point-set-range-composite-bit-segment.test.cpp
- /verify/verify/verify-yosupo-ds/yosupo-point-set-range-composite-bit-segment.test.cpp.html
title: verify/verify-yosupo-ds/yosupo-point-set-range-composite-bit-segment.test.cpp
---
