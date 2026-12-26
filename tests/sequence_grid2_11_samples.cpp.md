---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ClosedGridWalkCosts.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u683C\u5B50\u306E\u5404\u30BB\u30EB\u3078\u3061\
      \u3087\u3046\u3069K\u6B69\u3067\u623B\u308B\u6700\u5C0F\u79FB\u52D5\u8CBB"
  - icon: ':warning:'
    path: daily/algorithm/CornerCoasterTour.hpp
    title: "\u6B63\u5F97\u70B9\u306E\u683C\u5B50\u3092\u5DE6\u4E0A\u304B\u3089\u53F3\
      \u4E0B\u3078\u91CD\u8907\u306A\u3057\u3067\u5DE1\u308B\u6700\u5927\u5F97\u70B9\
      \u7D4C\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/DigitJumpBoard.hpp
    title: "\u8868\u793A\u3055\u308C\u305F\u6841\u3060\u3051\u8DF3\u3076\u76E4\u3067\
      \u505C\u6B62\u307E\u3067\u306E\u6700\u5927\u624B\u6570\u30FB\u7121\u9650\u6027\
      \u3092\u5224\u5B9A\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DualCoastDrainage.hpp
    title: "\u4E0B\u308A\u307E\u305F\u306F\u6C34\u5E73\u79FB\u52D5\u3067\u4E8C\u3064\
      \u306E\u6D77\u5CB8\u3078\u6D41\u308C\u51FA\u305B\u308B\u30BB\u30EB\u3092\u5217\
      \u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FirstFitNotebookStickers.hpp
    title: "\u56DE\u8EE2\u9806\u30FB\u4F4D\u7F6E\u9806\u3092\u5B88\u3063\u3066\u629C\
      \u304D\u578B\u30B7\u30FC\u30EB\u3092\u9806\u306B\u8CBC\u308B"
  - icon: ':warning:'
    path: daily/algorithm/KnightSurvivalProbability.hpp
    title: "\u5404\u624B\u30678\u65B9\u5411\u3092\u7B49\u78BA\u7387\u306B\u9078\u3076\
      \u30CA\u30A4\u30C8\u304C\u76E4\u4E0A\u306B\u7559\u307E\u308B\u78BA\u7387"
  - icon: ':warning:'
    path: daily/algorithm/NumberedChessTour.hpp
    title: "\u756A\u53F7\u9806\u306B\u5168\u30DE\u30B9\u3092\u5DE1\u308B\u30C1\u30A7\
      \u30B9\u99D2\u306E\u6700\u5C11\u624B\u6570\u30FB\u99D2\u66FF\u3048\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PostmanAltitudeBand.hpp
    title: "\u51FA\u767A\u70B9\u304B\u3089\u5168\u5BB6\u3092\u8A2A\u554F\u3067\u304D\
      \u308B\u6700\u3082\u72ED\u3044\u6A19\u9AD8\u5E2F\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TracedFenceGates.hpp
    title: "\u6B69\u3044\u3066\u5F35\u3063\u305F\u683C\u5B50\u8FBA\u306E\u67F5\u304C\
      \u56F2\u3046\u90E8\u5C4B\u306E\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoBreedPasture.hpp
    title: "\u540C\u4E00\u30E9\u30D9\u30EB\u307E\u305F\u306F\u3061\u3087\u3046\u3069\
      \u4E8C\u7A2E\u306E\u30E9\u30D9\u30EB\u304B\u3089\u306A\u308B\u6700\u5927\u9023\
      \u7D50\u9818\u57DF"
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
    \ daily/algorithm/ClosedGridWalkCosts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/ClosedGridWalkCosts.hpp\"\n#include \"../daily/algorithm/CornerCoasterTour.hpp\"\
    \n#include \"../daily/algorithm/DigitJumpBoard.hpp\"\n#include \"../daily/algorithm/FirstFitNotebookStickers.hpp\"\
    \n#include \"../daily/algorithm/NumberedChessTour.hpp\"\n#include \"../daily/algorithm/PostmanAltitudeBand.hpp\"\
    \n#include \"../daily/algorithm/TracedFenceGates.hpp\"\n#include \"../daily/algorithm/TwoBreedPasture.hpp\"\
    \n#include \"../daily/algorithm/DualCoastDrainage.hpp\"\n#include \"../daily/algorithm/KnightSurvivalProbability.hpp\"\
    \n#include <iostream>\n#include <iomanip>\nusing namespace eez::daily::board;\n\
    namespace {\nint get() {\n  int x;\n  std::cin >> x;\n  return x;\n}\nMatrix mat(int\
    \ h, int w) {\n  Matrix a(h, std::vector<std::int32_t>(w));\n  for (auto &row\
    \ : a) {\n    for (auto &v : row) {\n      v = get();\n    }\n  }\n  return a;\n\
    }\nBits chars(int h) {\n  Bits a(h);\n  for (auto &row : a) {\n    std::cin >>\
    \ row;\n  }\n  return a;\n}\n} // namespace\nint main(int argc, char **argv) {\n\
    \  if (argc != 2) {\n    return 1;\n  }\n  std::string s = argv[1];\n  if (s ==\
    \ \"cf1517d\") {\n    int h = get(), w = get(), k = get();\n    auto right = mat(h,\
    \ w - 1), down = mat(h - 1, w);\n    for (auto const &row : closed_grid_walk_costs(h,\
    \ w, right, down, k)) {\n      for (auto x : row) {\n        std::cout << x <<\
    \ ' ';\n      }\n      std::cout << '\\n';\n    }\n  } else if (s == \"boj2873\"\
    ) {\n    int h = get(), w = get();\n    std::cout << corner_coaster_tour(mat(h,\
    \ w)).moves;\n  } else if (s == \"boj1103\") {\n    int h = get();\n    get();\n\
    \    std::cout << digit_jump_board(chars(h), {0, 0}).value_or(-1);\n  } else if\
    \ (s == \"boj18808\") {\n    int h = get(), w = get(), k = get();\n    std::vector<Bits>\
    \ st;\n    while (k--) {\n      int r = get(), c = get();\n      Bits b(r, std::string(c,\
    \ '0'));\n      for (auto &row : b) {\n        for (auto &x : row) {\n       \
    \   x += get();\n        }\n      }\n      st.push_back(b);\n    }\n    auto b\
    \ = first_fit_notebook_stickers(h, w, st).board;\n    int ans = 0;\n    for (auto\
    \ row : b) {\n      ans += std::count(row.begin(), row.end(), '1');\n    }\n \
    \   std::cout << ans;\n  } else if (s == \"boj16952\") {\n    int n = get();\n\
    \    auto [d, t] = numbered_chess_tour(mat(n, n));\n    std::cout << d << ' '\
    \ << t;\n  } else if (s == \"boj2842\") {\n    int n = get();\n    auto b = chars(n);\n\
    \    Cell p{};\n    std::vector<Cell> home;\n    for (int r = 0; r < n; ++r) {\n\
    \      for (int c = 0; c < n; ++c) {\n        if (b[r][c] == 'P') {\n        \
    \  p = {r, c};\n        }\n        if (b[r][c] == 'K') {\n          home.push_back({r,\
    \ c});\n        }\n      }\n    }\n    std::cout << postman_altitude_band(mat(n,\
    \ n), p, home).width;\n  } else if (s == \"gates\") {\n    get();\n    std::string\
    \ p;\n    std::cin >> p;\n    std::cout << traced_fence_gates(p);\n  } else if\
    \ (s == \"moo\") {\n    int n = get();\n    auto x = two_breed_pasture(mat(n,\
    \ n));\n    std::cout << x.one << ' ' << x.two;\n  } else if (s == \"lc417\")\
    \ {\n    int h = get(), w = get();\n    for (auto p : dual_coast_drainage(mat(h,\
    \ w))) {\n      std::cout << p.r << ' ' << p.c << '\\n';\n    }\n  } else if (s\
    \ == \"lc688\") {\n    int n = get(), k = get(), r = get(), c = get();\n    std::cout\
    \ << std::fixed << std::setprecision(5) << knight_survival_probability(n, n, {r,\
    \ c}, k);\n  } else {\n    return 1;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/ClosedGridWalkCosts.hpp
  - daily/algorithm/CornerCoasterTour.hpp
  - daily/algorithm/DigitJumpBoard.hpp
  - daily/algorithm/FirstFitNotebookStickers.hpp
  - daily/algorithm/NumberedChessTour.hpp
  - daily/algorithm/PostmanAltitudeBand.hpp
  - daily/algorithm/TracedFenceGates.hpp
  - daily/algorithm/TwoBreedPasture.hpp
  - daily/algorithm/DualCoastDrainage.hpp
  - daily/algorithm/KnightSurvivalProbability.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_11_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_11_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_11_samples.cpp
- /library/tests/sequence_grid2_11_samples.cpp.html
title: tests/sequence_grid2_11_samples.cpp
---
