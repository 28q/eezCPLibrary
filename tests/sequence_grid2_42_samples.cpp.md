---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BudgetedMonotonePrize.hpp
    title: "\u4F7F\u7528\u4E88\u7B97\u5225\u306B\u53F3\u4E0B\u7D4C\u8DEF\u306E\u6700\
      \u5927\u8CDE\u91D1\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ChebyshevSensorTiling.hpp
    title: "\u30C1\u30A7\u30D3\u30B7\u30A7\u30D5\u8DDD\u96E2K\u306E\u30BB\u30F3\u30B5\
      \u30FC\u3067\u683C\u5B50\u3092\u8986\u3046\u6700\u5C11\u914D\u7F6E\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ClosedLandComponents.hpp
    title: "\u5916\u5468\u306B\u9054\u3057\u306A\u3044\u9678\u5730\u3060\u3051\u306E\
      \u6210\u5206\u30FB\u9762\u7A4D\u30FB\u6240\u5C5E\u3092\u307E\u3068\u3081\u3066\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EmptyPointFrame.hpp
    title: "\u56DB\u9685\u4EE5\u5916\u306B\u70B9\u3092\u542B\u307E\u306A\u3044\u6700\
      \u5927\u306E\u8EF8\u5E73\u884C\u9577\u65B9\u5F62\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualDisjointClearSquares.hpp
    title: "\u969C\u5BB3\u7269\u76E4\u306B\u7F6E\u3051\u308B\u540C\u3058\u5927\u304D\
      \u3055\u306E\u975E\u4EA4\u5DEE\u6B63\u65B9\u5F62\u4E8C\u500B\u3092\u6700\u5927\
      \u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FenceSpanSquare.hpp
    title: "\u65E2\u8A2D\u306E\u6C34\u5E73\u30FB\u5782\u76F4\u67F5\u3092\u9593\u5F15\
      \u3044\u3066\u4F5C\u308C\u308B\u6700\u5927\u306E\u6B63\u65B9\u5F62\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FreeSquareRectangleTiling.hpp
    title: "\u5207\u65AD\u65B9\u5411\u306B\u5236\u7D04\u3092\u8AB2\u3055\u305A\u9577\
      \u65B9\u5F62\u3092\u6700\u5C11\u679A\u6570\u306E\u6B63\u65B9\u5F62\u3067\u6577\
      \u304D\u8A70\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OccludedGuardSight.hpp
    title: "\u906E\u853D\u7269\u30FB\u4ED6\u306E\u756A\u4EBA\u3067\u6B62\u307E\u308B\
      \u56DB\u65B9\u306E\u8996\u7DDA\u304B\u3089\u6B7B\u89D2\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RookBishopQueenCapture.hpp
    title: "\u5473\u65B9\u306E\u30EB\u30FC\u30AF\u30FB\u30D3\u30B7\u30E7\u30C3\u30D7\
      \u3067\u9759\u6B62\u3057\u305F\u30AF\u30A4\u30FC\u30F3\u3092\u53D6\u308B\u6700\
      \u5C11\u624B\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SouthEastJumpGain.hpp
    title: "\u53F3\u30FB\u4E0B\u3078\u306E\u4EFB\u610F\u9577\u30B8\u30E3\u30F3\u30D7\
      \u3092\u4E00\u56DE\u4EE5\u4E0A\u884C\u3046\u6700\u5927\u5DEE\u76CA\u3092\u6C42\
      \u3081\u308B"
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
    \ daily/algorithm/ChebyshevSensorTiling.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/ChebyshevSensorTiling.hpp\"\n#include \"../daily/algorithm/BudgetedMonotonePrize.hpp\"\
    \n#include \"../daily/algorithm/EqualDisjointClearSquares.hpp\"\n#include \"../daily/algorithm/OccludedGuardSight.hpp\"\
    \n#include \"../daily/algorithm/ClosedLandComponents.hpp\"\n#include \"../daily/algorithm/FreeSquareRectangleTiling.hpp\"\
    \n#include \"../daily/algorithm/EmptyPointFrame.hpp\"\n#include \"../daily/algorithm/SouthEastJumpGain.hpp\"\
    \n#include \"../daily/algorithm/FenceSpanSquare.hpp\"\n#include \"../daily/algorithm/RookBishopQueenCapture.hpp\"\
    \n#include <iostream>\nusing namespace eez::daily::board;\nusing std::cin;\nusing\
    \ std::cout;\nint get() {\n  int x;\n  cin >> x;\n  return x;\n}\nstd::vector<int>\
    \ vec() {\n  std::vector<int> v(get());\n  for (auto &x : v) {\n    cin >> x;\n\
    \  }\n  return v;\n}\nMatrix mat() {\n  Matrix a(get());\n  for (auto &r : a)\
    \ {\n    r = vec();\n  }\n  return a;\n}\nBits bits(const Matrix &m, bool invert)\
    \ {\n  Bits b;\n  for (auto &r : m) {\n    std::string s;\n    for (int x : r)\
    \ {\n      s += char('0' + (x ^ invert));\n    }\n    b.push_back(s);\n  }\n \
    \ return b;\n}\nint main(int ac, char **av) {\n  if (ac != 2) {\n    return 2;\n\
    \  }\n  std::string k = av[1];\n  if (k == \"lc3648\") {\n    int h = get(), w\
    \ = get(), r = get();\n    cout << ChebyshevSensorTiling(h, w, r).count();\n \
    \ } else if (k == \"lc3742\") {\n    auto p = mat(), a = p;\n    for (auto &r\
    \ : a) {\n      for (int &x : r) {\n        x = (x != 0);\n      }\n    }\n  \
    \  auto z = budgeted_monotone_prize(a, p, get());\n    cout << z.back().value_or(-1);\n\
    \  } else if (k == \"lc4016\") {\n    auto a = bits(mat(), false);\n    auto z\
    \ = equal_disjoint_clear_squares(a);\n    cout << (z ? z->side * z->side : 0);\n\
    \  } else if (k == \"lc2257\") {\n    int h = get(), w = get();\n    Bits a(h,\
    \ std::string(w, '.'));\n    for (auto &p : mat()) {\n      a[p[0]][p[1]] = 'G';\n\
    \    }\n    for (auto &p : mat()) {\n      a[p[0]][p[1]] = '#';\n    }\n    cout\
    \ << occluded_guard_sight(a).blind;\n  } else if (k == \"lc1254\") {\n    cout\
    \ << closed_land_components(bits(mat(), true)).area.size();\n  } else if (k ==\
    \ \"lc1240\") {\n    int h = get(), w = get();\n    cout << free_square_rectangle_tiling(h,\
    \ w).size();\n  } else if (k == \"lc3382\") {\n    auto x = vec(), y = vec();\n\
    \    std::vector<Cell> a;\n    for (std::size_t i = 0; i < x.size(); ++i) {\n\
    \      a.push_back({y[i], x[i]});\n    }\n    auto z = empty_point_frame(a);\n\
    \    if (z) {\n      cout << z->area;\n    } else {\n      cout << -1;\n    }\n\
    \  } else if (k == \"lc3148\") {\n    cout << south_east_jump_gain(mat())->gain;\n\
    \  } else if (k == \"lc2975\") {\n    int h = get(), w = get();\n    auto a =\
    \ vec(), b = vec();\n    a.push_back(1);\n    a.push_back(h);\n    b.push_back(1);\n\
    \    b.push_back(w);\n    auto z = fence_span_square(a, b);\n    cout << (z ?\
    \ z->side * z->side % 1000000007 : -1);\n  } else if (k == \"lc3001\") {\n   \
    \ int a = get(), b = get(), c = get(), d = get(), e = get(), f = get();\n    cout\
    \ << rook_bishop_queen_capture({a - 1, b - 1}, {c - 1, d - 1}, {e - 1, f - 1}).size();\n\
    \  } else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/ChebyshevSensorTiling.hpp
  - daily/algorithm/BudgetedMonotonePrize.hpp
  - daily/algorithm/EqualDisjointClearSquares.hpp
  - daily/algorithm/OccludedGuardSight.hpp
  - daily/algorithm/ClosedLandComponents.hpp
  - daily/algorithm/FreeSquareRectangleTiling.hpp
  - daily/algorithm/EmptyPointFrame.hpp
  - daily/algorithm/SouthEastJumpGain.hpp
  - daily/algorithm/FenceSpanSquare.hpp
  - daily/algorithm/RookBishopQueenCapture.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_42_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_42_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_42_samples.cpp
- /library/tests/sequence_grid2_42_samples.cpp.html
title: tests/sequence_grid2_42_samples.cpp
---
