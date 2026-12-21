---
data:
  _extendedDependsOn:
  - icon: ':question:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':x:'
    path: daily/math/ModularSquareRoots.hpp
    title: "\u5408\u6210\u6570\u3092\u542B\u3080\u6CD5\u3067\u306E\u5E73\u65B9\u6839"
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
    PROBLEM: https://judge.yosupo.jp/problem/sqrt_of_formal_power_series
    links:
    - https://judge.yosupo.jp/problem/sqrt_of_formal_power_series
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
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/sqrt_of_formal_power_series\"\
    \n#include \"../../fast/fps/Analytic998.hpp\"\n#include \"../../daily/math/ModularSquareRoots.hpp\"\
    \n#include <cstddef>\n#include <cstdint>\n#include <iostream>\n\nint main() {\n\
    \    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    std::size_t\
    \ n;\n    if(!(std::cin>>n)) return 0;\n    namespace ntt=eez::ntt998;\n    std::vector<ntt::mint>\
    \ a(n);\n    for(auto& x:a) { std::uint32_t t;std::cin>>t;x=ntt::mint(t); }\n\
    \    const auto root=eez::fps998::sqrt(a,n,[](ntt::mint x)->std::optional<ntt::mint>\
    \ {\n        if(const auto r=eez::daily::modular_sqrt_prime(x.val(),ntt::mint::MOD))\
    \ return ntt::mint(*r);\n        return std::nullopt;\n    });\n    if(!root)\
    \ { std::cout<<-1<<'\\n';return 0; }\n    const auto& ans=*root;\n    for(std::size_t\
    \ i=0;i<n;++i) std::cout<<ans[i].val()<<(i+1==n?'\\n':' ');\n}\n"
  dependsOn:
  - fast/fps/Analytic998.hpp
  - fast/fps/fps998.hpp
  - fast/fps/detail/fps998_inv.hpp
  - fast/fps/detail/fps998_inv_ntt.hpp
  - fast/convolution/ntt998.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-fps/yosupo-fast-analytic-sqrt.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 17:05:02+09:00'
  verificationStatus: TEST_WRONG_ANSWER
  verifiedWith: []
documentation_of: verify/verify-yosupo-fps/yosupo-fast-analytic-sqrt.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-fps/yosupo-fast-analytic-sqrt.test.cpp
- /verify/verify/verify-yosupo-fps/yosupo-fast-analytic-sqrt.test.cpp.html
title: verify/verify-yosupo-fps/yosupo-fast-analytic-sqrt.test.cpp
---
