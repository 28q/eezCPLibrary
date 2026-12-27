---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BinaryRetilingCost.hpp
    title: "\u4E8C\u8272\u76E4\u306E\u96A3\u63A5\u4EA4\u63DB\u3068\u4E00\u30DE\u30B9\
      \u53CD\u8EE2\u3092\u4F75\u7528\u3059\u308B\u6700\u5C0F\u8CBB\u7528\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BoxLatticeTriangleArea.hpp
    title: "\u9577\u65B9\u5F62\u5185\u306B\u6307\u5B9A\u306E\u9762\u7A4D\u3092\u3082\
      \u3064\u683C\u5B50\u4E09\u89D2\u5F62\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CrossDiagonalSwapLayout.hpp
    title: "\u884C\u30FB\u5217\u306E\u4E26\u3079\u66FF\u3048\u3067\u4E8C\u672C\u306E\
      \u5BFE\u89D2\u7DDA\u3060\u3051\u306B\u5370\u3092\u96C6\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MirrorRowLetterSelection.hpp
    title: "\u5404\u884C\u304B\u3089\u4E00\u6587\u5B57\u305A\u3064\u53D6\u308A\u8F9E\
      \u66F8\u9806\u6700\u5C0F\u306E\u56DE\u6587\u3068\u9078\u629E\u5217\u3092\u8FD4\
      \u3059"
  - icon: ':warning:'
    path: daily/algorithm/NoMonochromeCornersPalette.hpp
    title: "\u540C\u8272\u306E\u56DB\u9685\u3092\u4F5C\u3089\u306A\u304425\u8272\u4EE5\
      \u4E0B\u306E\u683C\u5B50\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedDigitFieldRoute.hpp
    title: "\u540C\u3058\u756A\u53F7\u304C\u8907\u6570\u3042\u308B\u683C\u5B50\u3067\
      \u6307\u5B9A\u9806\u306B\u5370\u3092\u8E0F\u3080\u6700\u77ED\u8DDD\u96E2\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SquareFullSideContactLimit.hpp
    title: "\u540C\u3058\u6B63\u65B9\u5F62\u3092\u91CD\u306D\u305A\u306B\u7F6E\u304F\
      \u3068\u304D\u8FBA\u5168\u4F53\u304C\u4E00\u81F4\u3059\u308B\u5BFE\u6570\u3092\
      \u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SwappedTransposeMatrixView.hpp
    title: "\u884C\u4EA4\u63DB\u30FB\u5217\u4EA4\u63DB\u30FB\u8EE2\u7F6E\u3092\u53D7\
      \u3051\u308B\u884C\u5217\u306E\u73FE\u5728\u5EA7\u6A19\u3068\u5143\u5EA7\u6A19\
      \u3092\u76F8\u4E92\u5909\u63DB\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UnequalNeighborRankCanvas.hpp
    title: "\u516B\u8FD1\u508D\u3067\u3088\u308A\u5C0F\u3055\u3044\u6570\u3068\u3088\
      \u308A\u5927\u304D\u3044\u6570\u304C\u540C\u6570\u3067\u306A\u3044\u9806\u4F4D\
      \u76E4\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UpwardActivationGridRoute.hpp
    title: "\u4EFB\u610F\u9577\u306E\u4E0A\u6607\u3060\u3051\u958B\u59CB\u6599\u304C\
      \u639B\u304B\u308B\u683C\u5B50\u306E\u6700\u5B89\u7D4C\u8DEF\u3092\u6C42\u3081\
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
    \ daily/algorithm/SwappedTransposeMatrixView.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/SwappedTransposeMatrixView.hpp\"\n#include\
    \ \"../daily/algorithm/OrderedDigitFieldRoute.hpp\"\n#include \"../daily/algorithm/MirrorRowLetterSelection.hpp\"\
    \n#include \"../daily/algorithm/UpwardActivationGridRoute.hpp\"\n#include \"../daily/algorithm/UnequalNeighborRankCanvas.hpp\"\
    \n#include \"../daily/algorithm/NoMonochromeCornersPalette.hpp\"\n#include \"\
    ../daily/algorithm/SquareFullSideContactLimit.hpp\"\n#include \"../daily/algorithm/CrossDiagonalSwapLayout.hpp\"\
    \n#include \"../daily/algorithm/BinaryRetilingCost.hpp\"\n#include \"../daily/algorithm/BoxLatticeTriangleArea.hpp\"\
    \n#include <iostream>\n#include <set>\nusing namespace eez::daily::board;\nusing\
    \ std::cin;\nusing std::cout;\nMatrix matrix(int h, int w) {\n  Matrix a(h, std::vector<int>(w));\n\
    \  for (auto &r : a) {\n    for (auto &x : r) {\n      cin >> x;\n    }\n  }\n\
    \  return a;\n}\nBits board(int h, char a = 0, char b = 0) {\n  Bits z(h);\n \
    \ for (auto &r : z) {\n    cin >> r;\n    if (a) {\n      for (char &x : r) {\n\
    \        x = x == a ? '0' : (x == b ? '1' : '?');\n      }\n    }\n  }\n  return\
    \ z;\n}\nbool ranks(const Matrix &g) {\n  int h = g.size(), w = g[0].size();\n\
    \  std::set<int> v;\n  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j <\
    \ w; ++j) {\n      int a = 0, b = 0;\n      v.insert(g[i][j]);\n      for (int\
    \ dr = -1; dr <= 1; ++dr) {\n        for (int dc = -1; dc <= 1; ++dc) {\n    \
    \      int r = i + dr, c = j + dc;\n          if (0 <= r && r < h && 0 <= c &&\
    \ c < w) {\n            a += g[r][c] < g[i][j];\n            b += g[r][c] > g[i][j];\n\
    \          }\n        }\n      }\n      if (a == b) {\n        return false;\n\
    \      }\n    }\n  }\n  return int(v.size()) == h * w && *v.begin() == 1 && *v.rbegin()\
    \ == h * w;\n}\nbool colors(const Matrix &g) {\n  int h = g.size(), w = g[0].size();\n\
    \  for (auto &r : g) {\n    for (int v : r) {\n      if (v < 1 || v > 25) {\n\
    \        return false;\n      }\n    }\n  }\n  for (int i = 0; i < h; ++i) {\n\
    \    for (int j = 0; j < i; ++j) {\n      std::set<int> same;\n      for (int\
    \ c = 0; c < w; ++c) {\n        if (g[i][c] == g[j][c] && !same.insert(g[i][c]).second)\
    \ {\n          return false;\n        }\n      }\n    }\n  }\n  return true;\n\
    }\nbool valid(const std::array<Cell, 3> &p, int w, int h, long long a) {\n  for\
    \ (auto v : p) {\n    if (v.r < 0 || v.r > h || v.c < 0 || v.c > w) {\n      return\
    \ false;\n    }\n  }\n  return std::abs(1LL * (p[1].r - p[0].r) * (p[2].c - p[0].c)\
    \ -\n                  1LL * (p[1].c - p[0].c) * (p[2].r - p[0].r)) == a;\n}\n\
    int main(int ac, char **av) {\n  if (ac != 2) {\n    return 2;\n  }\n  std::string\
    \ k = av[1];\n  int h, w;\n  if (k == \"past202005_i\") {\n    int q;\n    cin\
    \ >> h >> q;\n    SwappedTransposeMatrixView z(h, h);\n    while (q--) {\n   \
    \   int op;\n      cin >> op;\n      if (op == 3) {\n        z.transpose();\n\
    \      } else {\n        int i, j;\n        cin >> i >> j;\n        --i;\n   \
    \     --j;\n        if (op == 1) {\n          z.swap_rows(i, j);\n        } else\
    \ if (op == 2) {\n          z.swap_cols(i, j);\n        } else {\n          Cell\
    \ p = z.original({i, j});\n          cout << 1LL * p.r * h + p.c << '\\n';\n \
    \       }\n      }\n    }\n  } else if (k == \"past202004_h\") {\n    cin >> h\
    \ >> w;\n    cout << ordered_digit_field_route(board(h), \"S123456789G\").value_or(-1);\n\
    \  } else if (k == \"past202005_f\") {\n    cin >> h;\n    auto g = board(h);\n\
    \    std::string ref;\n    cin >> ref;\n    auto z = mirror_row_letter_selection(g);\n\
    \    auto ok = [&](const std::string &s) {\n      if (int(s.size()) != h) {\n\
    \        return false;\n      }\n      for (int i = 0; i < h; ++i) {\n       \
    \ if (s[i] != s[h - i - 1] || g[i].find(s[i]) == std::string::npos) {\n      \
    \    return false;\n        }\n      }\n      return true;\n    };\n    if (ref\
    \ == \"-1\" ? !z : (z && ok(ref) && ok(z->word))) {\n      cout << \"OK\";\n \
    \   }\n  } else if (k == \"zone2021_e\") {\n    cin >> h >> w;\n    auto a = matrix(h,\
    \ w - 1), b = matrix(h - 1, w);\n    cout << upward_activation_grid_route(a, b,\
    \ {0, 0}, {h - 1, w - 1});\n  } else if (k == \"arc142_b\") {\n    cin >> h;\n\
    \    auto ref = matrix(h, h);\n    if (ranks(ref) && ranks(unequal_neighbor_rank_canvas(h,\
    \ h))) {\n      cout << \"OK\";\n    }\n  } else if (k == \"arc140_e\") {\n  \
    \  cin >> h >> w;\n    auto ref = matrix(h, w);\n    if (colors(ref) && colors(no_monochrome_corners_palette(h,\
    \ w))) {\n      cout << \"OK\";\n    }\n  } else if (k == \"arc224_b\") {\n  \
    \  int t;\n    cin >> t;\n    while (t--) {\n      std::int64_t n;\n      cin\
    \ >> n;\n      cout << square_full_side_contact_limit(n).pairs << '\\n';\n   \
    \ }\n  } else if (k == \"x_squared\") {\n    cin >> h;\n    cout << (cross_diagonal_swap_layout(board(h,\
    \ '.', 'X')) ? \"POSSIBLE\" : \"IMPOSSIBLE\");\n  } else if (k == \"retiling\"\
    ) {\n    int f, s;\n    cin >> h >> w >> f >> s;\n    auto a = board(h, 'M', 'G');\n\
    \    auto b = board(h, 'M', 'G');\n    cout << binary_retiling_cost(a, b, f, s);\n\
    \  } else if (k == \"triangle_areas\") {\n    long long a;\n    cin >> w >> h\
    \ >> a;\n    std::string first;\n    cin >> first;\n    auto z = box_lattice_triangle_area(w,\
    \ h, a);\n    if (first == \"IMPOSSIBLE\") {\n      if (!z) {\n        cout <<\
    \ \"OK\";\n      }\n    } else {\n      std::array<Cell, 3> p{};\n      p[0].c\
    \ = std::stoi(first);\n      cin >> p[0].r;\n      for (int i = 1; i < 3; ++i)\
    \ {\n        cin >> p[i].c >> p[i].r;\n      }\n      if (z && valid(p, w, h,\
    \ a) && valid(*z, w, h, a)) {\n        cout << \"OK\";\n      }\n    }\n  } else\
    \ {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/SwappedTransposeMatrixView.hpp
  - daily/algorithm/OrderedDigitFieldRoute.hpp
  - daily/algorithm/MirrorRowLetterSelection.hpp
  - daily/algorithm/UpwardActivationGridRoute.hpp
  - daily/algorithm/UnequalNeighborRankCanvas.hpp
  - daily/algorithm/NoMonochromeCornersPalette.hpp
  - daily/algorithm/SquareFullSideContactLimit.hpp
  - daily/algorithm/CrossDiagonalSwapLayout.hpp
  - daily/algorithm/BinaryRetilingCost.hpp
  - daily/algorithm/BoxLatticeTriangleArea.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_39_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_39_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_39_samples.cpp
- /library/tests/sequence_grid2_39_samples.cpp.html
title: tests/sequence_grid2_39_samples.cpp
---
