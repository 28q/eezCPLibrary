---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AsteroidSightStations.hpp
    title: "\u540C\u4E00\u76F4\u7DDA\u4E0A\u306E\u624B\u524D\u306E\u70B9\u3060\u3051\
      \u3092\u898B\u901A\u305B\u308B\u89B3\u6E2C\u5730\u70B9\u3092\u63A2\u3059"
  - icon: ':warning:'
    path: daily/algorithm/CascadingFlashRaster.hpp
    title: "8\u8FD1\u508D\u3078\u9023\u9396\u3059\u308B\u767A\u5149\u76E4\u306E\u7DCF\
      \u767A\u5149\u6570\u3068\u521D\u56DE\u540C\u671F\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CrowdingSeatEquilibrium.hpp
    title: "\u5468\u56F2\u306E\u6DF7\u307F\u5177\u5408\u3067\u4E00\u6589\u306B\u7740\
      \u5E2D\u30FB\u96E2\u5E2D\u3059\u308B\u5EA7\u5E2D\u76E4\u3092\u5B89\u5B9A\u307E\
      \u3067\u66F4\u65B0\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DihedralPatchEnlargement.hpp
    title: "\u56DE\u8EE2\u30FB\u93E1\u6620\u3092\u540C\u4E00\u8996\u3059\u308B2\xD7\
      2\u30FB3\xD73\u30BF\u30A4\u30EB\u7F6E\u63DB\u3067\u7D75\u3092\u62E1\u5927\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/FiniteManhattanTerritories.hpp
    title: "\u5404\u5730\u70B9\u304C\u552F\u4E00\u306E\u6700\u8FD1\u508D\u306B\u306A\
      \u308B\u683C\u5B50\u9818\u57DF\u306E\u5927\u304D\u3055\u3068\u6709\u9650\u6027\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IrregularKeypadStroke.hpp
    title: "\u7A74\u306E\u3042\u308B\u30AD\u30FC\u30D1\u30C3\u30C9\u3067\u65B9\u5411\
      \u5217\u306E\u5404\u884C\u672B\u306B\u6307\u3059\u30AD\u30FC\u3092\u8AAD\u3080"
  - icon: ':warning:'
    path: daily/algorithm/PixelPanelCommands.hpp
    title: "\u70B9\u706F\u77E9\u5F62\u3068\u884C\u30FB\u5217\u30B9\u30AF\u30ED\u30FC\
      \u30EB\u3092\u53D7\u3051\u308B\u8868\u793A\u76E4\u3092\u66F4\u65B0\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ReadingOrderRailCollision.hpp
    title: "\u8AAD\u66F8\u9806\u306B\u8D70\u308B\u30C8\u30ED\u30C3\u30B3\u304C\u6700\
      \u521D\u306B\u885D\u7A81\u3059\u308B\u30DE\u30B9\u3068\u6642\u523B\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TurningTubeLetterTrace.hpp
    title: "\u4EA4\u5DEE\u3067\u306F\u76F4\u9032\u3057\u66F2\u304C\u308A\u5370\u3067\
      \u3060\u3051\u6298\u308C\u308B\u7DDA\u8DEF\u56F3\u306E\u6587\u5B57\u3092\u8AAD\
      \u3080"
  - icon: ':warning:'
    path: daily/algorithm/TwoPhaseTorusTraffic.hpp
    title: "\u6771\u884C\u7FA4\u30FB\u5357\u884C\u7FA4\u304C\u9806\u306B\u4E00\u6589\
      \u79FB\u52D5\u3059\u308B\u30C8\u30FC\u30E9\u30B9\u76E4\u306E\u505C\u6B62\u6642\
      \u523B\u3092\u8ABF\u3079\u308B"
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
    \ daily/algorithm/IrregularKeypadStroke.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/IrregularKeypadStroke.hpp\"\n#include \"../daily/algorithm/PixelPanelCommands.hpp\"\
    \n#include \"../daily/algorithm/TurningTubeLetterTrace.hpp\"\n#include \"../daily/algorithm/DihedralPatchEnlargement.hpp\"\
    \n#include \"../daily/algorithm/FiniteManhattanTerritories.hpp\"\n#include \"\
    ../daily/algorithm/ReadingOrderRailCollision.hpp\"\n#include \"../daily/algorithm/AsteroidSightStations.hpp\"\
    \n#include \"../daily/algorithm/CascadingFlashRaster.hpp\"\n#include \"../daily/algorithm/CrowdingSeatEquilibrium.hpp\"\
    \n#include \"../daily/algorithm/TwoPhaseTorusTraffic.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nusing std::cin;\nusing std::cout;\nstd::vector<std::string>\
    \ read() {\n  int h, w;\n  cin >> h >> w;\n  std::vector<std::string> a(h);\n\
    \  for (auto &s : a) {\n    cin >> s;\n    if (int(s.size()) != w) {\n      throw\
    \ std::invalid_argument(\"fixture width\");\n    }\n    std::replace(s.begin(),\
    \ s.end(), '_', ' ');\n  }\n  return a;\n}\nBits pattern(std::string s) {\n  Bits\
    \ b(1);\n  for (char c : s) {\n    if (c == '/') {\n      b.emplace_back();\n\
    \    } else {\n      b.back() += c == '#' ? '1' : '0';\n    }\n  }\n  return b;\n\
    }\nint main(int ac, char **av) {\n  if (ac != 2) {\n    return 2;\n  }\n  std::string\
    \ n = av[1];\n  if (n == \"aoc-2016-2\") {\n    std::string s;\n    std::vector<std::string>\
    \ lines;\n    while (cin >> s) {\n      lines.push_back(s);\n    }\n    cout <<\
    \ irregular_keypad_stroke({\"123\", \"456\", \"789\"}, {1, 1}, lines).keys;\n\
    \  } else if (n == \"aoc-2016-8\") {\n    int h, w, t;\n    cin >> h >> w >> t;\n\
    \    PixelPanelCommands p(h, w);\n    while (t--) {\n      char op;\n      int\
    \ a, b;\n      cin >> op >> a >> b;\n      if (op == 'F') {\n        p.light(a,\
    \ b);\n      } else if (op == 'C') {\n        p.column_down(a, b);\n      } else\
    \ {\n        p.row_right(a, b);\n      }\n    }\n    for (auto &r : p.pixels())\
    \ {\n      cout << r << '\\n';\n    }\n  } else if (n == \"aoc-2017-19\") {\n\
    \    auto z = turning_tube_letter_trace(read());\n    if (z) {\n      cout <<\
    \ z->letters;\n    }\n  } else if (n == \"aoc-2017-21\") {\n    int t;\n    cin\
    \ >> t;\n    std::string a, b, sep;\n    std::vector<std::pair<Bits, Bits>> v;\n\
    \    while (cin >> a >> sep >> b) {\n      v.push_back({pattern(a), pattern(b)});\n\
    \    }\n    auto z = dihedral_patch_enlargement(pattern(\".#./..#/###\"), v, t);\n\
    \    if (z) {\n      for (auto &r : *z) {\n        cout << r << '\\n';\n     \
    \ }\n    }\n  } else if (n == \"aoc-2018-6\") {\n    int k;\n    cin >> k;\n \
    \   std::vector<Cell> p(k);\n    for (auto &c : p) {\n      cin >> c.c >> c.r;\n\
    \    }\n    for (auto x : finite_manhattan_territories(p)) {\n      if (x) {\n\
    \        cout << *x;\n      } else {\n        cout << \"inf\";\n      }\n    \
    \  cout << ' ';\n    }\n  } else if (n == \"aoc-2018-13\") {\n    auto z = reading_order_rail_collision(read(),\
    \ 100);\n    if (z) {\n      cout << z->at.c << ' ' << z->at.r;\n    }\n  } else\
    \ if (n == \"aoc-2019-10\") {\n    auto a = read();\n    std::vector<Cell> ps;\n\
    \    auto [h, w] = detail::shape(a);\n    for (int r = 0; r < h; ++r) {\n    \
    \  for (int c = 0; c < w; ++c) {\n        if (a[r][c] == '#') {\n          ps.push_back({r,\
    \ c});\n        }\n      }\n    }\n    auto z = asteroid_sight_stations(ps);\n\
    \    auto i = z.best.front();\n    cout << ps[i].c << ' ' << ps[i].r << ' ' <<\
    \ z.visible[i];\n  } else if (n == \"aoc-2021-11\") {\n    int t;\n    cin >>\
    \ t;\n    auto a = read();\n    Matrix m;\n    for (auto &r : a) {\n      std::vector<int>\
    \ v;\n      for (char ch : r) {\n        v.push_back(ch - '0');\n      }\n   \
    \   m.push_back(v);\n    }\n    cout << cascading_flash_raster(m, t).total;\n\
    \  } else if (n == \"aoc-2020-11\") {\n    auto z = crowding_seat_equilibrium(read(),\
    \ 1000);\n    for (auto &r : z.board) {\n      cout << r << '\\n';\n    }\n  \
    \  cout << z.occupied;\n  } else if (n == \"aoc-2021-25\") {\n    auto z = two_phase_torus_traffic(read(),\
    \ 1000);\n    if (z.stationary_tick) {\n      cout << *z.stationary_tick;\n  \
    \  }\n  } else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/IrregularKeypadStroke.hpp
  - daily/algorithm/PixelPanelCommands.hpp
  - daily/algorithm/TurningTubeLetterTrace.hpp
  - daily/algorithm/DihedralPatchEnlargement.hpp
  - daily/algorithm/FiniteManhattanTerritories.hpp
  - daily/algorithm/ReadingOrderRailCollision.hpp
  - daily/algorithm/AsteroidSightStations.hpp
  - daily/algorithm/CascadingFlashRaster.hpp
  - daily/algorithm/CrowdingSeatEquilibrium.hpp
  - daily/algorithm/TwoPhaseTorusTraffic.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_35_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_35_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_35_samples.cpp
- /library/tests/sequence_grid2_35_samples.cpp.html
title: tests/sequence_grid2_35_samples.cpp
---
