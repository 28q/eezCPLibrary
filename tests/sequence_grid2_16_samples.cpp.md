---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DisjointLetterPermutationCompletions.hpp
    title: "\u5404\u884C\u5404\u5217\u306BA\u3068B\u30921\u500B\u305A\u3064\u7F6E\u304F\
      \u90E8\u5206\u76E4\u306E\u88DC\u5B8C\u6570"
  - icon: ':warning:'
    path: daily/algorithm/FourColorGridDerangement.hpp
    title: "\u5143\u306E\u5168\u30BB\u30EB\u3092\u5909\u3048\u306A\u304C\u3089\u96A3\
      \u63A5\u30BB\u30EB\u3092\u7570\u8272\u306B\u5857\u308A\u76F4\u3059"
  - icon: ':warning:'
    path: daily/algorithm/GuillotineSquareCuts.hpp
    title: "\u9577\u65B9\u5F62\u3092\u4E00\u8FBA\u5E73\u884C\u306E\u76F4\u7DDA\u5207\
      \u308A\u3060\u3051\u3067\u6B63\u65B9\u5F62\u306B\u3059\u308B\u6700\u5C11\u5207\
      \u65AD\u5217"
  - icon: ':warning:'
    path: daily/algorithm/IndependentRobotVacancies.hpp
    title: "\u5168\u30BB\u30EB\u3092\u51FA\u767A\u70B9\u3068\u3059\u308B\u72EC\u7ACB\
      \u30E9\u30F3\u30C0\u30E0\u30A6\u30A9\u30FC\u30AF\u5F8C\u306E\u7A7A\u30BB\u30EB\
      \u6570\u306E\u671F\u5F85\u5024"
  - icon: ':warning:'
    path: daily/algorithm/KnightCircuitEight.hpp
    title: "8\xD78\u306E\u3069\u306E\u958B\u59CB\u30DE\u30B9\u304B\u3089\u3067\u3082\
      \u9589\u3058\u305F\u30CA\u30A4\u30C8\u5168\u5468\u8DEF\u3092\u8FD4\u3059"
  - icon: ':warning:'
    path: daily/algorithm/NonattackingBishopCounts.hpp
    title: "\u969C\u5BB3\u306E\u306A\u3044\u6B63\u65B9\u5F62\u306B\u4E92\u3044\u306B\
      \u53D6\u308C\u306A\u3044\u30D3\u30B7\u30E7\u30C3\u30D7\u3092K\u500B\u7F6E\u304F\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/NorthWestMexGrid.hpp
    title: "\u884C\u306E\u5DE6\u3068\u5217\u306E\u4E0A\u306B\u898B\u3048\u306A\u3044\
      \u6700\u5C0F\u975E\u8CA0\u6574\u6570\u3092\u7F6E\u304F\u683C\u5B50\u3092\u69CB\
      \u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/QuadrantKnightDistance.hpp
    title: "\u7B2C1\u8C61\u9650\u304B\u3089\u51FA\u3089\u308C\u306A\u3044\u30CA\u30A4\
      \u30C8\u3092\u539F\u70B9\u3078\u904B\u3076\u6700\u5C11\u624B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SparseTrapMonotonePaths.hpp
    title: "\u758E\u306A\u7981\u6B62\u30BB\u30EB\u4ED8\u304D\u5DE8\u5927\u683C\u5B50\
      \u306E\u53F3\u4E0B\u5358\u8ABF\u8DEF\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SquareColorSymmetryClasses.hpp
    title: "\u56DE\u8EE2\u307E\u305F\u306F\u93E1\u6620\u3067\u4E00\u81F4\u3059\u308B\
      \u6B63\u65B9\u5F62\u306E\u5857\u308A\u5206\u3051\u3092\u540C\u4E00\u8996\u3057\
      \u3066\u6570\u3048\u308B"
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
    \ daily/algorithm/NorthWestMexGrid.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/NorthWestMexGrid.hpp\"\n#include \"../daily/algorithm/FourColorGridDerangement.hpp\"\
    \n#include \"../daily/algorithm/GuillotineSquareCuts.hpp\"\n#include \"../daily/algorithm/SparseTrapMonotonePaths.hpp\"\
    \n#include \"../daily/algorithm/DisjointLetterPermutationCompletions.hpp\"\n#include\
    \ \"../daily/algorithm/QuadrantKnightDistance.hpp\"\n#include \"../daily/algorithm/KnightCircuitEight.hpp\"\
    \n#include \"../daily/algorithm/IndependentRobotVacancies.hpp\"\n#include \"../daily/algorithm/NonattackingBishopCounts.hpp\"\
    \n#include \"../daily/algorithm/SquareColorSymmetryClasses.hpp\"\n#include <iostream>\n\
    #include <iomanip>\n#include <set>\nusing namespace eez::daily::board;\nnamespace\
    \ {\nint get() {\n  int x;\n  std::cin >> x;\n  return x;\n}\nBits rows(int h)\
    \ {\n  Bits a(h);\n  for (auto &row : a) {\n    std::cin >> row;\n  }\n  return\
    \ a;\n}\n} // namespace\nint main(int argc, char **argv) {\n  if (argc != 2) {\n\
    \    return 1;\n  }\n  std::string s = argv[1];\n  if (s == \"mex\") {\n    int\
    \ n = get();\n    for (auto row : north_west_mex_window(0, 0, n, n)) {\n     \
    \ for (auto x : row) {\n        std::cout << x << ' ';\n      }\n      std::cout\
    \ << '\\n';\n    }\n  } else if (s == \"mexq\") {\n    std::uint64_t a, b;\n \
    \   std::cin >> a >> b;\n    std::cout << north_west_mex_cell(a - 1, b - 1);\n\
    \  } else if (s == \"color\") {\n    int h = get(), w = get();\n    auto g = rows(h),\
    \ a = four_color_grid_derangement(g);\n    for (int r = 0; r < h; ++r) {\n   \
    \   for (int c = 0; c < w; ++c) {\n        char v = a.at(r).at(c);\n        if\
    \ (v < 'A' || v > 'D' || v == g[r][c] || (r && v == a[r - 1][c]) ||\n        \
    \    (c && v == a[r][c - 1])) {\n          return 2;\n        }\n      }\n   \
    \ }\n    std::cout << \"VALID\";\n  } else if (s == \"cut\") {\n    int h = get(),\
    \ w = get();\n    std::cout << guillotine_square_cuts(h, w).size();\n  } else\
    \ if (s == \"trap\") {\n    int n = get(), k = get();\n    std::vector<Cell> b;\n\
    \    while (k--) {\n      b.push_back({get() - 1, get() - 1});\n    }\n    std::cout\
    \ << sparse_trap_monotone_paths(n, n, b);\n  } else if (s == \"two\") {\n    std::cout\
    \ << disjoint_letter_permutation_completions(rows(get()));\n  } else if (s ==\
    \ \"knightq\") {\n    int t = get();\n    while (t--) {\n      std::int64_t x,\
    \ y;\n      std::cin >> x >> y;\n      std::cout << quadrant_knight_distance(x\
    \ - 1, y - 1) << '\\n';\n    }\n  } else if (s == \"tour\") {\n    int x = get(),\
    \ y = get();\n    Cell start{y - 1, x - 1};\n    auto a = knight_circuit_eight(start);\n\
    \    if (a[0] != start) {\n      return 2;\n    }\n    std::set<std::pair<int,\
    \ int>> vis;\n    for (int i = 0; i < 64; ++i) {\n      auto p = a[i], q = a[(i\
    \ + 1) % 64];\n      int r = p.r - q.r, c = p.c - q.c;\n      if (p.r < 0 || p.r\
    \ >= 8 || p.c < 0 || p.c >= 8 || !vis.emplace(p.r, p.c).second ||\n          r\
    \ * r + c * c != 5) {\n        return 2;\n      }\n    }\n    std::cout << \"\
    VALID\";\n  } else if (s == \"orbit\") {\n    std::cout << square_color_symmetry_classes(get(),\
    \ 2).rotations;\n  } else if (s == \"robots\") {\n    std::cout << std::fixed\
    \ << std::setprecision(6)\n              << independent_robot_vacancies(8, 8,\
    \ get()).expected;\n  } else if (s == \"bishops\") {\n    int n = get(), k = get();\n\
    \    std::cout << nonattacking_bishop_counts(n, k, 1000000007);\n  } else {\n\
    \    return 1;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/NorthWestMexGrid.hpp
  - daily/algorithm/FourColorGridDerangement.hpp
  - daily/algorithm/GuillotineSquareCuts.hpp
  - daily/algorithm/SparseTrapMonotonePaths.hpp
  - daily/algorithm/DisjointLetterPermutationCompletions.hpp
  - daily/algorithm/QuadrantKnightDistance.hpp
  - daily/algorithm/KnightCircuitEight.hpp
  - daily/algorithm/IndependentRobotVacancies.hpp
  - daily/algorithm/NonattackingBishopCounts.hpp
  - daily/algorithm/SquareColorSymmetryClasses.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_16_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_16_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_16_samples.cpp
- /library/tests/sequence_grid2_16_samples.cpp.html
title: tests/sequence_grid2_16_samples.cpp
---
