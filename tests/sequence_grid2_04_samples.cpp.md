---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CopyingBoardDie.hpp
    title: "\u76E4\u9762\u3068\u5E95\u9762\u306E\u6570\u3092\u5199\u3059\u30B5\u30A4\
      \u30B3\u30ED\u3092\u8EE2\u304C\u3059"
  - icon: ':warning:'
    path: daily/algorithm/FiniteLifeGeneration.hpp
    title: "\u516B\u8FD1\u508D\u306E\u751F\u5B58\u30FB\u8A95\u751F\u898F\u5247\u3067\
      \u4E16\u4EE3\u3092\u540C\u6642\u66F4\u65B0\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FrequencySortedBoardSteps.hpp
    title: "\u77ED\u3044\u8EF8\u3092\u5897\u3084\u3059\u983B\u5EA6\u9806\u30DA\u30A2\
      \u6574\u5217\u3067\u6307\u5B9A\u30BB\u30EB\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/GrowingAppleSnake.hpp
    title: "\u30EA\u30F3\u30B4\u3067\u4F38\u3073\u308B\u86C7\u304C\u58C1\u304B\u80F4\
      \u4F53\u306B\u5F53\u305F\u308B\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/LeftTurningFloorCleaner.hpp
    title: "\u5DE6\u65CB\u56DE\u30FB\u5F8C\u9000\u3059\u308B\u6383\u9664\u6A5F\u306E\
      \u505C\u6B62\u72B6\u614B\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OpposedChuteBallExits.hpp
    title: "\u9006\u5411\u304D\u306E\u659C\u677F\u306E\u9593\u3067\u8A70\u307E\u308B\
      \u7403\u306E\u843D\u4E0B\u5148"
  - icon: ':warning:'
    path: daily/algorithm/RotateSettlingBox.hpp
    title: "\u7BB1\u3092\u6642\u8A08\u56DE\u308A\u306B\u56DE\u3057\u3066\u77F3\u3092\
      \u969C\u5BB3\u7269\u307E\u3067\u843D\u3068\u3059"
  - icon: ':warning:'
    path: daily/algorithm/RunwayRampLines.hpp
    title: "\u9AD8\u3055\u306E\u6BB5\u5DEE\u306B\u9577\u3055\u4E00\u5B9A\u306E\u659C\
      \u9762\u3092\u91CD\u306D\u305A\u7F6E\u3051\u308B\u884C\u30FB\u5217"
  - icon: ':warning:'
    path: daily/algorithm/SlashFenceRegions.hpp
    title: "\u5347\u76EE\u306B\u5F15\u3044\u305F\u659C\u7DDA\u3067\u4ED5\u5207\u3089\
      \u308C\u308B\u9818\u57DF\u3092\u6570\u3048\u308B"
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
    \ daily/algorithm/FiniteLifeGeneration.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/FiniteLifeGeneration.hpp\"\n#include \"../daily/algorithm/RotateSettlingBox.hpp\"\
    \n#include \"../daily/algorithm/CopyingBoardDie.hpp\"\n#include \"../daily/algorithm/LeftTurningFloorCleaner.hpp\"\
    \n#include \"../daily/algorithm/RunwayRampLines.hpp\"\n#include \"../daily/algorithm/GrowingAppleSnake.hpp\"\
    \n#include \"../daily/algorithm/FrequencySortedBoardSteps.hpp\"\n#include \"../daily/algorithm/OpposedChuteBallExits.hpp\"\
    \n#include \"../daily/algorithm/SlashFenceRegions.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nnamespace {\nint read() {\n  int v;\n  std::cin\
    \ >> v;\n  return v;\n}\nMatrix matrix(int h, int w) {\n  Matrix a(h, std::vector<std::int32_t>(w));\n\
    \  for (auto &row : a) {\n    for (auto &x : row) {\n      x = read();\n    }\n\
    \  }\n  return a;\n}\ntemplate <class Range> void emit(const Range &a) {\n  for\
    \ (auto &x : a) {\n    std::cout << x << ' ';\n  }\n  std::cout << '\\n';\n}\n\
    } // namespace\nint main(int argc, char **argv) {\n  if (argc != 2) {\n    return\
    \ 1;\n  }\n  std::string id = argv[1];\n  if (id == \"boj14499\") {\n    int h\
    \ = read(), w = read(), i = read(), j = read(), n = read();\n    auto a = matrix(h,\
    \ w);\n    std::string moves;\n    for (int z = 0; z < n; ++z) {\n      moves\
    \ += \"?RLUD\"[read()];\n    }\n    emit(copying_board_die(a, {i, j}, moves).tops);\n\
    \  } else if (id == \"boj14503\") {\n    int h = read(), w = read(), i = read(),\
    \ j = read(), d = read();\n    auto a = matrix(h, w);\n    Bits g(h, std::string(w,\
    \ '.'));\n    for (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c)\
    \ {\n        if (a[r][c]) {\n          g[r][c] = '#';\n        }\n      }\n  \
    \  }\n    std::cout << left_turning_floor_cleaner(g, {i, j}, d).cleaned;\n  }\
    \ else if (id == \"boj14890\") {\n    int n = read(), l = read();\n    auto p\
    \ = runway_ramp_lines(matrix(n, n), l);\n    std::cout << p.first.size() + p.second.size();\n\
    \  } else if (id == \"boj3190\") {\n    int n = read(), k = read();\n    Bits\
    \ g(n, std::string(n, '.'));\n    while (k--) {\n      int r = read() - 1, c =\
    \ read() - 1;\n      g[r][c] = 'a';\n    }\n    int m = read();\n    std::vector<std::pair<std::int64_t,\
    \ char>> turns;\n    while (m--) {\n      int t = read();\n      char c;\n   \
    \   std::cin >> c;\n      turns.push_back({t, c == 'L' ? 'L' : 'R'});\n    }\n\
    \    std::cout << growing_apple_snake(g, turns);\n  } else if (id == \"boj17140\"\
    ) {\n    int r = read() - 1, c = read() - 1, k = read();\n    std::cout << frequency_sorted_board_steps(matrix(3,\
    \ 3), {r, c}, k).value_or(-1);\n  } else if (id == \"life\" || id == \"box\")\
    \ {\n    int h = read();\n    read();\n    Bits g(h);\n    for (auto &row : g)\
    \ {\n      std::cin >> row;\n    }\n    emit(id == \"box\" ? rotate_settling_box(g)\
    \ : finite_life_generation(g));\n  } else if (id == \"chute\") {\n    int h =\
    \ read(), w = read();\n    emit(opposed_chute_ball_exits(matrix(h, w)));\n  }\
    \ else if (id == \"slash\") {\n    int h = read();\n    std::string row;\n   \
    \ std::getline(std::cin, row);\n    Bits g(h);\n    for (auto &line : g) {\n \
    \     std::getline(std::cin, line);\n    }\n    std::cout << slash_fence_regions(g);\n\
    \  } else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/FiniteLifeGeneration.hpp
  - daily/algorithm/RotateSettlingBox.hpp
  - daily/algorithm/CopyingBoardDie.hpp
  - daily/algorithm/LeftTurningFloorCleaner.hpp
  - daily/algorithm/RunwayRampLines.hpp
  - daily/algorithm/GrowingAppleSnake.hpp
  - daily/algorithm/FrequencySortedBoardSteps.hpp
  - daily/algorithm/OpposedChuteBallExits.hpp
  - daily/algorithm/SlashFenceRegions.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_04_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_04_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_04_samples.cpp
- /library/tests/sequence_grid2_04_samples.cpp.html
title: tests/sequence_grid2_04_samples.cpp
---
