---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DihedralStarClusters.hpp
    title: "\u56DB\u9023\u7D50\u6210\u5206\u306E\u4E8C\u9762\u4F53\u7FA4\u4F5C\u7528\
      \u30FB\u5E73\u884C\u79FB\u52D5\u306B\u3088\u308B\u5F62\u72B6\u5206\u985E"
  - icon: ':warning:'
    path: daily/algorithm/DownwardCascadeSelection.hpp
    title: "\u5DE6\u30FB\u53F3\u30FB\u4E0B\u65B9\u5411\u306E\u5230\u9054\u9589\u5305\
      \u306E\u524A\u9664\u306B\u3088\u308B\u6B8B\u5B58\u91CD\u307F\u548C\u6700\u5927\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/EqualLineDominoTouches.hpp
    title: "\u5168\u3066\u306E\u884C\u5217\u304C\u540C\u3058\u679A\u6570\u306E\u30C9\
      \u30DF\u30CE\u306B\u89E6\u308C\u308B\u914D\u7F6E\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExactRightEdgeMaze.hpp
    title: "\u53F3\u4E0A\u3068\u53F3\u4E0B\u3092\u7D50\u3076 K \u9802\u70B9\u306E\u683C\
      \u5B50\u5358\u7D14\u8DEF\u306E\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/MonochromaticAxisSubsets.hpp
    title: "\u884C\u96C6\u5408\u3068\u5217\u96C6\u5408\u306E\u76F4\u7A4D\u3092\u5358\
      \u8272\u306B\u3057\u3066\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PlusSilhouetteCover.hpp
    title: "\u4E8C\u5024\u30BB\u30EB\u96C6\u5408\u3092\u5341\u5B57\u5F62\u306E\u548C\
      \u96C6\u5408\u3067\u8868\u3059\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/PrescribedLineMinorities.hpp
    title: "\u5168\u884C\u30FB\u5168\u5217\u3067 min(0 \u306E\u500B\u6570,1 \u306E\
      \u500B\u6570) \u3092\u6307\u5B9A\u3057\u305F\u4E8C\u5024\u884C\u5217\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/SaddleFreeGridPermutations.hpp
    title: "\u884C\u6700\u5C0F\u304B\u3064\u5217\u6700\u5927\u306E\u30BB\u30EB\u304C\
      \u306A\u3044\u9806\u5217\u76E4\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SquaredNeighborLabelFill.hpp
    title: "\u65E2\u77E5\u306E\u5024\u3092\u4FDD\u3061\u96A3\u63A5\u5DEE\u306E\u4E8C\
      \u4E57\u548C\u304C\u6700\u5C0F\u306E\u30E9\u30D9\u30EB\u76E4\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/TargetSumRectangleCount.hpp
    title: "\u548C\u304C\u6307\u5B9A\u5024\u306B\u306A\u308B\u975E\u7A7A\u9577\u65B9\
      \u5F62\u3092\u6570\u3048\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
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
    \ daily/algorithm/SquaredNeighborLabelFill.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/SquaredNeighborLabelFill.hpp\"\n#include \"\
    ../daily/algorithm/ExactRightEdgeMaze.hpp\"\n#include \"../daily/algorithm/TargetSumRectangleCount.hpp\"\
    \n#include \"../daily/algorithm/MonochromaticAxisSubsets.hpp\"\n#include \"../daily/algorithm/SaddleFreeGridPermutations.hpp\"\
    \n#include \"../daily/algorithm/PrescribedLineMinorities.hpp\"\n#include \"../daily/algorithm/EqualLineDominoTouches.hpp\"\
    \n#include \"../daily/algorithm/DownwardCascadeSelection.hpp\"\n#include \"../daily/algorithm/PlusSilhouetteCover.hpp\"\
    \n#include \"../daily/algorithm/DihedralStarClusters.hpp\"\n#include <iostream>\n\
    #include <set>\nusing namespace eez::daily::board;\nnamespace {\nint get() {\n\
    \  int x;\n  std::cin >> x;\n  return x;\n}\nBits rows(int h) {\n  Bits a(h);\n\
    \  for (auto &x : a) {\n    std::cin >> x;\n  }\n  return a;\n}\nMatrix mat(int\
    \ h, int w) {\n  Matrix a(h, std::vector<std::int32_t>(w));\n  for (auto &row\
    \ : a) {\n    for (auto &x : row) {\n      x = get();\n    }\n  }\n  return a;\n\
    }\nbool dominoes(int n, const std::vector<std::pair<Cell, Cell>> &vs) {\n  if\
    \ (vs.empty()) {\n    return false;\n  }\n  std::set<std::pair<int, int>> used;\n\
    \  std::vector<int> rows(n), cols(n);\n  for (auto [a, b] : vs) {\n    if (std::abs(a.r\
    \ - b.r) + std::abs(a.c - b.c) != 1) {\n      return false;\n    }\n    for (Cell\
    \ p : {a, b}) {\n      if (p.r < 0 || p.r >= n || p.c < 0 || p.c >= n || !used.emplace(p.r,\
    \ p.c).second) {\n        return false;\n      }\n    }\n    ++rows[a.r];\n  \
    \  if (a.r != b.r) {\n      ++rows[b.r];\n    }\n    ++cols[a.c];\n    if (a.c\
    \ != b.c) {\n      ++cols[b.c];\n    }\n  }\n  return std::count(rows.begin(),\
    \ rows.end(), rows[0]) == n &&\n         std::count(cols.begin(), cols.end(),\
    \ rows[0]) == n;\n}\n} // namespace\nint main(int argc, char **argv) {\n  if (argc\
    \ != 2) {\n    return 1;\n  }\n  std::string s = argv[1];\n  if (s == \"abc347_g\"\
    ) {\n    int n = get();\n    auto a = mat(n, n);\n    auto [cost, b] = squared_neighbor_label_fill(a,\
    \ 5);\n    std::int64_t score = 0;\n    for (int i = 0; i < n; ++i) {\n      for\
    \ (int j = 0; j < n; ++j) {\n        int v = b[i][j];\n        if (v < 1 || v\
    \ > 5 || (a[i][j] && a[i][j] != v)) {\n          return 2;\n        }\n      \
    \  if (i) {\n          score += (v - b[i - 1][j]) * (v - b[i - 1][j]);\n     \
    \   }\n        if (j) {\n          score += (v - b[i][j - 1]) * (v - b[i][j -\
    \ 1]);\n        }\n      }\n    }\n    if (score != cost) {\n      return 2;\n\
    \    }\n    std::cout << cost;\n  } else if (s == \"abc358_f\") {\n    int h =\
    \ get(), w = get(), k = get();\n    auto p = exact_right_edge_maze(h, w, k);\n\
    \    if (!p) {\n      std::cout << \"No\";\n      return 0;\n    }\n    if (int(p->size())\
    \ != k || p->front() != Cell{0, w - 1} || p->back() != Cell{h - 1, w - 1}) {\n\
    \      return 2;\n    }\n    std::set<std::pair<int, int>> used;\n    for (int\
    \ i = 0; i < k; ++i) {\n      auto c = (*p)[i];\n      if (c.r < 0 || c.r >= h\
    \ || c.c < 0 || c.c >= w || !used.emplace(c.r, c.c).second) {\n        return\
    \ 2;\n      }\n      if (i && std::abs(c.r - (*p)[i - 1].r) + std::abs(c.c - (*p)[i\
    \ - 1].c) != 1) {\n        return 2;\n      }\n    }\n    std::cout << \"VALID\"\
    ;\n  } else if (s == \"abc461_d\") {\n    int h = get(), w = get(), k = get();\n\
    \    auto b = rows(h);\n    Matrix a(h, std::vector<std::int32_t>(w));\n    for\
    \ (int i = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n        a[i][j]\
    \ = b[i][j] - '0';\n      }\n    }\n    std::cout << target_sum_rectangle_count(a,\
    \ k);\n  } else if (s == \"typical90_bk\") {\n    int h = get(), w = get();\n\
    \    std::cout << monochromatic_axis_subsets(mat(h, w))->area;\n  } else if (s\
    \ == \"arc143_b\") {\n    int n = get();\n    std::cout << saddle_free_grid_permutations(n,\
    \ n);\n  } else if (s == \"agc038_a\") {\n    int h = get(), w = get(), a = get(),\
    \ b = get();\n    auto q = prescribed_line_minorities(h, w, a, b);\n    if (!q)\
    \ {\n      std::cout << \"-1\";\n      return 0;\n    }\n    for (auto &row :\
    \ *q) {\n      int ones = std::count(row.begin(), row.end(), '1');\n      if (std::min(ones,\
    \ w - ones) != a) {\n        return 2;\n      }\n    }\n    for (int j = 0; j\
    \ < w; ++j) {\n      int ones = 0;\n      for (auto &row : *q) {\n        ones\
    \ += row[j] == '1';\n      }\n      if (std::min(ones, h - ones) != b) {\n   \
    \     return 2;\n      }\n    }\n    std::cout << \"VALID\";\n  } else if (s ==\
    \ \"agc041_c\") {\n    int n = get();\n    auto q = equal_line_domino_touches(n);\n\
    \    if (!q) {\n      std::cout << \"-1\";\n      return 0;\n    }\n    if (!dominoes(n,\
    \ *q)) {\n      return 2;\n    }\n    std::cout << \"VALID\";\n  } else if (s\
    \ == \"abc472_g\") {\n    int h = get();\n    get();\n    std::cout << downward_cascade_selection(rows(h)).first;\n\
    \  } else if (s == \"stars\") {\n    int h = get(), w = get();\n    auto a = rows(h);\n\
    \    for (auto &row : a) {\n      for (char &c : row) {\n        c = c == '*'\
    \ ? '1' : '0';\n      }\n    }\n    auto q = plus_silhouette_cover(a);\n    if\
    \ (!q) {\n      std::cout << \"-1\";\n      return 0;\n    }\n    Bits b(h, std::string(w,\
    \ '0'));\n    for (auto [p, d] : *q) {\n      if (d < 1 || p.r - d < 0 || p.r\
    \ + d >= h || p.c - d < 0 || p.c + d >= w) {\n        return 2;\n      }\n   \
    \   for (int v = -d; v <= d; ++v) {\n        b[p.r][p.c + v] = '1';\n        b[p.r\
    \ + v][p.c] = '1';\n      }\n    }\n    if (b != a) {\n      return 2;\n    }\n\
    \    std::cout << \"VALID\";\n  } else if (s == \"sky\") {\n    get();\n    int\
    \ h = get();\n    auto m = dihedral_star_clusters(rows(h));\n    for (auto &row\
    \ : m) {\n      for (int v : row) {\n        std::cout << (v ? char('a' + v -\
    \ 1) : '0');\n      }\n      std::cout << '\\n';\n    }\n  } else {\n    return\
    \ 1;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/SquaredNeighborLabelFill.hpp
  - daily/graph/MaxFlow.hpp
  - daily/algorithm/ExactRightEdgeMaze.hpp
  - daily/algorithm/TargetSumRectangleCount.hpp
  - daily/algorithm/MonochromaticAxisSubsets.hpp
  - daily/algorithm/SaddleFreeGridPermutations.hpp
  - daily/algorithm/PrescribedLineMinorities.hpp
  - daily/algorithm/EqualLineDominoTouches.hpp
  - daily/algorithm/DownwardCascadeSelection.hpp
  - daily/algorithm/PlusSilhouetteCover.hpp
  - daily/algorithm/DihedralStarClusters.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_22_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_22_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_22_samples.cpp
- /library/tests/sequence_grid2_22_samples.cpp.html
title: tests/sequence_grid2_22_samples.cpp
---
