---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingRowShiftPeriod.hpp
    title: "\u5076\u6570\u884C\u3068\u5947\u6570\u884C\u3092\u9006\u65B9\u5411\u3078\
      \u56DE\u3059\u53CD\u5FA9\u306E\u6700\u5C0F\u5468\u671F\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BatchRectangleCoverageDepth.hpp
    title: "\u8907\u6570\u306E\u9589\u9577\u65B9\u5F62\u304C\u5404\u554F\u3044\u5408\
      \u308F\u305B\u70B9\u3092\u4F55\u91CD\u306B\u8986\u3046\u304B\u4E00\u62EC\u8A08\
      \u7B97\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BoundaryPointDispersion.hpp
    title: "\u6B63\u65B9\u5F62\u306E\u5883\u754C\u4E0A\u3067K\u70B9\u9593\u306E\u6700\
      \u5C0F\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u3092\u6700\u5927\u5316\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IntegerDiskUnionRows.hpp
    title: "\u6574\u6570\u5186\u76E4\u306E\u548C\u96C6\u5408\u306B\u5165\u308B\u683C\
      \u5B50\u70B9\u3092\u91CD\u8907\u306A\u3057\u3067\u884C\u3054\u3068\u306B\u5217\
      \u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/KSmallestRowSelections.hpp
    title: "\u6574\u5217\u3057\u305F\u5404\u884C\u304B\u3089\u4E00\u3064\u305A\u3064\
      \u53D6\u308B\u7DCF\u548C\u306E\u5C0F\u3055\u3044K\u500B\u3092\u91CD\u8907\u8FBC\
      \u307F\u3067\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MaxCoordinateSteps.hpp
    title: "\u5927\u304D\u3044\u65B9\u306E\u5EA7\u6A19\u3092\u7247\u5074\u306B\u8DB3\
      \u3057\u3066\u6307\u5B9A\u70B9\u3078\u79FB\u308B\u6700\u77ED\u624B\u9806\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MinimumRowChoiceOr.hpp
    title: "\u5404\u5019\u88DC\u884C\u304B\u3089\u4E00\u9805\u3092\u9078\u3093\u3067\
      \u5168\u4F53\u306E\u30D3\u30C3\u30C8OR\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PriorityColorFlood.hpp
    title: "\u540C\u6642\u306B\u5E83\u304C\u308B\u8907\u6570\u306E\u8272\u3092\u5230\
      \u7740\u6642\u523B\u3068\u540C\u7740\u512A\u5148\u9806\u3067\u5857\u308A\u5206\
      \u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RecursiveQuadrantRanks.hpp
    title: "\u56DB\u5206\u5272\u306E\u5927\u5C0F\u9806\u3067\u4E00\u610F\u306B\u6C7A\
      \u307E\u308B\u76E4\u306E\u9806\u4F4D\u3068\u9006\u5EA7\u6A19\u3092\u76F4\u63A5\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoStripDominoTromino.hpp
    title: "\u6B20\u3051\u306E\u3042\u308B\u4E8C\u884C\u5E2F\u3092\u30C9\u30DF\u30CE\
      \u3068L\u30C8\u30ED\u30DF\u30CE\u3067\u6577\u304D\u8A70\u3081\u308B\u6570\u3092\
      \u6C42\u3081\u308B"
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
    \ daily/algorithm/PriorityColorFlood.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/PriorityColorFlood.hpp\"\n#include \"../daily/algorithm/KSmallestRowSelections.hpp\"\
    \n#include \"../daily/algorithm/MinimumRowChoiceOr.hpp\"\n#include \"../daily/algorithm/BoundaryPointDispersion.hpp\"\
    \n#include \"../daily/algorithm/MaxCoordinateSteps.hpp\"\n#include \"../daily/algorithm/IntegerDiskUnionRows.hpp\"\
    \n#include \"../daily/algorithm/AlternatingRowShiftPeriod.hpp\"\n#include \"../daily/algorithm/RecursiveQuadrantRanks.hpp\"\
    \n#include \"../daily/algorithm/TwoStripDominoTromino.hpp\"\n#include \"../daily/algorithm/BatchRectangleCoverageDepth.hpp\"\
    \n#include <iostream>\nusing namespace eez::daily::board;\nusing std::cin;\nusing\
    \ std::cout;\nint get() {\n  int x;\n  cin >> x;\n  return x;\n}\nMatrix mat()\
    \ {\n  Matrix a(get());\n  for (auto &r : a) {\n    r.resize(get());\n    for\
    \ (int &x : r) {\n      cin >> x;\n    }\n  }\n  return a;\n}\nvoid print(const\
    \ Matrix &a) {\n  cout << a.size();\n  for (auto &r : a) {\n    cout << ' ' <<\
    \ r.size();\n    for (int x : r) {\n      cout << ' ' << x;\n    }\n  }\n}\nint\
    \ main(int ac, char **av) {\n  if (ac != 2) {\n    return 2;\n  }\n  std::string\
    \ k = av[1];\n  if (k == \"lc3905\") {\n    int h = get(), w = get();\n    std::vector<FloodSource>\
    \ v;\n    for (auto &r : mat()) {\n      v.push_back({{r[0], r[1]}, r[2]});\n\
    \    }\n    print(priority_color_flood(h, w, v).color);\n  } else if (k == \"\
    lc1439\") {\n    auto a = mat();\n    int n = get();\n    cout << k_smallest_row_selections(a,\
    \ n).back();\n  } else if (k == \"lc3858\") {\n    auto a = mat();\n    std::vector<std::vector<std::uint32_t>>\
    \ v;\n    for (auto &r : a) {\n      v.emplace_back(r.begin(), r.end());\n   \
    \ }\n    cout << minimum_row_choice_or(v)->mask;\n  } else if (k == \"lc3464\"\
    ) {\n    int side = get();\n    std::vector<Cell> p;\n    for (auto &r : mat())\
    \ {\n      p.push_back({r[1], r[0]});\n    }\n    int K = get();\n    cout <<\
    \ boundary_point_dispersion(side, p, K).distance;\n  } else if (k == \"lc3609\"\
    ) {\n    int a = get(), b = get(), c = get(), d = get();\n    auto z = max_coordinate_steps({a,\
    \ b}, {c, d});\n    cout << (z ? int(z->size()) - 1 : -1);\n  } else if (k ==\
    \ \"lc2249\") {\n    std::vector<IntegerRowDisk> p;\n    for (auto &r : mat())\
    \ {\n      p.push_back({r[0], r[1], r[2]});\n    }\n    cout << integer_disk_union_rows(p).count;\n\
    \  } else if (k == \"lc2946\") {\n    auto a = mat();\n    cout << alternating_row_shift_period(a).returns_after(get());\n\
    \  } else if (k == \"lc3537\") {\n    RecursiveQuadrantRanks z(get());\n    Matrix\
    \ a(z.side(), std::vector<int>(z.side()));\n    for (int i = 0; i < z.side();\
    \ ++i) {\n      for (int j = 0; j < z.side(); ++j) {\n        a[i][j] = z.rank({i,\
    \ j});\n      }\n    }\n    print(a);\n  } else if (k == \"lc790\") {\n    int\
    \ n = get();\n    cout << two_strip_domino_tromino(std::vector<int>(n), 1000000007);\n\
    \  } else if (k == \"lc2250\") {\n    std::vector<ClosedCoverageRect> a;\n   \
    \ for (auto &r : mat()) {\n      a.push_back({0, 0, r[0], r[1]});\n    }\n   \
    \ std::vector<Cell> p;\n    for (auto &r : mat()) {\n      p.push_back({r[1],\
    \ r[0]});\n    }\n    auto z = batch_rectangle_coverage_depth(a, p);\n    cout\
    \ << z.size();\n    for (int v : z) {\n      cout << ' ' << v;\n    }\n  } else\
    \ {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/PriorityColorFlood.hpp
  - daily/algorithm/KSmallestRowSelections.hpp
  - daily/algorithm/MinimumRowChoiceOr.hpp
  - daily/algorithm/BoundaryPointDispersion.hpp
  - daily/algorithm/MaxCoordinateSteps.hpp
  - daily/algorithm/IntegerDiskUnionRows.hpp
  - daily/algorithm/AlternatingRowShiftPeriod.hpp
  - daily/algorithm/RecursiveQuadrantRanks.hpp
  - daily/algorithm/TwoStripDominoTromino.hpp
  - daily/algorithm/BatchRectangleCoverageDepth.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_43_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_43_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_43_samples.cpp
- /library/tests/sequence_grid2_43_samples.cpp.html
title: tests/sequence_grid2_43_samples.cpp
---
