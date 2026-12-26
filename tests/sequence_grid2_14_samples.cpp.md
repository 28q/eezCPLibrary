---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BalancedCutWithDiscount.hpp
    title: "\u4E00\u7DDA\u3067\u5207\u3063\u305F2\u9818\u57DF\u3092\u9023\u7D50\u306E\
      \u307E\u307E\u9AD8\u30051\u30BB\u30EB\u3060\u3051\u5272\u308A\u5F15\u304D\u7B49\
      \u548C\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BoardDictionaryWords.hpp
    title: "\u540C\u3058\u30BB\u30EB\u3092\u4F7F\u3044\u76F4\u3055\u306A\u30444\u8FD1\
      \u508D\u6B69\u884C\u3067\u8AAD\u3081\u308B\u8F9E\u66F8\u8A9E\u3092\u5217\u6319\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ClockwiseVPattern.hpp
    title: "1,2,0,2,\u2026\u3092\u4FDD\u3064\u5BFE\u89D2\u7D4C\u8DEF\u3092\u6642\u8A08\
      \u56DE\u308A\u306B\u4E00\u5EA6\u3060\u3051\u66F2\u3052\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctNeighborDigitColumns.hpp
    title: "\u5404\u5217\u3092\u5358\u8272\u306B\u3057\u96A3\u308A\u5408\u3046\u5217\
      \u3092\u7570\u8272\u306B\u3059\u308B\u6700\u5C11\u6570\u5B57\u5909\u66F4"
  - icon: ':warning:'
    path: daily/algorithm/MaxSignedPathProduct.hpp
    title: "\u6B63\u8CA0\u306E\u30BB\u30EB\u7A4D\u304C\u6700\u5927\u306B\u306A\u308B\
      \u5358\u8ABF\u8DEF\u3092\u5270\u4F59\u306E\u5927\u5C0F\u3068\u6DF7\u540C\u305B\
      \u305A\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/RechargeLitterTour.hpp
    title: "\u5145\u96FB\u5730\u70B9\u306E\u3042\u308B\u6559\u5BA4\u3067\u5168\u3066\
      \u306E\u3054\u307F\u3092\u56DE\u53CE\u3059\u308B\u6700\u5C11\u6B69\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ThreeCornerFruitTour.hpp
    title: "\u4E09\u9685\u304B\u3089\u53F3\u4E0B\u3078\u5404 N\u22121 \u624B\u3067\
      \u96C6\u3081\u3089\u308C\u308B\u679C\u5B9F\u7DCF\u91CF\u3092\u6700\u5927\u5316\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThresholdFloodProfile.hpp
    title: "\u5024\u304C\u95BE\u5024\u672A\u6E80\u306E\u30BB\u30EB\u3060\u3051\u3092\
      \u6B69\u3051\u308B\u3068\u304D\u306E\u5230\u9054\u6570\u3092\u5404\u95BE\u5024\
      \u3067\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TopRhombusBorders.hpp
    title: "\u50BE\u304D45\u5EA6\u306E\u83F1\u5F62\u306E\u5468\u308A\u3060\u3051\u3092\
      \u8DB3\u3057\u305F\u7570\u306A\u308B\u4E0A\u4F4D3\u548C"
  - icon: ':warning:'
    path: daily/algorithm/VisitEveryFloorPath.hpp
    title: "\u969C\u5BB3\u306E\u306A\u3044\u5168\u30BB\u30EB\u3092\u4E00\u5EA6\u305A\
      \u3064\u901A\u3063\u3066\u7D42\u70B9\u306B\u7740\u304F\u6B69\u884C\u6570"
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
    \ daily/algorithm/BoardDictionaryWords.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/BoardDictionaryWords.hpp\"\n#include \"../daily/algorithm/VisitEveryFloorPath.hpp\"\
    \n#include \"../daily/algorithm/ThresholdFloodProfile.hpp\"\n#include \"../daily/algorithm/DistinctNeighborDigitColumns.hpp\"\
    \n#include \"../daily/algorithm/MaxSignedPathProduct.hpp\"\n#include \"../daily/algorithm/ThreeCornerFruitTour.hpp\"\
    \n#include \"../daily/algorithm/ClockwiseVPattern.hpp\"\n#include \"../daily/algorithm/BalancedCutWithDiscount.hpp\"\
    \n#include \"../daily/algorithm/RechargeLitterTour.hpp\"\n#include \"../daily/algorithm/TopRhombusBorders.hpp\"\
    \n#include <iostream>\nusing namespace eez::daily::board;\nnamespace {\nint get()\
    \ {\n  int x;\n  std::cin >> x;\n  return x;\n}\nMatrix mat(int h, int w) {\n\
    \  Matrix a(h, std::vector<std::int32_t>(w));\n  for (auto &row : a) {\n    for\
    \ (auto &v : row) {\n      v = get();\n    }\n  }\n  return a;\n}\nBits str(int\
    \ h) {\n  Bits v(h);\n  for (auto &s : v) {\n    std::cin >> s;\n  }\n  return\
    \ v;\n}\n} // namespace\nint main(int argc, char **argv) {\n  if (argc != 2) {\n\
    \    return 1;\n  }\n  std::string s = argv[1];\n  int h = get(), w = get();\n\
    \  if (s == \"lc212\") {\n    auto b = str(h);\n    auto dict = str(get());\n\
    \    auto ans = board_dictionary_words(b, dict);\n    std::sort(ans.begin(), ans.end());\n\
    \    std::cout << ans.size() << '\\n';\n    for (auto z : ans) {\n      std::cout\
    \ << z << '\\n';\n    }\n  } else if (s == \"lc3568\") {\n    int cap = get();\n\
    \    std::cout << recharge_litter_tour(str(h), cap).value_or(-1);\n  } else {\n\
    \    auto a = mat(h, w);\n    if (s == \"lc980\") {\n      Bits b(h, std::string(w,\
    \ '.'));\n      Cell st{}, en{};\n      for (int i = 0; i < h; ++i) {\n      \
    \  for (int j = 0; j < w; ++j) {\n          if (a[i][j] < 0) {\n            b[i][j]\
    \ = '#';\n          }\n          if (a[i][j] == 1) {\n            st = {i, j};\n\
    \          }\n          if (a[i][j] == 2) {\n            en = {i, j};\n      \
    \    }\n        }\n      }\n      std::cout << visit_every_floor_path(b, st, en);\n\
    \    } else if (s == \"lc2503\") {\n      ThresholdFloodProfile p(a, {0, 0});\n\
    \      int q = get();\n      while (q--) {\n        std::cout << p.count_below(get())\
    \ << ' ';\n      }\n    } else if (s == \"lc3122\") {\n      std::cout << distinct_neighbor_digit_columns(a).changes;\n\
    \    } else if (s == \"lc1594\") {\n      auto v = max_signed_path_product(a);\n\
    \      std::cout << (v ? *v % 1000000007 : -1);\n    } else if (s == \"lc3363\"\
    ) {\n      std::cout << three_corner_fruit_tour(a);\n    } else if (s == \"lc3459\"\
    ) {\n      std::cout << clockwise_v_pattern(a);\n    } else if (s == \"lc3548\"\
    ) {\n      std::cout << (balanced_cut_with_discount(a) ? \"true\" : \"false\"\
    );\n    } else if (s == \"lc1878\") {\n      for (auto x : top_rhombus_borders(a))\
    \ {\n        std::cout << x << ' ';\n      }\n    } else {\n      return 1;\n\
    \    }\n  }\n}\n"
  dependsOn:
  - daily/algorithm/BoardDictionaryWords.hpp
  - daily/algorithm/VisitEveryFloorPath.hpp
  - daily/algorithm/ThresholdFloodProfile.hpp
  - daily/algorithm/DistinctNeighborDigitColumns.hpp
  - daily/algorithm/MaxSignedPathProduct.hpp
  - daily/algorithm/ThreeCornerFruitTour.hpp
  - daily/algorithm/ClockwiseVPattern.hpp
  - daily/algorithm/BalancedCutWithDiscount.hpp
  - daily/algorithm/RechargeLitterTour.hpp
  - daily/algorithm/TopRhombusBorders.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_14_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_14_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_14_samples.cpp
- /library/tests/sequence_grid2_14_samples.cpp.html
title: tests/sequence_grid2_14_samples.cpp
---
