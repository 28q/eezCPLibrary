---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ColorPyramidStack.hpp
    title: "\u96A3\u308A\u5408\u30462\u8272\u306E\u4E0A\u306B\u8A31\u3055\u308C\u305F\
      \u8272\u3092\u7A4D\u307F\u4E09\u89D2\u5F62\u3092\u5B8C\u6210\u3055\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctRowValueHarvest.hpp
    title: "\u540C\u884C\u3068\u540C\u5024\u306E\u91CD\u8907\u3092\u7981\u6B62\u3057\
      \u3066\u76E4\u4E0A\u306E\u5024\u306E\u7DCF\u548C\u3092\u6700\u5927\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonotoneSingleCellCut.hpp
    title: "\u53F3\u4E0B\u8DEF\u3092\u3059\u3079\u3066\u906E\u308B\u5185\u90E8\u30BB\
      \u30EB\u4E00\u3064\u3092\u898B\u3064\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrthogonalGridGraphLayout.hpp
    title: "\u4E0E\u3048\u3089\u308C\u305F\u96A3\u63A5\u95A2\u4FC2\u304C\u904E\u4E0D\
      \u8DB3\u306A\u304F\u9577\u65B9\u5F62\u683C\u5B50\u306B\u306A\u308B\u914D\u7F6E\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PaintedSkylineBoundaryScore.hpp
    title: "\u5404\u5217\u306E\u4E0A\u7AEF\u304B\u3089\u9ED2\u304F\u5857\u308A\u3001\
      \u9ED2\u306E\u6A2A\u96A3\u306B\u3042\u308B\u767D\u30DE\u30B9\u306E\u5F97\u70B9\
      \u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RowHoldClimbingRoutes.hpp
    title: "\u5404\u6BB5\u3067\u6A2A\u79FB\u52D5\u3092\u9AD8\u3005\u4E00\u5EA6\u4F7F\
      \u3046\u767B\u6500\u7D4C\u8DEF\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SimultaneousSlidingPiecePlans.hpp
    title: "\u30C1\u30A7\u30B9\u99D2\u304C\u540C\u3058\u79D2\u306B\u540C\u3058\u30DE\
      \u30B9\u3092\u8E0F\u307E\u306A\u3044\u540C\u6642\u79FB\u52D5\u8A08\u753B\u3092\
      \u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SuffixCommandSurvival.hpp
    title: "\u5168\u3066\u306E\u547D\u4EE4\u63A5\u5C3E\u8F9E\u306B\u5BFE\u3057\u3066\
      \u76E4\u5916\u306B\u51FA\u308B\u76F4\u524D\u306E\u5B9F\u884C\u53EF\u80FD\u9577\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeRookWeightMaximum.hpp
    title: "\u3061\u3087\u3046\u30693\u500B\u306E\u4E92\u3044\u306B\u5229\u304B\u306A\
      \u3044\u30EB\u30FC\u30AF\u306E\u91CD\u307F\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoTypeNeighborHappiness.hpp
    title: "\u96A3\u4EBA\u306B\u3088\u308B\u5F97\u70B9\u5909\u5316\u3092\u542B\u3080\
      \u4E8C\u7A2E\u306E\u4F4F\u4EBA\u306E\u6700\u9069\u914D\u7F6E\u3092\u6C42\u3081\
      \u308B"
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
    \ daily/algorithm/OrthogonalGridGraphLayout.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/OrthogonalGridGraphLayout.hpp\"\n#include \"\
    ../daily/algorithm/DistinctRowValueHarvest.hpp\"\n#include \"../daily/algorithm/ThreeRookWeightMaximum.hpp\"\
    \n#include \"../daily/algorithm/PaintedSkylineBoundaryScore.hpp\"\n#include \"\
    ../daily/algorithm/MonotoneSingleCellCut.hpp\"\n#include \"../daily/algorithm/SuffixCommandSurvival.hpp\"\
    \n#include \"../daily/algorithm/SimultaneousSlidingPiecePlans.hpp\"\n#include\
    \ \"../daily/algorithm/TwoTypeNeighborHappiness.hpp\"\n#include \"../daily/algorithm/ColorPyramidStack.hpp\"\
    \n#include \"../daily/algorithm/RowHoldClimbingRoutes.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nusing std::cin;\nusing std::cout;\nMatrix\
    \ mat() {\n  int h, w;\n  cin >> h >> w;\n  Matrix a(h, std::vector<int>(w));\n\
    \  for (auto &r : a) {\n    for (auto &v : r) {\n      cin >> v;\n    }\n  }\n\
    \  return a;\n}\nstd::vector<std::string> strs() {\n  int n;\n  cin >> n;\n  std::vector<std::string>\
    \ a(n);\n  for (auto &s : a) {\n    cin >> s;\n  }\n  return a;\n}\nbool matches(const\
    \ Matrix &a, int n, std::set<std::pair<int, int>> e) {\n  auto [h, w] = detail::shape(a);\n\
    \  if (h * w != n) {\n    return false;\n  }\n  std::vector<int> count(n);\n \
    \ for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      int\
    \ u = a[r][c];\n      if (u < 0 || u >= n || count[u]++) {\n        return false;\n\
    \      }\n      if (r && !e.erase(std::minmax(u, a[r - 1][c]))) {\n        return\
    \ false;\n      }\n      if (c && !e.erase(std::minmax(u, a[r][c - 1]))) {\n \
    \       return false;\n      }\n    }\n  }\n  return e.empty();\n}\nint main(int\
    \ ac, char **av) {\n  if (ac != 2) {\n    return 2;\n  }\n  std::string s = av[1];\n\
    \  if (s == \"construct-2d-grid-matching-graph-layout\") {\n    int n;\n    cin\
    \ >> n;\n    auto l = mat();\n    std::vector<std::pair<int, int>> e;\n    std::set<std::pair<int,\
    \ int>> key;\n    for (auto row : l) {\n      e.emplace_back(row[0], row[1]);\n\
    \      key.insert(std::minmax(row[0], row[1]));\n    }\n    auto expected = mat();\n\
    \    auto ans = orthogonal_grid_graph_layout(n, e);\n    if (ans && matches(*ans,\
    \ n, key) && matches(expected, n, key)) {\n      cout << \"OK\";\n    }\n  } else\
    \ if (s == \"select-cells-in-grid-with-maximum-score\") {\n    cout << distinct_row_value_harvest(mat()).score;\n\
    \  } else if (s == \"maximum-value-sum-by-placing-three-rooks-ii\") {\n    cout\
    \ << three_rook_weight_maximum(mat())->score;\n  } else if (s == \"maximum-score-from-grid-operations\"\
    ) {\n    cout << painted_skyline_boundary_score(mat());\n  } else if (s == \"\
    disconnect-path-in-a-binary-matrix-by-at-most-one-flip\") {\n    Bits b;\n   \
    \ for (auto &r : mat()) {\n      std::string t;\n      for (auto v : r) {\n  \
    \      t += char('0' + v);\n      }\n      b.push_back(t);\n    }\n    auto q\
    \ = monotone_single_cell_cut(b);\n    cout << (q.already_disconnected || q.cell.has_value());\n\
    \  } else if (s == \"execution-of-all-suffix-instructions-staying-in-a-grid\"\
    ) {\n    int n, z;\n    Cell p;\n    std::string v;\n    cin >> n >> z >> p.r\
    \ >> p.c >> v;\n    for (auto q : suffix_command_survival(n, n, p, v)) {\n   \
    \   cout << q << ' ';\n    }\n  } else if (s == \"number-of-valid-move-combinations-on-chessboard\"\
    ) {\n    auto types = strs();\n    std::vector<Cell> a;\n    for (auto &r : mat())\
    \ {\n      a.push_back({r[0] - 1, r[1] - 1});\n    }\n    cout << simultaneous_sliding_piece_plans(types,\
    \ a);\n  } else if (s == \"maximize-grid-happiness\") {\n    int h, w, i, e;\n\
    \    cin >> h >> w >> i >> e;\n    cout << two_type_neighbor_happiness(h, w, i,\
    \ e);\n  } else if (s == \"pyramid-transition-matrix\") {\n    std::string b;\n\
    \    cin >> b;\n    cout << bool(color_pyramid_stack(b, strs()));\n  } else if\
    \ (s == \"count-routes-to-climb-a-rectangular-grid\") {\n    auto a = strs();\n\
    \    int d;\n    cin >> d;\n    cout << row_hold_climbing_routes(a, d);\n  } else\
    \ {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/OrthogonalGridGraphLayout.hpp
  - daily/algorithm/DistinctRowValueHarvest.hpp
  - daily/algorithm/ThreeRookWeightMaximum.hpp
  - daily/algorithm/PaintedSkylineBoundaryScore.hpp
  - daily/algorithm/MonotoneSingleCellCut.hpp
  - daily/algorithm/SuffixCommandSurvival.hpp
  - daily/algorithm/SimultaneousSlidingPiecePlans.hpp
  - daily/algorithm/TwoTypeNeighborHappiness.hpp
  - daily/algorithm/ColorPyramidStack.hpp
  - daily/algorithm/RowHoldClimbingRoutes.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_33_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_33_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_33_samples.cpp
- /library/tests/sequence_grid2_33_samples.cpp.html
title: tests/sequence_grid2_33_samples.cpp
---
