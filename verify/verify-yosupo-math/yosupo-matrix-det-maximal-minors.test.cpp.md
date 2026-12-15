---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: daily/convolution/ntt998.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/arborescence_weights.hpp
    title: "\u5168\u3066\u306E\u6839\u306B\u5BFE\u3059\u308B\u6709\u5411\u5168\u57DF\
      \u6728\u306E\u91CD\u307F\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/math/maximal_minors.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u6700\u5927\u5C0F\u884C\u5217\u5F0F\u306E\u4E00\
      \u62EC\u8A08\u7B97"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/matrix_det
    links:
    - https://judge.yosupo.jp/problem/matrix_det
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
    \ daily/graph/arborescence_weights.hpp: line 2: #pragma once found in a non-first\
    \ line\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/matrix_det\"\n\n#include\
    \ \"../../daily/graph/arborescence_weights.hpp\"\n#include \"../../daily/convolution/ntt998.hpp\"\
    \n#include <iostream>\n\nint main() {\n    using eez::daily::ntt998::mint;\n \
    \   int n;\n    std::cin >> n;\n    // Make M the principal minor of the out-Laplacian\
    \ obtained by deleting n.\n    std::vector<std::tuple<int, int, mint>> edges;\n\
    \    for (int i = 0; i < n; ++i) {\n        mint sum = 0;\n        for (int j\
    \ = 0; j < n; ++j) {\n            int x;\n            std::cin >> x;\n       \
    \     sum += x;\n            if (i != j && x) edges.emplace_back(i, j, -mint(x));\n\
    \        }\n        edges.emplace_back(i, n, sum);\n    }\n    std::cout << eez::daily::arborescence_weights(n\
    \ + 1, edges).back().val() << '\\n';\n}\n"
  dependsOn:
  - daily/graph/arborescence_weights.hpp
  - daily/math/maximal_minors.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-matrix-det-maximal-minors.test.cpp
  requiredBy: []
  timestamp: '2026-12-15 22:12:18+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-matrix-det-maximal-minors.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-matrix-det-maximal-minors.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-matrix-det-maximal-minors.test.cpp.html
title: verify/verify-yosupo-math/yosupo-matrix-det-maximal-minors.test.cpp
---
