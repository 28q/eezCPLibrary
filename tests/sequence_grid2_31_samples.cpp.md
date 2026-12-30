---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BijectiveTorusBelts.hpp
    title: "\u30C8\u30FC\u30E9\u30B9\u683C\u5B50\u306E\u65B9\u5411\u4ED8\u304D\u4E00\
      \u6589\u79FB\u52D5\u3092\u5168\u5358\u5C04\u306B\u3059\u308B\u5411\u304D\u5272\
      \u5F53"
  - icon: ':warning:'
    path: daily/algorithm/ChessCapturePairs.hpp
    title: "\u6DF7\u5728\u3059\u308B\u99D2\u306E\u914D\u7F6E\u304B\u3089\u4E00\u624B\
      \u3067\u6355\u7372\u3067\u304D\u308B\u6709\u5411\u5BFE\u3092\u5217\u6319\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/DiamondSymmetryPadding.hpp
    title: "\u65E2\u5B58\u30E9\u30D9\u30EB\u914D\u7F6E\u3092\u4FDD\u5B58\u3059\u308B\
      \u4E0A\u4E0B\u30FB\u5DE6\u53F3\u5BFE\u79F0\u83F1\u5F62\u3078\u306E\u6700\u5C11\
      \u30BB\u30EB\u8FFD\u52A0"
  - icon: ':warning:'
    path: daily/algorithm/LatticeCentroidTriples.hpp
    title: "\u91CD\u5FC3\u304C\u683C\u5B50\u70B9\u306B\u306A\u308B\u4E09\u70B9\u306E\
      \u9078\u3073\u65B9"
  - icon: ':warning:'
    path: daily/algorithm/MutableLandComponentCounts.hpp
    title: "\u30BB\u30EB\u8A2D\u5B9A\u306E\u6642\u7CFB\u5217\u306B\u5BFE\u3059\u308B\
      \u9678\u5730\u9023\u7D50\u6210\u5206\u6570"
  - icon: ':warning:'
    path: daily/algorithm/NoCrowdedTriplesSeating.hpp
    title: "\u7E26\u6A2A\u306E\u9023\u7D9A3\u30BB\u30EB\u3092\u540C\u6642\u9078\u629E\
      \u3057\u306A\u3044\u6700\u5927\u70B9\u96C6\u5408"
  - icon: ':warning:'
    path: daily/algorithm/NonqueenHamiltonJumps.hpp
    title: "\u540C\u884C\u30FB\u540C\u5217\u30FB\u540C\u5BFE\u89D2\u7DDA\u3092\u907F\
      \u3051\u308B\u5B8C\u5168\u683C\u5B50\u306E\u30CF\u30DF\u30EB\u30C8\u30F3\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/RevisitCaptureExpectation.hpp
    title: "\u518D\u8A2A\u554F\u53EF\u80FD\u306A\u9802\u70B9\u5225\u72EC\u7ACB\u6210\
      \u529F\u8A66\u884C\u306E\u671F\u5F85\u6210\u529F\u9802\u70B9\u6570\u6700\u5927\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/TrapPotionExitEnergy.hpp
    title: "\u521D\u56DE\u3060\u3051\u9802\u70B9\u91CD\u307F\u3092\u52A0\u7B97\u3059\
      \u308B\u975E\u8CA0\u6B8B\u91CF\u5236\u7D04\u4ED8\u304D\u7D4C\u8DEF\u306E\u6700\
      \u5927\u7D42\u7AEF\u5024"
  - icon: ':warning:'
    path: daily/algorithm/WindowMaximumRaster.hpp
    title: "\u56FA\u5B9A\u30B5\u30A4\u30BA\u77E9\u5F62\u306E\u4E8C\u6B21\u5143\u30B9\
      \u30E9\u30A4\u30C9\u6700\u5927\u5024"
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
    \ daily/algorithm/LatticeCentroidTriples.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/LatticeCentroidTriples.hpp\"\n#include \"../daily/algorithm/TrapPotionExitEnergy.hpp\"\
    \n#include \"../daily/algorithm/MutableLandComponentCounts.hpp\"\n#include \"\
    ../daily/algorithm/DiamondSymmetryPadding.hpp\"\n#include \"../daily/algorithm/WindowMaximumRaster.hpp\"\
    \n#include \"../daily/algorithm/BijectiveTorusBelts.hpp\"\n#include \"../daily/algorithm/RevisitCaptureExpectation.hpp\"\
    \n#include \"../daily/algorithm/NonqueenHamiltonJumps.hpp\"\n#include \"../daily/algorithm/ChessCapturePairs.hpp\"\
    \n#include \"../daily/algorithm/NoCrowdedTriplesSeating.hpp\"\n#include <cmath>\n\
    #include <iostream>\n#include <set>\nusing namespace eez::daily::board;\nusing\
    \ std::cin;\nusing std::cout;\nbool allowed(int h, int w, const std::vector<Cell>\
    \ &p) {\n  std::set<std::pair<int, int>> seen;\n  for (std::size_t j = 0; j <\
    \ p.size(); ++j) {\n    auto [r, c] = p[j];\n    if (r < 0 || c < 0 || r >= h\
    \ || c >= w || !seen.emplace(r, c).second) {\n      return false;\n    }\n   \
    \ if (j) {\n      int x = p[j - 1].c - c, y = p[j - 1].r - r;\n      if (!x ||\
    \ !y || std::abs(x) == std::abs(y)) {\n        return false;\n      }\n    }\n\
    \  }\n  return int(seen.size()) == h * w;\n}\nint main(int ac, char **av) {\n\
    \  if (ac != 2) {\n    return 2;\n  }\n  std::string n = av[1];\n  int h, w;\n\
    \  if (n == \"crop_triangles\") {\n    std::int64_t a, b, c, d, x, y, m;\n   \
    \ int cnt;\n    cin >> cnt >> a >> b >> c >> d >> x >> y >> m;\n    std::vector<Cell>\
    \ p;\n    for (int i = 0; i < cnt; ++i) {\n      p.push_back({int(x), int(y)});\n\
    \      x = (a * x + b) % m;\n      y = (c * y + d) % m;\n    }\n    cout << lattice_centroid_triples(p);\n\
    \  } else if (n == \"itz_chess\") {\n    int cnt;\n    cin >> cnt;\n    Bits board(8,\
    \ std::string(8, '.'));\n    while (cnt--) {\n      std::string s;\n      cin\
    \ >> s;\n      board[s[0] - 'A'][s[1] - '1'] = s[3];\n    }\n    cout << chess_capture_pairs(board).size();\n\
    \  } else if (n == \"elegant_diamond\") {\n    int k;\n    cin >> k;\n    Matrix\
    \ rows(2 * k - 1);\n    for (int r = 0; r < 2 * k - 1; ++r) {\n      rows[r].resize(k\
    \ - std::abs(r - k + 1));\n      for (auto &x : rows[r]) {\n        cin >> x;\n\
    \      }\n    }\n    cout << diamond_symmetry_padding(rows).added;\n  } else if\
    \ (n == \"gmatrix\") {\n    int z, k;\n    std::int64_t c, x;\n    cin >> z >>\
    \ k >> c >> x;\n    std::vector<std::int64_t> A(z), B(z);\n    for (auto &v :\
    \ A) {\n      cin >> v;\n    }\n    for (auto &v : B) {\n      cin >> v;\n   \
    \ }\n    Matrix m(z, std::vector<int>(z));\n    for (int r = 0; r < z; ++r) {\n\
    \      for (int j = 0; j < z; ++j) {\n        m[r][j] = (A[r] * (r + 1) + B[j]\
    \ * (j + 1) + c) % x;\n      }\n    }\n    cout << window_maximum_raster(m, k,\
    \ k).sum;\n  } else {\n    cin >> h >> w;\n    if (n == \"cave_escape\") {\n \
    \     int e, r, c, y, x;\n      cin >> e >> r >> c >> y >> x;\n      Matrix a(h,\
    \ std::vector<int>(w));\n      for (auto &row : a) {\n        for (auto &v : row)\
    \ {\n          cin >> v;\n        }\n      }\n      cout << trap_potion_exit_energy(a,\
    \ e, {r - 1, c - 1}, {y - 1, x - 1}).value_or(-1);\n    } else if (n == \"perpetual_motion\"\
    ) {\n      Bits a(h);\n      for (auto &row : a) {\n        cin >> row;\n    \
    \  }\n      cout << bijective_torus_belts(a, 1000003);\n    } else if (n == \"\
    sitting\") {\n      cout << no_crowded_seating_capacity(h, w);\n    } else if\
    \ (n == \"monster_path\") {\n      int r, c, s;\n      long double p, q, ref;\n\
    \      cin >> r >> c >> s >> p >> q;\n      std::vector<std::vector<long double>>\
    \ a(h, std::vector<long double>(w));\n      for (auto &row : a) {\n        for\
    \ (auto &v : row) {\n          char ch;\n          cin >> ch;\n          v = ch\
    \ == 'A' ? p : q;\n        }\n      }\n      cin >> ref;\n      auto res = revisit_capture_expectation(a,\
    \ {r, c}, s);\n      if (res && std::abs(res->expected - ref) < 1e-6L) {\n   \
    \     cout << \"OK\";\n      }\n    } else if (n == \"pylons\") {\n      auto\
    \ a = nonqueen_hamilton_jumps(h, w);\n      std::string s;\n      cin >> s;\n\
    \      if (s == \"IMPOSSIBLE\") {\n        if (!a) {\n          cout << \"OK\"\
    ;\n        }\n      } else {\n        std::vector<Cell> p(h * w);\n        for\
    \ (auto &v : p) {\n          cin >> v.r >> v.c;\n          --v.r;\n          --v.c;\n\
    \        }\n        if (a && allowed(h, w, *a) && allowed(h, w, p)) {\n      \
    \    cout << \"OK\";\n        }\n      }\n    } else if (n == \"dynamic_grid\"\
    ) {\n      Bits a(h);\n      for (auto &r : a) {\n        cin >> r;\n      }\n\
    \      int m;\n      cin >> m;\n      std::vector<LandWrite> writes;\n      std::vector<int>\
    \ queries;\n      while (m--) {\n        char op;\n        cin >> op;\n      \
    \  if (op == 'Q') {\n          queries.push_back(writes.size());\n        } else\
    \ {\n          int r, c, v;\n          cin >> r >> c >> v;\n          writes.push_back({{r,\
    \ c}, v != 0});\n        }\n      }\n      auto ans = mutable_land_component_counts(a,\
    \ writes);\n      for (auto k : queries) {\n        cout << ans[k] << '\\n';\n\
    \      }\n    } else {\n      return 2;\n    }\n  }\n}\n"
  dependsOn:
  - daily/algorithm/LatticeCentroidTriples.hpp
  - daily/algorithm/TrapPotionExitEnergy.hpp
  - daily/algorithm/MutableLandComponentCounts.hpp
  - daily/algorithm/DiamondSymmetryPadding.hpp
  - daily/algorithm/WindowMaximumRaster.hpp
  - daily/algorithm/BijectiveTorusBelts.hpp
  - daily/algorithm/RevisitCaptureExpectation.hpp
  - daily/algorithm/NonqueenHamiltonJumps.hpp
  - daily/algorithm/ChessCapturePairs.hpp
  - daily/algorithm/NoCrowdedTriplesSeating.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_31_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_31_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_31_samples.cpp
- /library/tests/sequence_grid2_31_samples.cpp.html
title: tests/sequence_grid2_31_samples.cpp
---
