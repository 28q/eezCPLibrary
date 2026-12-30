---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BudgetedLossWaiverPath.hpp
    title: "\u8CA0\u91CD\u307F\u3092\u9AD8\u3005 K \u500B\u3060\u3051 0 \u3068\u307F\
      \u306A\u3059\u5358\u8ABF\u8DEF\u6700\u5927\u548C"
  - icon: ':warning:'
    path: daily/algorithm/CoveredRowColumnSelection.hpp
    title: "\u3061\u3087\u3046\u3069 K \u5217\u3067 1 \u3092\u3059\u3079\u3066\u8986\
      \u3048\u308B\u884C\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DownhillSinkLabels.hpp
    title: "\u53B3\u5BC6\u306A\u6A19\u9AD8\u964D\u4E0B\u306E\u6709\u5411\u30B0\u30E9\
      \u30D5\u3067\u5230\u9054\u3059\u308B\u7D42\u70B9\u306E\u4E00\u610F\u6027\u5206\
      \u985E"
  - icon: ':warning:'
    path: daily/algorithm/KnightPassGridRoute.hpp
    title: "\u30CA\u30A4\u30C8\u79FB\u52D5\u56DE\u6570\u306B\u4E0A\u9650\u306E\u3042\
      \u308B\u683C\u5B50\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/LexicographicLitterRoute.hpp
    title: "\u6307\u5B9A\u30BB\u30EB\u306E\u901A\u904E\u6570\u3068\u305D\u306E\u96A3\
      \u63A5\u30BB\u30EB\u306E\u901A\u904E\u6570\u306E\u8F9E\u66F8\u9806\u6700\u77ED\
      \u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/MaskingTapeRegions.hpp
    title: "\u9577\u65B9\u5F62\u96C6\u5408\u3067\u8986\u308F\u308C\u3066\u3044\u306A\
      \u3044\u683C\u5B50\u306E\u56DB\u9023\u7D50\u6210\u5206\u9762\u7A4D"
  - icon: ':warning:'
    path: daily/algorithm/OrderedSkewerPacking.hpp
    title: "\u4E09\u8272\u306E\u6307\u5B9A\u30D1\u30BF\u30FC\u30F3\u3092\u306A\u3059\
      \u6C34\u5E73\u30FB\u5782\u76F4\u4E09\u9023\u7D9A\u30BB\u30EB\u306E\u6700\u5927\
      \u975E\u91CD\u8907\u9078\u629E"
  - icon: ':warning:'
    path: daily/algorithm/OrderedStripeRepainting.hpp
    title: "\u6307\u5B9A\u3057\u305F\u9806\u306E\u6C34\u5E73\u8272\u5E2F\u306B\u5857\
      \u308A\u76F4\u3059\u6700\u5C11\u30DE\u30B9\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RainbowRotationGroups.hpp
    title: "\u5171\u901A\u30E9\u30D9\u30EB\u3092\u8A31\u3059\u6700\u5927\u540C\u5024\
      \u6210\u5206\u306E\u524A\u9664\u30FB\u5217\u5727\u7E2E\u30FB\u5168\u4F53\u56DE\
      \u8EE2"
  - icon: ':warning:'
    path: daily/algorithm/VerticalCorridorDistance.hpp
    title: "\u5217\u3054\u3068\u306E\u901A\u884C\u53EF\u80FD\u306A\u9AD8\u3055\u533A\
      \u9593\u304B\u3089\u4E8C\u70B9\u9593\u8DDD\u96E2\u3092\u5F15\u304F"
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
    \ daily/algorithm/VerticalCorridorDistance.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/VerticalCorridorDistance.hpp\"\n#include \"\
    ../daily/algorithm/DownhillSinkLabels.hpp\"\n#include \"../daily/algorithm/OrderedStripeRepainting.hpp\"\
    \n#include \"../daily/algorithm/LexicographicLitterRoute.hpp\"\n#include \"../daily/algorithm/KnightPassGridRoute.hpp\"\
    \n#include \"../daily/algorithm/CoveredRowColumnSelection.hpp\"\n#include \"../daily/algorithm/BudgetedLossWaiverPath.hpp\"\
    \n#include \"../daily/algorithm/OrderedSkewerPacking.hpp\"\n#include \"../daily/algorithm/MaskingTapeRegions.hpp\"\
    \n#include \"../daily/algorithm/RainbowRotationGroups.hpp\"\n#include <iostream>\n\
    using namespace eez::daily::board;\nint get() {\n  int x;\n  std::cin >> x;\n\
    \  return x;\n}\nBits rows(int h) {\n  Bits b(h);\n  for (auto &s : b) {\n   \
    \ std::cin >> s;\n  }\n  return b;\n}\nMatrix mat(int h, int w) {\n  Matrix a(h,\
    \ std::vector<std::int32_t>(w));\n  for (auto &r : a) {\n    for (auto &x : r)\
    \ {\n      x = get();\n    }\n  }\n  return a;\n}\nint main(int argc, char **argv)\
    \ {\n  if (argc != 2) {\n    return 1;\n  }\n  std::string s = argv[1];\n  if\
    \ (s == \"abc365_f\") {\n    int n = get();\n    std::vector<std::pair<int, int>>\
    \ b(n);\n    for (auto &[l, r] : b) {\n      l = get();\n      r = get();\n  \
    \  }\n    VerticalCorridorDistance q(b);\n    for (int nQ = get(); nQ-- > 0;)\
    \ {\n      int l = get() - 1, y = get(), r = get() - 1, z = get();\n      std::cout\
    \ << q.distance(l, y, r, z) << '\\n';\n    }\n  } else if (s == \"joi2017yo_e\"\
    ) {\n    int h = get(), w = get(), sum = 0;\n    auto b = downhill_sink_labels(mat(h,\
    \ w));\n    for (auto &row : b) {\n      sum += std::count(row.begin(), row.end(),\
    \ -1);\n    }\n    std::cout << sum;\n  } else if (s == \"joi2016yo_c\") {\n \
    \   int h = get();\n    get();\n    std::cout << ordered_stripe_repainting(rows(h),\
    \ \"WBR\")->first;\n  } else if (s == \"joi2018ho_c\") {\n    int h = get();\n\
    \    get();\n    std::cout << ordered_skewer_packing(rows(h));\n  } else if (s\
    \ == \"joi2008ho_e\") {\n    int w = get(), h = get(), n = get();\n    std::vector<std::array<int,\
    \ 4>> rs(n);\n    for (auto &r : rs) {\n      for (auto &x : r) {\n        x =\
    \ get();\n      }\n    }\n    std::cout << masking_tape_regions(w, h, rs).size();\n\
    \  } else if (s == \"boj1445\") {\n    int h = get(), w = get();\n    auto b =\
    \ rows(h);\n    Cell a{}, z{};\n    for (int r = 0; r < h; ++r) {\n      for (int\
    \ c = 0; c < w; ++c) {\n        if (b[r][c] == 'S') {\n          a = {r, c};\n\
    \          b[r][c] = '.';\n        }\n        if (b[r][c] == 'F') {\n        \
    \  z = {r, c};\n          b[r][c] = '.';\n        }\n      }\n    }\n    auto\
    \ p = lexicographic_litter_route(b, a, z);\n    if (!p) {\n      return 2;\n \
    \   }\n    std::cout << p->first << ' ' << p->second;\n  } else if (s == \"boj1600\"\
    ) {\n    int k = get(), w = get(), h = get();\n    Bits b(h, std::string(w, '0'));\n\
    \    for (auto &row : b) {\n      for (auto &x : row) {\n        x = '0' + get();\n\
    \      }\n    }\n    std::cout << knight_pass_grid_route(b, {0, 0}, {h - 1, w\
    \ - 1}, k);\n  } else if (s == \"boj21609\") {\n    int n = get();\n    get();\n\
    \    std::cout << rainbow_rotation_groups(mat(n, n)).first;\n  } else if (s ==\
    \ \"lc3418\") {\n    int h = get(), w = get();\n    std::cout << *budgeted_loss_waiver_path(mat(h,\
    \ w), 2);\n  } else if (s == \"lc2397\") {\n    int h = get();\n    get();\n \
    \   int k = get();\n    std::cout << covered_row_column_selection(rows(h), k).first;\n\
    \  } else {\n    return 1;\n  }\n}\n"
  dependsOn:
  - daily/algorithm/VerticalCorridorDistance.hpp
  - daily/algorithm/DownhillSinkLabels.hpp
  - daily/algorithm/OrderedStripeRepainting.hpp
  - daily/algorithm/LexicographicLitterRoute.hpp
  - daily/algorithm/KnightPassGridRoute.hpp
  - daily/algorithm/CoveredRowColumnSelection.hpp
  - daily/algorithm/BudgetedLossWaiverPath.hpp
  - daily/algorithm/OrderedSkewerPacking.hpp
  - daily/algorithm/MaskingTapeRegions.hpp
  - daily/algorithm/RainbowRotationGroups.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_24_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_24_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_24_samples.cpp
- /library/tests/sequence_grid2_24_samples.cpp.html
title: tests/sequence_grid2_24_samples.cpp
---
