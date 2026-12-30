---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AllLampSubsetIllumination.hpp
    title: "\u5168\u59CB\u70B9\u90E8\u5206\u96C6\u5408\u306B\u5BFE\u3059\u308B\u56DB\
      \u65B9\u5411\u53EF\u8996\u30BB\u30EB\u548C\uFF08\u906E\u853D\u3042\u308A\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/AreaCappedRectangleLedger.hpp
    title: "\u9762\u7A4D\u4E0A\u9650\u3054\u3068\u306E\u9577\u65B9\u5F62\u6700\u5927\
      \u548C\u3092\u524D\u8A08\u7B97\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExactSubboardOccurrences.hpp
    title: "\u77E9\u5F62\u30D1\u30BF\u30FC\u30F3\u3068\u5B8C\u5168\u306B\u4E00\u81F4\
      \u3059\u308B\u5168\u3066\u306E\u4F4D\u7F6E\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ManhattanStationPair.hpp
    title: "\u4E8C\u5730\u70B9\u306E\u8A2D\u7F6E\u8CBB\u3068\u30DE\u30F3\u30CF\u30C3\
      \u30BF\u30F3\u63A5\u7D9A\u8CBB\u306E\u548C\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MaximumZebraNeighbors.hpp
    title: "\u672A\u78BA\u5B9A\u30BB\u30EB\u3092\u5857\u308A\u96A3\u308A\u5408\u3046\
      \u7570\u8272\u5BFE\u3092\u6700\u5927\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonotoneWageJourney.hpp
    title: "\u9802\u70B9\u3067\u306E\u6B8B\u91CF\u5897\u52A0\u30FB\u6709\u6599\u8FBA\
      \u79FB\u52D5\u306B\u3088\u308B\u53F3\u4E0B\u5358\u8ABF\u8DEF\u306E\u6700\u5C11\
      \u624B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RectangleMinimumSumProduct.hpp
    title: "\u9577\u65B9\u5F62\u5185\u306E\u6700\u5C0F\u5024\u3068\u7DCF\u548C\u306E\
      \u7A4D\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RectangleTokenAssignments.hpp
    title: "\u884C\u30FB\u5217\u306E\u533A\u9593\u5236\u7D04\u4ED8\u304D\u8981\u7D20\
      \u306E\u91CD\u8907\u306A\u3057\u6700\u5927\u5272\u5F53"
  - icon: ':warning:'
    path: daily/algorithm/SignedDifferenceMonotonePath.hpp
    title: "\u5358\u8ABF\u8DEF\u4E0A\u3067\u4E8C\u679A\u306E\u76E4\u306E\u5DEE\u306B\
      \u7B26\u53F7\u3092\u9078\u3093\u3067\u91E3\u308A\u5408\u308F\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StrideLabelGridDistance.hpp
    title: "\u6DFB\u5B57\u304C D \u305A\u3064\u5897\u3048\u308B\u5EA7\u6A19\u5217\u306E\
      \u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u548C\u30AF\u30A8\u30EA"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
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
    \ daily/algorithm/SignedDifferenceMonotonePath.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/SignedDifferenceMonotonePath.hpp\"\n#include\
    \ \"../daily/algorithm/RectangleMinimumSumProduct.hpp\"\n#include \"../daily/algorithm/MonotoneWageJourney.hpp\"\
    \n#include \"../daily/algorithm/StrideLabelGridDistance.hpp\"\n#include \"../daily/algorithm/AreaCappedRectangleLedger.hpp\"\
    \n#include \"../daily/algorithm/ExactSubboardOccurrences.hpp\"\n#include \"../daily/algorithm/AllLampSubsetIllumination.hpp\"\
    \n#include \"../daily/algorithm/RectangleTokenAssignments.hpp\"\n#include \"../daily/algorithm/MaximumZebraNeighbors.hpp\"\
    \n#include \"../daily/algorithm/ManhattanStationPair.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nnamespace {\nint get() {\n  int x;\n  std::cin\
    \ >> x;\n  return x;\n}\nBits rows(int h) {\n  Bits a(h);\n  for (auto &x : a)\
    \ {\n    std::cin >> x;\n  }\n  return a;\n}\nMatrix mat(int h, int w) {\n  Matrix\
    \ a(h, std::vector<std::int32_t>(w));\n  for (auto &row : a) {\n    for (auto\
    \ &x : row) {\n      x = get();\n    }\n  }\n  return a;\n}\n} // namespace\n\
    int main(int argc, char **argv) {\n  if (argc != 2) {\n    return 1;\n  }\n  std::string\
    \ s = argv[1];\n  if (s == \"abc147_e\") {\n    int h = get(), w = get();\n  \
    \  auto a = mat(h, w), b = mat(h, w);\n    std::cout << signed_difference_monotone_path(a,\
    \ b);\n  } else if (s == \"abc311_g\") {\n    int h = get(), w = get();\n    std::cout\
    \ << rectangle_minimum_sum_product(mat(h, w));\n  } else if (s == \"abc344_f\"\
    ) {\n    int n = get();\n    auto p = mat(n, n), r = mat(n, n - 1), d = mat(n\
    \ - 1, n);\n    std::cout << monotone_wage_journey(p, r, d);\n  } else if (s ==\
    \ \"abc089_d\") {\n    int h = get(), w = get(), d = get();\n    StrideLabelGridDistance\
    \ x(mat(h, w), d);\n    for (int k = get(); k > 0; --k) {\n      int l = get(),\
    \ r = get();\n      std::cout << x.distance(l, r) << '\\n';\n    }\n  } else if\
    \ (s == \"abc005_4\") {\n    int n = get();\n    AreaCappedRectangleLedger s0(mat(n,\
    \ n));\n    for (int k = get(); k > 0; --k) {\n      std::cout << s0.best(get()).value()\
    \ << '\\n';\n    }\n  } else if (s == \"abc054_b\") {\n    int h = get(), p =\
    \ get();\n    auto a = rows(h), b = rows(p);\n    std::cout << (exact_subboard_occurrences(a,\
    \ b).empty() ? \"No\" : \"Yes\");\n  } else if (s == \"hhkb2020_e\") {\n    int\
    \ h = get();\n    get();\n    auto a = rows(h);\n    for (auto &row : a) {\n \
    \     for (auto &c : row) {\n        c = c == '#' ? '1' : '0';\n      }\n    }\n\
    \    std::cout << all_lamp_subset_illumination(a, 1000000007);\n  } else if (s\
    \ == \"abc205_f\") {\n    int h = get(), w = get(), n = get();\n    std::vector<std::array<int,\
    \ 4>> v(n);\n    for (auto &z : v) {\n      for (int &p : z) {\n        p = get();\n\
    \      }\n      --z[0];\n      --z[1];\n    }\n    auto a = rectangle_token_assignments(h,\
    \ w, v);\n    std::cout << std::count_if(a.begin(), a.end(), [](auto &c) { return\
    \ c.has_value(); });\n  } else if (s == \"abc193_f\") {\n    std::cout << maximum_zebra_neighbors(rows(get())).first;\n\
    \  } else if (s == \"abc210_d\") {\n    int h = get(), w = get(), c = get();\n\
    \    std::cout << manhattan_station_pair(mat(h, w), c)->cost;\n  } else {\n  \
    \  return 1;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/SignedDifferenceMonotonePath.hpp
  - daily/algorithm/RectangleMinimumSumProduct.hpp
  - daily/algorithm/MonotoneWageJourney.hpp
  - daily/algorithm/StrideLabelGridDistance.hpp
  - daily/algorithm/AreaCappedRectangleLedger.hpp
  - daily/algorithm/ExactSubboardOccurrences.hpp
  - daily/algorithm/AllLampSubsetIllumination.hpp
  - daily/algorithm/RectangleTokenAssignments.hpp
  - daily/graph/MaxFlow.hpp
  - daily/algorithm/MaximumZebraNeighbors.hpp
  - daily/algorithm/ManhattanStationPair.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_19_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_19_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_19_samples.cpp
- /library/tests/sequence_grid2_19_samples.cpp.html
title: tests/sequence_grid2_19_samples.cpp
---
