---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ApproachSignedArrowMaze.hpp
    title: "\u9032\u5165\u65B9\u5411\u5225\u306E\u77E2\u5370\u306B\u5F93\u3046\u4EA4\
      \u5DEE\u70B9\u8FF7\u8DEF\u306E\u6700\u77ED\u7D4C\u8DEF\u3092\u5FA9\u5143\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/CenterReturnBilliards.hpp
    title: "\u9577\u65B9\u5F62\u53F0\u306E\u4E2D\u592E\u3078\u623B\u308B\u53CD\u5C04\
      \u56DE\u6570\u304B\u3089\u521D\u901F\u3068\u89D2\u5EA6\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ColoredShapeOverprint.hpp
    title: "\u5186\u3068\u6B63\u65B9\u5F62\u306E\u6DF7\u8272\u5370\u5237\u304B\u3089\
      \u6307\u5B9A\u70B9\u306ERGB\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CongruentSquareSheetChoice.hpp
    title: "\u540C\u3058\u5927\u304D\u3055\u306E\u6B63\u65B9\u5F62\u3092\u6307\u5B9A\
      \u679A\u6570\u5207\u308A\u51FA\u305B\u308B\u6700\u826F\u306E\u539F\u7D19\u3092\
      \u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/FilledPolygonInkGroups.hpp
    title: "\u5857\u308A\u3064\u3076\u3057\u305F\u591A\u89D2\u5F62\u304C\u4F5C\u308B\
      \u9023\u7D50\u306A\u30A4\u30F3\u30AF\u9818\u57DF\u3092\u5206\u985E\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MorleyTrisectorTriangle.hpp
    title: "\u96A3\u308A\u5408\u3046\u5185\u89D2\u4E09\u7B49\u5206\u7DDA\u304B\u3089\
      \u30E2\u30FC\u30EA\u30FC\u306E\u6B63\u4E09\u89D2\u5F62\u3092\u69CB\u6210\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/NestedCircularOrbits.hpp
    title: "\u5165\u308C\u5B50\u306E\u5186\u8ECC\u9053\u3092\u6301\u3064\u5168\u3066\
      \u306E\u5929\u4F53\u306E\u4F4D\u7F6E\u3092\u6642\u523B\u3054\u3068\u306B\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OffsetMemoryPairLayouts.hpp
    title: "\u6307\u5B9A\u76F8\u5BFE\u4F4D\u7F6E\u3092\u6E80\u305F\u3059\u795E\u7D4C\
      \u8870\u5F31\u306E\u30DA\u30A2\u914D\u7F6E\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OverlappingSquareCarpets.hpp
    title: "\u50B7\u30BB\u30EB\u3060\u3051\u3092\u91CD\u306A\u308A\u53EF\u306E\u6B63\
      \u65B9\u5F62\u3067\u8986\u3046\u6700\u5C11\u679A\u6570\u3068\u914D\u7F6E\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TangentCircleRingGaps.hpp
    title: "\u5186\u306E\u5185\u5074\u306B\u7B49\u5186\u306E\u74B0\u3092\u4F5C\u3063\
      \u305F\u3068\u304D\u306E\u534A\u5F84\u3068\u4E2D\u5FC3\u5074\u30FB\u5916\u5074\
      \u306E\u3059\u304D\u9593\u9762\u7A4D\u3092\u6C42\u3081\u308B"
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
    \ daily/algorithm/TangentCircleRingGaps.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/TangentCircleRingGaps.hpp\"\n#include \"../daily/algorithm/CenterReturnBilliards.hpp\"\
    \n#include \"../daily/algorithm/NestedCircularOrbits.hpp\"\n#include \"../daily/algorithm/ColoredShapeOverprint.hpp\"\
    \n#include \"../daily/algorithm/MorleyTrisectorTriangle.hpp\"\n#include \"../daily/algorithm/CongruentSquareSheetChoice.hpp\"\
    \n#include \"../daily/algorithm/FilledPolygonInkGroups.hpp\"\n#include \"../daily/algorithm/ApproachSignedArrowMaze.hpp\"\
    \n#include \"../daily/algorithm/OverlappingSquareCarpets.hpp\"\n#include \"../daily/algorithm/OffsetMemoryPairLayouts.hpp\"\
    \n#include <iostream>\n#include <sstream>\nusing namespace eez::daily::board;\n\
    using std::cin;\nusing std::cout;\nint take() {\n  int x;\n  cin >> x;\n  return\
    \ x;\n}\nlong double realnum() {\n  long double x;\n  cin >> x;\n  return x;\n\
    }\nint main(int argc, char **argv) {\n  if (argc != 2) {\n    return 1;\n  }\n\
    \  std::string k = argv[1];\n  auto eq = [](auto a, auto b, long double e) { return\
    \ std::abs(a - b) <= e; };\n  if (k == \"uva10283\") {\n    int r = take(), n\
    \ = take();\n    auto z = tangent_circle_ring_gaps(r, n);\n    bool ok = true;\n\
    \    for (auto x : {z.radius, z.center_area, z.rim_area}) {\n      if (!eq(x,\
    \ realnum(), 1e-7L)) {\n        ok = false;\n      }\n    }\n    if (ok) {\n \
    \     cout << \"OK\";\n    }\n  } else if (k == \"uva10387\") {\n    int w = take(),\
    \ h = take(), s = take(), m = take(), n = take();\n    auto z = center_return_billiards(w,\
    \ h, s, m, n);\n    long double ans = realnum(), v = realnum();\n    if (eq(z.degrees,\
    \ ans, .0051L) && eq(z.speed, v, .0051L)) {\n      cout << \"OK\";\n    }\n  }\
    \ else if (k == \"uva10466\") {\n    int n = take(), t = take();\n    std::vector<CircularOrbit>\
    \ a(n);\n    for (auto &x : a) {\n      x = {take(), take()};\n    }\n    bool\
    \ ok = true;\n    for (auto p : nested_circular_orbits(a, t)) {\n      if (!eq(std::abs(p),\
    \ realnum(), .000051L)) {\n        ok = false;\n      }\n    }\n    if (ok) {\n\
    \      cout << \"OK\";\n    }\n  } else if (k == \"uva10823\") {\n    int n =\
    \ take(), q = take();\n    std::vector<ColorInkShape> a(n);\n    for (auto &z\
    \ : a) {\n      std::string t;\n      cin >> t;\n      z = {t == \"CIRCLE\", take(),\
    \ take(), take(), {take(), take(), take()}};\n    }\n    while (q--) {\n     \
    \ int x = take(), y = take();\n      for (auto c : colored_shape_overprint(a,\
    \ x, y)) {\n        cout << c << \" \";\n      }\n    }\n  } else if (k == \"\
    uva11178\") {\n    std::array<MorleyPoint, 3> p;\n    for (auto &v : p) {\n  \
    \    v = {realnum(), realnum()};\n    }\n    bool ok = true;\n    for (auto z\
    \ : morley_trisector_triangle(p[0], p[1], p[2])) {\n      auto x = realnum(),\
    \ y = realnum();\n      if (std::abs(z - MorleyPoint{x, y}) > 1e-5L) {\n     \
    \   ok = false;\n      }\n    }\n    if (ok) {\n      cout << \"OK\";\n    }\n\
    \  } else if (k == \"uva11207\") {\n    std::vector<std::pair<int, int>> s(take());\n\
    \    for (auto &z : s) {\n      z = {take(), take()};\n    }\n    cout << congruent_square_sheet_choice(s,\
    \ 4).sheet + 1;\n  } else if (k == \"uva11665\") {\n    std::vector<std::vector<InkPolygonPoint>>\
    \ p(take());\n    for (auto &r : p) {\n      r.resize(take());\n      for (auto\
    \ &z : r) {\n        z = {take(), take()};\n      }\n    }\n    cout << filled_polygon_ink_groups(p).count;\n\
    \  } else if (k == \"uva816\") {\n    Cell s{take() - 1, take() - 1};\n    std::string\
    \ dirs = \"NESW\", ts = \"LFR\";\n    char d;\n    cin >> d;\n    Cell g{take()\
    \ - 1, take() - 1};\n    std::vector<std::vector<ArrowSigns>> a(9, std::vector<ArrowSigns>(9));\n\
    \    for (int r = take(); r; r = take()) {\n      int c = take() - 1;\n      std::string\
    \ t;\n      while (cin >> t && t != \"*\") {\n        for (std::size_t i = 1;\
    \ i < t.size(); ++i) {\n          a[r - 1][c][dirs.find(t[0])] |= 1U << ts.find(t[i]);\n\
    \        }\n      }\n    }\n    auto v = approach_signed_arrow_maze(a, s, int(dirs.find(d)),\
    \ g);\n    if (!v) {\n      cout << -1;\n    } else {\n      for (auto p : *v)\
    \ {\n        cout << p.r + 1 << \" \" << p.c + 1 << \" \";\n      }\n    }\n \
    \ } else if (k == \"aoj1128\") {\n    int w = take(), h = take();\n    Bits a(h,\
    \ std::string(w, '0'));\n    for (auto &r : a) {\n      for (char &c : r) {\n\
    \        c = char('0' + take());\n      }\n    }\n    cout << overlapping_square_carpets(a).size();\n\
    \  } else if (k == \"aoj1103\") {\n    std::vector<Cell> off;\n    for (int i\
    \ = 0; i < 4; ++i) {\n      int x = take(), y = take();\n      off.push_back({y,\
    \ x});\n    }\n    cout << offset_memory_pair_layouts(4, 4, off);\n  } else {\n\
    \    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/TangentCircleRingGaps.hpp
  - daily/algorithm/CenterReturnBilliards.hpp
  - daily/algorithm/NestedCircularOrbits.hpp
  - daily/algorithm/ColoredShapeOverprint.hpp
  - daily/algorithm/MorleyTrisectorTriangle.hpp
  - daily/algorithm/CongruentSquareSheetChoice.hpp
  - daily/algorithm/FilledPolygonInkGroups.hpp
  - daily/algorithm/ApproachSignedArrowMaze.hpp
  - daily/algorithm/OverlappingSquareCarpets.hpp
  - daily/algorithm/OffsetMemoryPairLayouts.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_48_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_48_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_48_samples.cpp
- /library/tests/sequence_grid2_48_samples.cpp.html
title: tests/sequence_grid2_48_samples.cpp
---
