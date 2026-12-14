---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/convolution/ntt998.hpp
    title: ntt998
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/convolution_mod
    links:
    - https://judge.yosupo.jp/problem/convolution_mod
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
    \ fast/convolution/ntt998.hpp: line 2: #pragma once found in a non-first line\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/convolution_mod\"\n\n#include\
    \ <iostream>\n#include <vector>\n\n#include \"../../fast/convolution/ntt998.hpp\"\
    \n\nint main(){\n    std::cin.tie(nullptr);\n    std::ios::sync_with_stdio(false);\n\
    \n    std::size_t n, m;\n    std::cin >> n >> m;\n\n    using mint = eez::ntt998::mint;\n\
    \    std::vector<mint> a(n), b(m);\n\n    for(auto& x : a) std::cin >> x;\n  \
    \  for(auto& x : b) std::cin >> x;\n\n    const auto c = eez::ntt998::convolution(a,\
    \ b);\n\n    for(std::size_t i = 0; i < c.size(); ++i){\n        if(i) std::cout\
    \ << ' ';\n        std::cout << c[i];\n    }\n    std::cout << '\\n';\n}\n"
  dependsOn:
  - fast/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-convolution/yosupo-convolution-mod-ntt998.test.cpp
  requiredBy: []
  timestamp: '2026-12-14 19:41:11+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-convolution/yosupo-convolution-mod-ntt998.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-convolution/yosupo-convolution-mod-ntt998.test.cpp
- /verify/verify/verify-yosupo-convolution/yosupo-convolution-mod-ntt998.test.cpp.html
title: verify/verify-yosupo-convolution/yosupo-convolution-mod-ntt998.test.cpp
---
