---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AisleFamilySeatPacking.hpp
    title: "\u4E88\u7D04\u6E08\u307F\u30BB\u30EB\u3092\u907F\u3051\u308B\u56FA\u5B9A\
      4\u30BB\u30EB\u30D1\u30BF\u30FC\u30F3\u306E\u975E\u91CD\u8907\u6700\u5927\u914D\
      \u7F6E"
  - icon: ':warning:'
    path: daily/algorithm/AnchoredXorOrderStatistic.hpp
    title: "\u5DE6\u4E0A\u3092\u5171\u6709\u3059\u308B\u5168\u77E9\u5F62\u306EXOR\u5024\
      \u304B\u3089\u7B2CK\u4F4D\u3068\u5EA7\u6A19\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ComponentBoundaryRecolor.hpp
    title: "\u6307\u5B9A\u3057\u305F\u540C\u8272\u6210\u5206\u306E\u5883\u754C\u30BB\
      \u30EB\u3060\u3051\u3092\u5225\u306E\u8272\u306B\u5857\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DynamicCornerSquareMultiset.hpp
    title: "\u70B9\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u3092\u631F\u307F\u3001\u6307\
      \u5B9A\u9802\u70B9\u3092\u6301\u3064\u8EF8\u5E73\u884C\u6B63\u65B9\u5F62\u306E\
      \u9078\u3073\u65B9\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ParallelDiagonalOrdering.hpp
    title: "\u5E73\u884C\u306A\u659C\u3081\u5217\u305D\u308C\u305E\u308C\u3092\u6307\
      \u5B9A\u65B9\u5411\u3078\u72EC\u7ACB\u306B\u6574\u5217\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SharedLineStoneRemoval.hpp
    title: "\u540C\u884C\u30FB\u540C\u5217\u30B0\u30E9\u30D5\u306E\u9023\u7D50\u6210\
      \u5206\u3054\u3068\u306E\u4E00\u70B9\u3092\u6B8B\u3059\u6700\u5927\u524A\u9664\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/SmoothPatchAverageFilter.hpp
    title: "\u96A3\u63A5\u6FC3\u5EA6\u5DEE\u306E\u95BE\u5024\u3092\u6E80\u305F\u3059\
      3\xD73\u9818\u57DF\u3060\u3051\u3067\u753B\u50CF\u3092\u5E73\u6ED1\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/SquareSumBudgetWindow.hpp
    title: "\u5408\u8A08\u304C\u4E88\u7B97\u3092\u8D85\u3048\u306A\u3044\u975E\u8CA0\
      \u6B63\u65B9\u5F62\u306E\u6700\u5927\u8FBA\u9577"
  - icon: ':warning:'
    path: daily/algorithm/UniformRowsAfterColumnFlips.hpp
    title: "\u5217\u53CD\u8EE2\u3067\u5168\u30BB\u30EB\u304C\u540C\u3058\u5024\u306B\
      \u306A\u308B\u884C\u306E\u672C\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ValueTollFallingPath.hpp
    title: "\u51FA\u767A\u30BB\u30EB\u5024\u3068\u6B21\u306E\u5217\u3067\u901A\u884C\
      \u6599\u304C\u6C7A\u307E\u308B\u6700\u5B89\u964D\u4E0B\u8DEF"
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
    \ daily/algorithm/SquareSumBudgetWindow.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/SquareSumBudgetWindow.hpp\"\n#include \"../daily/algorithm/ValueTollFallingPath.hpp\"\
    \n#include \"../daily/algorithm/ComponentBoundaryRecolor.hpp\"\n#include \"../daily/algorithm/ParallelDiagonalOrdering.hpp\"\
    \n#include \"../daily/algorithm/UniformRowsAfterColumnFlips.hpp\"\n#include \"\
    ../daily/algorithm/SmoothPatchAverageFilter.hpp\"\n#include \"../daily/algorithm/SharedLineStoneRemoval.hpp\"\
    \n#include \"../daily/algorithm/AisleFamilySeatPacking.hpp\"\n#include \"../daily/algorithm/AnchoredXorOrderStatistic.hpp\"\
    \n#include \"../daily/algorithm/DynamicCornerSquareMultiset.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nusing std::cin;\nusing std::cout;\nMatrix\
    \ matrix() {\n  int h, w;\n  cin >> h >> w;\n  Matrix a(h, std::vector<int>(w));\n\
    \  for (auto &r : a) {\n    for (auto &v : r) {\n      cin >> v;\n    }\n  }\n\
    \  return a;\n}\nvoid print(const Matrix &a) {\n  for (auto &r : a) {\n    for\
    \ (auto x : r) {\n      cout << x << ' ';\n    }\n    cout << '\\n';\n  }\n}\n\
    int main(int ac, char **av) {\n  if (ac != 2) {\n    return 2;\n  }\n  std::string\
    \ n = av[1];\n  if (n == \"detect-squares\") {\n    int k;\n    cin >> k;\n  \
    \  DynamicCornerSquareMultiset d;\n    for (int i = 0; i < k; ++i) {\n      std::string\
    \ op;\n      Cell p;\n      cin >> op >> p.r >> p.c;\n      if (op == \"add\"\
    ) {\n        d.add(p);\n      } else if (op == \"count\") {\n        cout << d.count(p)\
    \ << ' ';\n      } else {\n        return 3;\n      }\n    }\n  } else if (n ==\
    \ \"cinema-seat-allocation\") {\n    int r;\n    cin >> r;\n    auto a = matrix();\n\
    \    std::vector<Cell> seats;\n    for (auto &row : a) {\n      seats.push_back({row[0]\
    \ - 1, row[1] - 1});\n    }\n    cout << aisle_family_seat_packing(r, seats);\n\
    \  } else {\n    auto a = matrix();\n    if (n == \"maximum-side-length-of-a-square-with-sum-less-than-or-equal-to-threshold\"\
    ) {\n      int k;\n      cin >> k;\n      cout << square_sum_budget_window(a,\
    \ k).size;\n    } else if (n == \"minimum-path-cost-in-a-grid\") {\n      auto\
    \ b = matrix();\n      cout << value_toll_falling_path(a, b)->cost;\n    } else\
    \ if (n == \"coloring-a-border\") {\n      int r, c, v;\n      cin >> r >> c >>\
    \ v;\n      print(component_boundary_recolor(a, {r, c}, v).colors);\n    } else\
    \ if (n == \"sort-the-matrix-diagonally\" || n == \"sort-matrix-by-diagonals\"\
    ) {\n      print(parallel_diagonal_ordering(a, n == \"sort-matrix-by-diagonals\"\
    , false));\n    } else if (n == \"flip-columns-for-maximum-number-of-equal-rows\"\
    ) {\n      Bits b;\n      for (auto &row : a) {\n        std::string s;\n    \
    \    for (int x : row) {\n          s += char('0' + x);\n        }\n        b.push_back(s);\n\
    \      }\n      cout << uniform_rows_after_column_flips(b).rows.size();\n    }\
    \ else if (n == \"find-the-grid-of-region-average\") {\n      int t;\n      cin\
    \ >> t;\n      print(smooth_patch_average_filter(a, t));\n    } else if (n ==\
    \ \"most-stones-removed-with-same-row-or-column\") {\n      std::vector<Cell>\
    \ p;\n      for (auto &r : a) {\n        p.push_back({r[0], r[1]});\n      }\n\
    \      cout << shared_line_stone_removal(p).erase.size();\n    } else if (n ==\
    \ \"find-kth-largest-xor-coordinate-value\") {\n      int k;\n      cin >> k;\n\
    \      std::vector<std::vector<std::uint32_t>> b;\n      for (auto &r : a) {\n\
    \        b.emplace_back(r.begin(), r.end());\n      }\n      cout << anchored_xor_order_statistic(b,\
    \ k).first;\n    } else {\n      return 2;\n    }\n  }\n}\n"
  dependsOn:
  - daily/algorithm/SquareSumBudgetWindow.hpp
  - daily/algorithm/ValueTollFallingPath.hpp
  - daily/algorithm/ComponentBoundaryRecolor.hpp
  - daily/algorithm/ParallelDiagonalOrdering.hpp
  - daily/algorithm/UniformRowsAfterColumnFlips.hpp
  - daily/algorithm/SmoothPatchAverageFilter.hpp
  - daily/algorithm/SharedLineStoneRemoval.hpp
  - daily/algorithm/AisleFamilySeatPacking.hpp
  - daily/algorithm/AnchoredXorOrderStatistic.hpp
  - daily/algorithm/DynamicCornerSquareMultiset.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_32_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_32_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_32_samples.cpp
- /library/tests/sequence_grid2_32_samples.cpp.html
title: tests/sequence_grid2_32_samples.cpp
---
