---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AllDirectionLabelPaths.hpp
    title: "\u53F3\u30FB\u4E0B\u30FB\u4E21\u65B9\u5411\u306E\u672A\u5B9A\u7FA9\u30BB\
      \u30EB\u306E\u88DC\u5B8C\u3068\u5358\u8ABF\u8DEF\u306E\u7D44\u6570"
  - icon: ':warning:'
    path: daily/algorithm/BitwiseMarginBoard.hpp
    title: "\u884C\u5217\u5225\u306EAND\u30FBOR\u76EE\u6A19\u306B\u4E00\u81F4\u3059\
      \u308B64\u30D3\u30C3\u30C8\u76E4\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ConnectedColorQuantities.hpp
    title: "\u6307\u5B9A\u500B\u6570\u306E\u5404\u8272\u3092\u9023\u7D50\u306B\u3057\
      \u3066\u76E4\u3092\u5857\u308A\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctMarginMaximumBoard.hpp
    title: "\u5168\u3066\u7570\u306A\u308B\u756A\u53F7\u3067\u6307\u5B9A\u3055\u308C\
      \u305F\u884C\u6700\u5927\u30FB\u5217\u6700\u5927\u3092\u5B9F\u73FE\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NonnegativeRowColumnSummands.hpp
    title: "\u5404\u30BB\u30EB\u3092\u975E\u8CA0\u306E\u884C\u5024\u3068\u5217\u5024\
      \u306E\u548C\u306B\u5206\u89E3\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NumberedCheckerRectangleSum.hpp
    title: "\u884C\u512A\u5148\u306E\u756A\u53F7\u76E4\u304B\u3089\u5E02\u677E\u6A21\
      \u69D8\u306B\u6B8B\u308B\u5024\u306E\u77E9\u5F62\u548C\u3092\u5F97\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicWordBoardWalk.hpp
    title: "\u6307\u5B9A\u8A9E\u3092\u7E70\u308A\u8FD4\u3057\u8AAD\u3080\u7D4C\u8DEF\
      \u3067\u7D42\u70B9\u306B\u7740\u304F"
  - icon: ':warning:'
    path: daily/algorithm/PinnedRegularBinaryBoard.hpp
    title: "\u5FC5\u9808\u306E1\u3092\u4FDD\u3061\u5168\u884C\u30FB\u5168\u5217\u306B\
      \u540C\u6570\u306E1\u3092\u7F6E\u304F"
  - icon: ':warning:'
    path: daily/algorithm/ToggleDoorMazeRoute.hpp
    title: "\u6307\u5B9A\u30BB\u30EB\u3067\u72B6\u614B\u30D3\u30C3\u30C8\u3092\u53CD\
      \u8EE2\u3059\u308B\u4E8C\u7A2E\u985E\u306E\u901A\u904E\u6761\u4EF6\u4ED8\u304D\
      \u683C\u5B50\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/TwoRowDominoColorings.hpp
    title: "\u6577\u304D\u8A70\u3081\u6E08\u307F\u4E8C\u6BB5\u30C9\u30DF\u30CE\u3092\
      \u96A3\u63A5\u7570\u8272\u306B\u5857\u308B"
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
    \ daily/algorithm/BitwiseMarginBoard.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/BitwiseMarginBoard.hpp\"\n#include \"../daily/algorithm/NonnegativeRowColumnSummands.hpp\"\
    \n#include \"../daily/algorithm/ConnectedColorQuantities.hpp\"\n#include \"../daily/algorithm/TwoRowDominoColorings.hpp\"\
    \n#include \"../daily/algorithm/PinnedRegularBinaryBoard.hpp\"\n#include \"../daily/algorithm/NumberedCheckerRectangleSum.hpp\"\
    \n#include \"../daily/algorithm/ToggleDoorMazeRoute.hpp\"\n#include \"../daily/algorithm/DistinctMarginMaximumBoard.hpp\"\
    \n#include \"../daily/algorithm/AllDirectionLabelPaths.hpp\"\n#include \"../daily/algorithm/PeriodicWordBoardWalk.hpp\"\
    \n#include <iostream>\n#include <set>\nusing namespace eez::daily::board;\nnamespace\
    \ {\nint get() {\n  int x;\n  std::cin >> x;\n  return x;\n}\nBits rows(int h)\
    \ {\n  Bits a(h);\n  for (auto &x : a) {\n    std::cin >> x;\n  }\n  return a;\n\
    }\ntemplate <class T = int> auto vals(int n) {\n  std::vector<T> a(n);\n  for\
    \ (auto &x : a) {\n    std::cin >> x;\n  }\n  return a;\n}\nMatrix mat(int h,\
    \ int w) {\n  Matrix a(h);\n  for (auto &r : a) {\n    r = vals(w);\n  }\n  return\
    \ a;\n}\nbool regions(const Matrix &g, const std::vector<int> &freq) {\n  int\
    \ h = g.size(), w = g[0].size(), n = h * w;\n  std::vector<int> groups(freq.size()),\
    \ count(freq.size());\n  std::vector<bool> seen(n);\n  for (int i = 0; i < n;\
    \ ++i) {\n    int x = g[i / w][i % w] - 1;\n    if (x < 0 || x >= int(freq.size()))\
    \ {\n      return false;\n    }\n    ++count[x];\n    if (seen[i]) {\n      continue;\n\
    \    }\n    ++groups[x];\n    std::vector<int> q{i};\n    seen[i] = true;\n  \
    \  for (std::size_t z = 0; z < q.size(); ++z) {\n      int t = q[z];\n      for\
    \ (int k = 0; k < 4; ++k) {\n        int y = t / w + (k == 0) - (k == 1), u =\
    \ t % w + (k == 2) - (k == 3);\n        if (y >= 0 && y < h && u >= 0 && u < w\
    \ && !seen[y * w + u] && g[y][u] == x + 1) {\n          q.push_back(y * w + u);\n\
    \          seen[y * w + u] = true;\n        }\n      }\n    }\n  }\n  return count\
    \ == freq && std::all_of(groups.begin(), groups.end(), [](int x) { return x ==\
    \ 1; });\n}\n} // namespace\nint main(int argc, char **argv) {\n  if (argc !=\
    \ 2) {\n    return 1;\n  }\n  std::string s = argv[1];\n  if (s == \"abc164_f\"\
    ) {\n    int n = get();\n    auto r = vals(n), c = vals(n);\n    auto x = vals<std::uint64_t>(n),\
    \ y = vals<std::uint64_t>(n);\n    std::string ro(n, 'A'), co = ro;\n    for (int\
    \ i = 0; i < n; ++i) {\n      if (r[i]) {\n        ro[i] = 'O';\n      }\n   \
    \   if (c[i]) {\n        co[i] = 'O';\n      }\n    }\n    auto p = bitwise_margin_board(ro,\
    \ co, x, y);\n    if (!p) {\n      std::cout << \"-1\";\n      return 0;\n   \
    \ }\n    for (int i = 0; i < n; ++i) {\n      std::uint64_t row = r[i] ? 0 : ~std::uint64_t(0),\
    \ col = c[i] ? 0 : ~std::uint64_t(0);\n      for (int j = 0; j < n; ++j) {\n \
    \       row = r[i] ? row | (*p)[i][j] : row & (*p)[i][j];\n        col = c[i]\
    \ ? col | (*p)[j][i] : col & (*p)[j][i];\n      }\n      if (row != x[i] || col\
    \ != y[i]) {\n        return 2;\n      }\n    }\n    std::cout << \"VALID\";\n\
    \  } else if (s == \"arc115_b\") {\n    int n = get();\n    auto a = mat(n, n);\n\
    \    auto p = nonnegative_row_column_summands(a);\n    if (!p) {\n      std::cout\
    \ << \"No\";\n      return 0;\n    }\n    for (int i = 0; i < n; ++i) {\n    \
    \  for (int j = 0; j < n; ++j) {\n        if (p->first[i] < 0 || p->second[j]\
    \ < 0 ||\n            p->first[i] + std::int64_t(p->second[j]) != a[i][j]) {\n\
    \          return 2;\n        }\n      }\n    }\n    std::cout << \"VALID\";\n\
    \  } else if (s == \"arc080_b\") {\n    int h = get(), w = get(), n = get();\n\
    \    auto f = vals(n);\n    if (!regions(connected_color_quantities(h, w, f),\
    \ f)) {\n      return 2;\n    }\n    std::cout << \"VALID\";\n  } else if (s ==\
    \ \"arc081_b\") {\n    int n = get();\n    auto g = rows(2);\n    std::string\
    \ z;\n    for (int i = 0; i < n;) {\n      if (g[0][i] == g[1][i]) {\n       \
    \ z += 'V';\n        ++i;\n      } else {\n        z += 'H';\n        i += 2;\n\
    \      }\n    }\n    std::cout << two_row_domino_colorings(z, 3, 1000000007);\n\
    \  } else if (s == \"arc176_a\") {\n    int n = get(), k = get();\n    std::vector<Cell>\
    \ pins;\n    for (int j = 0; j < k; ++j) {\n      int r = get(), c = get();\n\
    \      pins.push_back({r - 1, c - 1});\n    }\n    auto v = pinned_regular_binary_board(n,\
    \ k, pins);\n    std::set<std::pair<int, int>> cs;\n    std::vector<int> r(n),\
    \ c(n);\n    for (auto [y, x] : v) {\n      if (y < 0 || y >= n || x < 0 || x\
    \ >= n || !cs.emplace(y, x).second) {\n        return 2;\n      }\n      ++r[y];\n\
    \      ++c[x];\n    }\n    for (int j = 0; j < n; ++j) {\n      if (r[j] != k\
    \ || c[j] != k) {\n        return 2;\n      }\n    }\n    for (auto [y, x] : pins)\
    \ {\n      if (!cs.contains({y, x})) {\n        return 2;\n      }\n    }\n  \
    \  std::cout << \"VALID\";\n  } else if (s == \"abc269_f\") {\n    get();\n  \
    \  int w = get();\n    for (int q = get(); q > 0; --q) {\n      int a = get(),\
    \ b = get(), c = get(), d = get();\n      std::cout << numbered_checker_rectangle_sum(w,\
    \ a - 1, c - 1, b, d, 998244353) << '\\n';\n    }\n  } else if (s == \"abc420_d\"\
    ) {\n    int h = get();\n    get();\n    std::cout << toggle_door_maze_route(rows(h));\n\
    \  } else if (s == \"abc433_e\") {\n    for (int t = get(); t > 0; --t) {\n  \
    \    int h = get(), w = get();\n      auto r = vals(h), c = vals(w);\n      auto\
    \ p = distinct_margin_maximum_board(r, c);\n      if (!p) {\n        std::cout\
    \ << \"No\\n\";\n        continue;\n      }\n      std::set<int> all;\n      std::vector<int>\
    \ mx(w);\n      for (int i = 0; i < h; ++i) {\n        if (*std::max_element((*p)[i].begin(),\
    \ (*p)[i].end()) != r[i]) {\n          return 2;\n        }\n        for (int\
    \ j = 0; j < w; ++j) {\n          int x = (*p)[i][j];\n          if (x < 1 ||\
    \ x > h * w || !all.insert(x).second) {\n            return 2;\n          }\n\
    \          mx[j] = std::max(mx[j], x);\n        }\n      }\n      if (mx != c)\
    \ {\n        return 2;\n      }\n      std::cout << \"VALID\\n\";\n    }\n  }\
    \ else if (s == \"keyence2021_c\") {\n    int h = get(), w = get(), k = get();\n\
    \    Bits a(h, std::string(w, '?'));\n    for (int j = 0; j < k; ++j) {\n    \
    \  int r = get(), c = get();\n      std::cin >> a[r - 1][c - 1];\n    }\n    std::cout\
    \ << all_direction_label_paths(a);\n  } else if (s == \"abc308_d\") {\n    int\
    \ h = get(), w = get();\n    std::cout << (periodic_word_board_walk(rows(h), \"\
    snuke\", {0, 0}, {h - 1, w - 1}) < 0 ? \"No\"\n                              \
    \                                                           : \"Yes\");\n  } else\
    \ {\n    return 1;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/BitwiseMarginBoard.hpp
  - daily/algorithm/NonnegativeRowColumnSummands.hpp
  - daily/algorithm/ConnectedColorQuantities.hpp
  - daily/algorithm/TwoRowDominoColorings.hpp
  - daily/algorithm/PinnedRegularBinaryBoard.hpp
  - daily/algorithm/NumberedCheckerRectangleSum.hpp
  - daily/algorithm/ToggleDoorMazeRoute.hpp
  - daily/algorithm/DistinctMarginMaximumBoard.hpp
  - daily/algorithm/AllDirectionLabelPaths.hpp
  - daily/algorithm/PeriodicWordBoardWalk.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_21_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_21_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_21_samples.cpp
- /library/tests/sequence_grid2_21_samples.cpp.html
title: tests/sequence_grid2_21_samples.cpp
---
