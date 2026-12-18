---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: UnionFind
  - icon: ':heavy_check_mark:'
    path: daily/graph/KruskalForest.hpp
    title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
      \u68EE"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/minimum_spanning_tree
    links:
    - https://judge.yosupo.jp/problem/minimum_spanning_tree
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
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/data-structure/UnionFind.hpp: line 2: #pragma once found in a non-first\
    \ line\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/minimum_spanning_tree\"\
    \n#include <iostream>\n#include \"../../daily/graph/KruskalForest.hpp\"\nint main()\
    \ {\n    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);\n    int n,\
    \ m; std::cin >> n >> m;\n    std::vector<eez::daily::KruskalEdge> e(m);\n   \
    \ for (auto& [u, v, w] : e) std::cin >> u >> v >> w;\n    auto forest = eez::daily::kruskal_forest(n,\
    \ e);\n    std::int64_t weight = 0;\n    for (int id : forest.edge_ids) weight\
    \ += e[id].weight;\n    std::cout << weight << '\\n';\n    for (int id : forest.edge_ids)\
    \ std::cout << id << ' ';\n    std::cout << '\\n';\n}\n"
  dependsOn:
  - daily/graph/KruskalForest.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
  requiredBy: []
  timestamp: '2026-12-18 18:14:26+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
---
