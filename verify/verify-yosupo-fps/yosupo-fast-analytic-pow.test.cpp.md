---
data:
  _extendedDependsOn:
  - icon: ':question:'
    path: fast/convolution/ntt998.hpp
    title: ntt998
  - icon: ':x:'
    path: fast/fps/Analytic998.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u6307\u6570\u30FB\u5BFE\u6570\
      \u30FB\u51AA\u30FB\u5E73\u65B9\u6839\uFF08fast\uFF09"
  - icon: ':x:'
    path: fast/fps/detail/fps998_inv.hpp
    title: fast/fps/detail/fps998_inv.hpp
  - icon: ':x:'
    path: fast/fps/detail/fps998_inv_ntt.hpp
    title: fast/fps/detail/fps998_inv_ntt.hpp
  - icon: ':x:'
    path: fast/fps/fps998.hpp
    title: "FPS \u9006\u5143\uFF08fast\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: true
  _pathExtension: cpp
  _verificationStatusIcon: ':x:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/pow_of_formal_power_series
    links:
    - https://judge.yosupo.jp/problem/pow_of_formal_power_series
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
    \ fast/fps/Analytic998.hpp: line 2: #pragma once found in a non-first line\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/pow_of_formal_power_series\"\
    \n#include \"../../fast/fps/Analytic998.hpp\"\n#include <iostream>\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n    std::size_t\
    \ n; if(!(std::cin>>n))return 0;\n    std::uint64_t k;std::cin>>k;\n    using\
    \ namespace eez::fps998;\n    poly f(n);for(auto& x:f)std::cin>>x;\n    const\
    \ auto g=pow(f,k,n);\n    for(std::size_t i=0;i<n;++i)std::cout<<g[i].val()<<(i+1==n?'\\\
    n':' ');\n}\n"
  dependsOn:
  - fast/fps/Analytic998.hpp
  - fast/fps/fps998.hpp
  - fast/fps/detail/fps998_inv.hpp
  - fast/fps/detail/fps998_inv_ntt.hpp
  - fast/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-fps/yosupo-fast-analytic-pow.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 17:05:02+09:00'
  verificationStatus: TEST_WRONG_ANSWER
  verifiedWith: []
documentation_of: verify/verify-yosupo-fps/yosupo-fast-analytic-pow.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-fps/yosupo-fast-analytic-pow.test.cpp
- /verify/verify/verify-yosupo-fps/yosupo-fast-analytic-pow.test.cpp.html
title: verify/verify-yosupo-fps/yosupo-fast-analytic-pow.test.cpp
---
