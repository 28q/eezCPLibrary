---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BoundedColumnVariationChain.hpp
    title: "\u5168\u884C\u306E\u96A3\u63A5\u5DEE\u3092\u4E0A\u9650\u4EE5\u4E0B\u306B\
      \u4FDD\u3064\u6700\u9577\u306E\u5217\u90E8\u5206\u5217\u3092\u5FA9\u5143\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/DualScanPatternCoverage.hpp
    title: "\u884C\u8D70\u67FB\u30FB\u5217\u8D70\u67FB\u306E\u4E21\u65B9\u3067\u8A9E\
      \u306E\u51FA\u73FE\u306B\u542B\u307E\u308C\u308B\u30BB\u30EB\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/FewMonotonePathCanvas.hpp
    title: "\u5358\u8ABF\u8DEF\u304C\u3061\u3087\u3046\u3069\u6307\u5B9A\u672C\u6570\
      \u306B\u306A\u308B\u969C\u5BB3\u7269\u76E4\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonotoneDigitPathInterval.hpp
    title: "\u6570\u5B57\u3092\u76E4\u306B\u4E26\u3079\u305F\u3068\u304D\u6307\u5B9A\
      \u7D4C\u8DEF\u304C\u975E\u6E1B\u5C11\u306B\u306A\u308B\u533A\u9593\u5185\u306E\
      \u6574\u6570\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ParallelRectangleSectionCuts.hpp
    title: "\u9577\u65B9\u5F62\u3092\u6A2A\u65AD\u305B\u305A\u306B\u5E73\u884C\u7DDA\
      \u3067\u6307\u5B9A\u6570\u306E\u975E\u7A7A\u533A\u753B\u3078\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PerimeterCommandRobot.hpp
    title: "\u9577\u65B9\u5F62\u306E\u7E01\u3092\u53CD\u6642\u8A08\u56DE\u308A\u306B\
      \u9032\u3080\u30ED\u30DC\u30C3\u30C8\u306E\u4F4D\u7F6E\u3068\u5230\u7740\u65B9\
      \u5411\u3092\u5F97\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RemovableDividerSquareHole.hpp
    title: "\u53D6\u308A\u9664\u3051\u308B\u4ED5\u5207\u308A\u7DDA\u304B\u3089\u6700\
      \u5927\u306E\u6B63\u65B9\u5F62\u306E\u7A74\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SlidingDistinctValueGap.hpp
    title: "\u5404\u7A93\u3067\u7570\u306A\u308B\u4E8C\u5024\u306E\u6700\u5C0F\u5DEE\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SquareAreaBisector.hpp
    title: "\u8EF8\u5E73\u884C\u6B63\u65B9\u5F62\u306E\u9762\u7A4D\u3092\u4E8C\u7B49\
      \u5206\u3059\u308B\u6700\u3082\u4F4E\u3044\u6C34\u5E73\u7DDA\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoRegionPaletteRepaint.hpp
    title: "\u6307\u5B9A\u3057\u305F\u5F62\u3068\u80CC\u666F\u3092\u7570\u306A\u308B\
      \u5358\u8272\u306B\u3059\u308B\u6700\u5C11\u5909\u66F4\u3092\u6C42\u3081\u308B"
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
    \ daily/algorithm/TwoRegionPaletteRepaint.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/TwoRegionPaletteRepaint.hpp\"\n#include \"\
    ../daily/algorithm/RemovableDividerSquareHole.hpp\"\n#include \"../daily/algorithm/SlidingDistinctValueGap.hpp\"\
    \n#include \"../daily/algorithm/ParallelRectangleSectionCuts.hpp\"\n#include \"\
    ../daily/algorithm/DualScanPatternCoverage.hpp\"\n#include \"../daily/algorithm/BoundedColumnVariationChain.hpp\"\
    \n#include \"../daily/algorithm/PerimeterCommandRobot.hpp\"\n#include \"../daily/algorithm/SquareAreaBisector.hpp\"\
    \n#include \"../daily/algorithm/FewMonotonePathCanvas.hpp\"\n#include \"../daily/algorithm/MonotoneDigitPathInterval.hpp\"\
    \n#include <iostream>\n#include <cmath>\nusing namespace eez::daily::board;\n\
    using std::cin;\nusing std::cout;\nMatrix mat() {\n  int h, w;\n  cin >> h >>\
    \ w;\n  Matrix a(h, std::vector<int>(w));\n  for (auto &r : a) {\n    for (auto\
    \ &v : r) {\n      cin >> v;\n    }\n  }\n  return a;\n}\nstd::vector<int> vi()\
    \ {\n  int n;\n  cin >> n;\n  std::vector<int> v(n);\n  for (auto &e : v) {\n\
    \    cin >> e;\n  }\n  return v;\n}\nbool paths(const std::vector<std::string>\
    \ &b, int h, int w, int k) {\n  if (detail::shape(b) != detail::Shape{h, w}) {\n\
    \    return false;\n  }\n  std::vector<int> d(w);\n  d[0] = 1;\n  for (auto &r\
    \ : b) {\n    for (int j = 0; j < w; ++j) {\n      if (r[j] == '#') {\n      \
    \  d[j] = 0;\n      } else if (r[j] == '.') {\n        if (j) {\n          d[j]\
    \ = std::min(k + 1, d[j] + d[j - 1]);\n        }\n      } else {\n        return\
    \ false;\n      }\n    }\n  }\n  return d.back() == k;\n}\nint main(int ac, char\
    \ **av) {\n  if (ac != 2) {\n    return 2;\n  }\n  std::string n = av[1];\n  if\
    \ (n == \"minimum-operations-to-write-the-letter-y-on-a-grid\") {\n    auto a\
    \ = mat();\n    cout << two_region_palette_repaint(a, letter_y_stencil(a.size())).edits;\n\
    \  } else if (n == \"maximize-area-of-square-hole-in-grid\") {\n    int h, w;\n\
    \    cin >> h >> w;\n    auto u = vi(), v = vi();\n    for (auto &x : u) {\n \
    \     --x;\n    }\n    for (auto &x : v) {\n      --x;\n    }\n    auto z = removable_divider_square_hole(h\
    \ + 1, w + 1, u, v);\n    cout << std::int64_t(z.side) * z.side;\n  } else if\
    \ (n == \"minimum-absolute-difference-in-sliding-submatrix\") {\n    auto a =\
    \ mat();\n    int k;\n    cin >> k;\n    for (auto &r : sliding_distinct_value_gap(a,\
    \ k)) {\n      for (auto v : r) {\n        cout << v << ' ';\n      }\n    }\n\
    \  } else if (n == \"check-if-grid-can-be-cut-into-sections\") {\n    int extent;\n\
    \    cin >> extent;\n    std::vector<std::array<int, 4>> b;\n    for (auto &r\
    \ : mat()) {\n      b.push_back({r[0], r[1], r[2], r[3]});\n    }\n    cout <<\
    \ bool(parallel_rectangle_section_cuts(b, 3));\n  } else if (n == \"count-cells-in-overlapping-horizontal-and-vertical-substrings\"\
    ) {\n    int h, w;\n    cin >> h >> w;\n    std::vector<std::string> a(h, std::string(w,\
    \ ' '));\n    for (auto &r : a) {\n      for (auto &c : r) {\n        cin >> c;\n\
    \      }\n    }\n    std::string s;\n    cin >> s;\n    cout << dual_scan_pattern_coverage(a,\
    \ s).count;\n  } else if (n == \"maximum-consistent-columns-in-a-grid\") {\n \
    \   auto a = mat();\n    int l;\n    cin >> l;\n    cout << bounded_column_variation_chain(a,\
    \ l).size();\n  } else if (n == \"walking-robot-simulation-ii\") {\n    int w,\
    \ h, q;\n    cin >> w >> h >> q;\n    PerimeterCommandRobot b(w, h);\n    while\
    \ (q--) {\n      std::string s;\n      cin >> s;\n      if (s == \"step\") {\n\
    \        int k;\n        cin >> k;\n        b.step(k);\n      } else if (s ==\
    \ \"getPos\") {\n        auto p = b.pose();\n        cout << p.x << ' ' << p.y\
    \ << ' ';\n      } else if (s == \"getDir\") {\n        cout << b.pose().direction\
    \ << ' ';\n      } else {\n        return 2;\n      }\n    }\n  } else if (n.starts_with(\"\
    separate-squares\")) {\n    std::vector<std::array<int, 3>> s;\n    for (auto\
    \ &r : mat()) {\n      s.push_back({r[0], r[1], r[2]});\n    }\n    double expected;\n\
    \    cin >> expected;\n    auto y = square_area_bisector(s, n == \"separate-squares-ii\"\
    );\n    if (y && std::abs(expected - (y->base_y + double(y->numerator) / y->denominator))\
    \ <= 1e-5) {\n      cout << \"OK\";\n    }\n  } else if (n.starts_with(\"create-grid-with\"\
    )) {\n    int h, w, k = 1, m;\n    cin >> h >> w;\n    if (n.find(\"-k-\") !=\
    \ std::string::npos) {\n      cin >> k;\n    }\n    cin >> m;\n    std::vector<std::string>\
    \ e(m);\n    for (auto &r : e) {\n      cin >> r;\n    }\n    auto b = few_monotone_path_canvas(h,\
    \ w, k);\n    if ((!m && !b) || (m && b && paths(*b, h, w, k) && paths(e, h, w,\
    \ k))) {\n      cout << \"OK\";\n    }\n  } else if (n == \"count-good-integers-on-a-grid-path\"\
    ) {\n    std::uint64_t l, r;\n    std::string s;\n    cin >> l >> r >> s;\n  \
    \  cout << monotone_digit_path_interval(l, r, s);\n  } else {\n    return 2;\n\
    \  }\n}\n"
  dependsOn:
  - daily/algorithm/TwoRegionPaletteRepaint.hpp
  - daily/algorithm/RemovableDividerSquareHole.hpp
  - daily/algorithm/SlidingDistinctValueGap.hpp
  - daily/algorithm/ParallelRectangleSectionCuts.hpp
  - daily/algorithm/DualScanPatternCoverage.hpp
  - daily/algorithm/BoundedColumnVariationChain.hpp
  - daily/algorithm/PerimeterCommandRobot.hpp
  - daily/algorithm/SquareAreaBisector.hpp
  - daily/algorithm/FewMonotonePathCanvas.hpp
  - daily/algorithm/MonotoneDigitPathInterval.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_34_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_34_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_34_samples.cpp
- /library/tests/sequence_grid2_34_samples.cpp.html
title: tests/sequence_grid2_34_samples.cpp
---
