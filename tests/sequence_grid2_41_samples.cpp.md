---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AppleGardenBoundary.hpp
    title: "\u8DDD\u96E2\u306B\u5FDC\u3058\u305F\u5B9F\u306E\u683C\u5B50\u3092\u6307\
      \u5B9A\u500B\u6570\u4EE5\u4E0A\u542B\u3080\u4E2D\u5FC3\u6B63\u65B9\u5F62\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BinaryRowValueFlipPlan.hpp
    title: "\u884C\u30FB\u5217\u53CD\u8EE2\u3067\u5404\u884C\u3092\u4E8C\u9032\u6574\
      \u6570\u3068\u3057\u3066\u8AAD\u3093\u3060\u7DCF\u548C\u3092\u6700\u5927\u5316\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctColumnDescent.hpp
    title: "\u524D\u6BB5\u3067\u9078\u3093\u3060\u5217\u3092\u907F\u3051\u3066\u5404\
      \u884C\u4E00\u3064\u3092\u53D6\u308B\u6700\u5C0F\u548C\u3068\u7D4C\u8DEF\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExactRectangleMosaic.hpp
    title: "\u4E0E\u3048\u305F\u9577\u65B9\u5F62\u30BF\u30A4\u30EB\u306B\u91CD\u306A\
      \u308A\u3082\u7A7A\u9699\u3082\u306A\u3044\u304B\u53B3\u5BC6\u306B\u5224\u5B9A\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/KnightKeypadWordCounts.hpp
    title: "\u96FB\u8A71\u30C6\u30F3\u30AD\u30FC\u4E0A\u306E\u30CA\u30A4\u30C8\u79FB\
      \u52D5\u3067\u4F5C\u308B\u6841\u5217\u3092\u59CB\u70B9\u30FB\u7D42\u70B9\u5225\
      \u306B\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PairIntersectionInscribedSquare.hpp
    title: "\u4E8C\u3064\u4EE5\u4E0A\u306E\u6307\u5B9A\u9577\u65B9\u5F62\u306B\u542B\
      \u307E\u308C\u308B\u6700\u5927\u306E\u6B63\u65B9\u5F62\u3092\u69CB\u6210\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/RaggedDiagonalVisit.hpp
    title: "\u7A7A\u884C\u3092\u542B\u3080\u4E0D\u63C3\u3044\u884C\u5217\u3092\u659C\
      \u3081\u9806\u306B\u4E26\u3079\u308B\u30BB\u30EB\u5217\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoPortStreetRoute.hpp
    title: "\u5404\u30BF\u30A4\u30EB\u306E\u4E8C\u3064\u306E\u51FA\u53E3\u304C\u565B\
      \u307F\u5408\u3046\u8857\u8DEF\u3067\u7D4C\u8DEF\u3092\u5FA9\u5143\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UniqueLabelSquareRadius.hpp
    title: "\u30E9\u30D9\u30EB\u91CD\u8907\u3092\u8D77\u3053\u3055\u306A\u3044\u539F\
      \u70B9\u4E2D\u5FC3\u306E\u6B63\u65B9\u5F62\u306B\u5165\u308B\u70B9\u3092\u6700\
      \u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ZeroLineSnapshot.hpp
    title: "\u5143\u306E\u96F6\u30BB\u30EB\u3092\u542B\u3080\u884C\u3068\u5217\u3060\
      \u3051\u3092\u540C\u6642\u306B\u96F6\u3067\u57CB\u3081\u308B"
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
    \ daily/algorithm/ZeroLineSnapshot.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/ZeroLineSnapshot.hpp\"\n#include \"../daily/algorithm/BinaryRowValueFlipPlan.hpp\"\
    \n#include \"../daily/algorithm/TwoPortStreetRoute.hpp\"\n#include \"../daily/algorithm/DistinctColumnDescent.hpp\"\
    \n#include \"../daily/algorithm/AppleGardenBoundary.hpp\"\n#include \"../daily/algorithm/KnightKeypadWordCounts.hpp\"\
    \n#include \"../daily/algorithm/ExactRectangleMosaic.hpp\"\n#include \"../daily/algorithm/RaggedDiagonalVisit.hpp\"\
    \n#include \"../daily/algorithm/UniqueLabelSquareRadius.hpp\"\n#include \"../daily/algorithm/PairIntersectionInscribedSquare.hpp\"\
    \n#include <iostream>\nusing namespace eez::daily::board;\nusing std::cin;\nusing\
    \ std::cout;\nMatrix mat() {\n  int n;\n  cin >> n;\n  Matrix a(n);\n  for (auto\
    \ &r : a) {\n    int w;\n    cin >> w;\n    r.resize(w);\n    for (int &x : r)\
    \ {\n      cin >> x;\n    }\n  }\n  return a;\n}\nvoid print(const Matrix &a)\
    \ {\n  cout << a.size();\n  for (auto &r : a) {\n    cout << ' ' << r.size();\n\
    \    for (auto x : r) {\n      cout << ' ' << x;\n    }\n  }\n}\nint main(int\
    \ ac, char **av) {\n  if (ac != 2) {\n    return 2;\n  }\n  std::string k = av[1];\n\
    \  if (k == \"lc73\") {\n    auto a = mat();\n    zero_line_snapshot(a);\n   \
    \ print(a);\n  } else if (k == \"lc861\") {\n    auto m = mat();\n    Bits b;\n\
    \    for (auto &r : m) {\n      std::string s;\n      for (int x : r) {\n    \
    \    s += char('0' + x);\n      }\n      b.push_back(s);\n    }\n    cout << *binary_row_value_flip_plan(b).score64;\n\
    \  } else if (k == \"lc1391\") {\n    auto a = mat();\n    cout << bool(two_port_street_route(a,\
    \ {0, 0}, {int(a.size()) - 1, int(a[0].size()) - 1}));\n  } else if (k == \"lc1289\"\
    ) {\n    cout << distinct_column_descent(mat())->value;\n  } else if (k == \"\
    lc1954\") {\n    std::uint64_t a;\n    cin >> a;\n    cout << apple_garden_boundary(a).perimeter;\n\
    \  } else if (k == \"lc935\") {\n    int n;\n    cin >> n;\n    auto z = knight_keypad_word_counts(n,\
    \ 1000000007);\n    std::uint64_t sum = 0;\n    for (auto row : z) {\n      for\
    \ (auto x : row) {\n        sum += x;\n      }\n    }\n    cout << sum % 1000000007;\n\
    \  } else if (k == \"lc391\") {\n    auto a = mat();\n    std::vector<MosaicRect>\
    \ r;\n    for (auto &v : a) {\n      r.push_back({v[0], v[1], v[2], v[3]});\n\
    \    }\n    cout << exact_rectangle_mosaic(r).perfect;\n  } else if (k == \"lc1424\"\
    ) {\n    auto a = mat();\n    std::vector<int> s;\n    for (auto &r : a) {\n \
    \     s.push_back(r.size());\n    }\n    auto z = ragged_diagonal_visit(s);\n\
    \    cout << z.size();\n    for (auto p : z) {\n      cout << ' ' << a[p.r][p.c];\n\
    \    }\n  } else if (k == \"lc3143\") {\n    auto a = mat();\n    std::string\
    \ s;\n    cin >> s;\n    std::vector<Cell> p;\n    for (auto &v : a) {\n     \
    \ p.push_back({v[0], v[1]});\n    }\n    std::vector<int> lab(s.begin(), s.end());\n\
    \    cout << unique_label_square_radius(p, lab).ids.size();\n  } else if (k ==\
    \ \"lc3047\") {\n    auto a = mat(), b = mat();\n    std::vector<SquareHost> v;\n\
    \    for (std::size_t i = 0; i < a.size(); ++i) {\n      v.push_back({a[i][0],\
    \ a[i][1], b[i][0], b[i][1]});\n    }\n    auto z = pair_intersection_inscribed_square(v);\n\
    \    cout << (z ? z->side * z->side : 0);\n  } else {\n    return 2;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/ZeroLineSnapshot.hpp
  - daily/algorithm/BinaryRowValueFlipPlan.hpp
  - daily/algorithm/TwoPortStreetRoute.hpp
  - daily/algorithm/DistinctColumnDescent.hpp
  - daily/algorithm/AppleGardenBoundary.hpp
  - daily/algorithm/KnightKeypadWordCounts.hpp
  - daily/algorithm/ExactRectangleMosaic.hpp
  - daily/algorithm/RaggedDiagonalVisit.hpp
  - daily/algorithm/UniqueLabelSquareRadius.hpp
  - daily/algorithm/PairIntersectionInscribedSquare.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_41_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_41_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_41_samples.cpp
- /library/tests/sequence_grid2_41_samples.cpp.html
title: tests/sequence_grid2_41_samples.cpp
---
