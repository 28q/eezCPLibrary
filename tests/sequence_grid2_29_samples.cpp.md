---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ArithmeticCenterCompletion.hpp
    title: "\u4E2D\u592E\u306E\u6574\u6570\u3092\u88DC\u3044\u3001\u7B49\u5DEE\u3068\
      \u306A\u308B3\u30DE\u30B9\u7DDA\u3092\u6700\u591A\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BlockedLineSplitGame.hpp
    title: "\u969C\u5BB3\u7269\u306B\u89E6\u308C\u306A\u3044\u76F4\u7DDA\u3092\u5857\
      \u308B\u5206\u5272\u30B2\u30FC\u30E0\u306E\u52DD\u3061\u521D\u624B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/CompassArrowRetention.hpp
    title: "\u65B9\u5411\u4ED8\u304D\u53EF\u8996\u30B0\u30E9\u30D5\u3092\u76E4\u5916\
      \u3078\u9077\u79FB\u3057\u306A\u3044\u3088\u3046\u306B\u3059\u308B\u6700\u5C11\
      \u70B9\u5909\u66F4"
  - icon: ':warning:'
    path: daily/algorithm/CornerlessBalancedBlade.hpp
    title: "\u56DB\u9685\u3092\u9664\u304F\u8CEA\u91CF\u306E\u91CD\u5FC3\u304C\u4E2D\
      \u5FC3\u306B\u4E00\u81F4\u3059\u308B\u6700\u5927\u6B63\u65B9\u5F62"
  - icon: ':warning:'
    path: daily/algorithm/DirectionalMarketLocation.hpp
    title: "\u65B9\u5411\u5225\u534A\u5E73\u9762\u306E\u652F\u6301\u6570\u304C\u6700\
      \u5927\u306E\u683C\u5B50\u70B9"
  - icon: ':warning:'
    path: daily/algorithm/DoubledBlockHamiltonTour.hpp
    title: "2\u500D\u62E1\u5927\u3057\u305F\u9023\u7D50\u30BB\u30EB\u96C6\u5408\u306E\
      \u30CF\u30DF\u30EB\u30C8\u30F3\u9589\u8DEF\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/GreedyCheckerSquarePeeling.hpp
    title: "\u6700\u5927\u5E02\u677E\u90E8\u5206\u6B63\u65B9\u5F62\u306E\u8F9E\u66F8\
      \u9806\u53CD\u5FA9\u5207\u308A\u51FA\u3057"
  - icon: ':warning:'
    path: daily/algorithm/LayeredDiamondLanding.hpp
    title: "\u4E8C\u65B9\u5411\u306E\u5BB9\u91CF\u5236\u9650\u4ED8\u304D\u4E00\u69D8\
      \u9078\u629E\u306B\u3088\u308B\u83F1\u5F62\u683C\u5B50\u70B9\u306E\u5360\u6709\
      \u78BA\u7387"
  - icon: ':warning:'
    path: daily/algorithm/LineHeightMowing.hpp
    title: "\u884C\u30FB\u5217\u306B\u5BFE\u3059\u308B chmin \u64CD\u4F5C\u3067\u76EE\
      \u6A19\u884C\u5217\u3092\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/RectangleMinimumCutReward.hpp
    title: "\u30BB\u30EB\u306B\u5206\u5272\u3059\u308B\u30AE\u30ED\u30C1\u30F3\u5207\
      \u65AD\u306B\u3088\u308B\u6700\u5927\u5831\u916C"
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
    \ daily/algorithm/LineHeightMowing.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/LineHeightMowing.hpp\"\n#include \"../daily/algorithm/CompassArrowRetention.hpp\"\
    \n#include \"../daily/algorithm/CornerlessBalancedBlade.hpp\"\n#include \"../daily/algorithm/GreedyCheckerSquarePeeling.hpp\"\
    \n#include \"../daily/algorithm/RectangleMinimumCutReward.hpp\"\n#include \"../daily/algorithm/ArithmeticCenterCompletion.hpp\"\
    \n#include \"../daily/algorithm/DirectionalMarketLocation.hpp\"\n#include \"../daily/algorithm/LayeredDiamondLanding.hpp\"\
    \n#include \"../daily/algorithm/BlockedLineSplitGame.hpp\"\n#include \"../daily/algorithm/DoubledBlockHamiltonTour.hpp\"\
    \n#include <iostream>\n#include <set>\nusing namespace eez::daily::board;\nusing\
    \ std::cin;\nusing std::cout;\nMatrix mat(int h, int w) {\n  Matrix a(h, std::vector<int>(w));\n\
    \  for (auto &r : a) {\n    for (int &x : r) {\n      cin >> x;\n    }\n  }\n\
    \  return a;\n}\nBits rows(int h) {\n  Bits a(h);\n  for (auto &r : a) {\n   \
    \ cin >> r;\n  }\n  return a;\n}\nbool tour(const Bits &a, const std::string &s)\
    \ {\n  int h = a.size(), w = a[0].size(), cnt = 0, r = 0, c = 0;\n  for (auto\
    \ &row : a) {\n    cnt += std::count(row.begin(), row.end(), '1');\n  }\n  if\
    \ (int(s.size()) != 4 * cnt) {\n    return false;\n  }\n  std::set<std::pair<int,\
    \ int>> seen;\n  for (char t : s) {\n    if (r < 0 || c < 0 || r >= 2 * h || c\
    \ >= 2 * w || a[r / 2][c / 2] != '1' ||\n        !seen.emplace(r, c).second) {\n\
    \      return false;\n    }\n    if (t == 'N') {\n      --r;\n    } else if (t\
    \ == 'E') {\n      ++c;\n    } else if (t == 'S') {\n      ++r;\n    } else if\
    \ (t == 'W') {\n      --c;\n    } else {\n      return false;\n    }\n  }\n  return\
    \ !r && !c;\n}\nint main(int ac, char **av) {\n  if (ac != 2) {\n    return 2;\n\
    \  }\n  std::string n = av[1];\n  int h, w;\n  if (n == \"falling_diamonds\")\
    \ {\n    int count, x, y;\n    long double ref;\n    cin >> count >> x >> y >>\
    \ ref;\n    if (std::abs(layered_diamond_landing(count, x, y) - ref) <= 1e-6L)\
    \ {\n      cout << \"OK\";\n    }\n  } else if (n == \"arithmetic_square\") {\n\
    \    Matrix a(3, std::vector<int>(3));\n    for (int i = 0; i < 9; ++i) {\n  \
    \    if (i != 4) {\n        cin >> a[i / 3][i % 3];\n      }\n    }\n    cout\
    \ << arithmetic_center_completion(a).first;\n  } else if (n == \"manhattan_crepe_cart\"\
    ) {\n    int p, q;\n    cin >> p >> q;\n    std::vector<MarketVoter> v(p);\n \
    \   for (auto &x : v) {\n      cin >> x.x >> x.y >> x.direction;\n    }\n    auto\
    \ a = directional_market_location(q, v);\n    cout << a.x << ' ' << a.y;\n  }\
    \ else {\n    cin >> h >> w;\n    if (n == \"lawnmower\") {\n      cout << (line_height_mowing(mat(h,\
    \ w), 100) ? \"YES\" : \"NO\");\n    } else if (n == \"pegman\") {\n      auto\
    \ v = compass_arrow_retention(rows(h));\n      if (v) {\n        cout << v->first;\n\
    \      } else {\n        cout << \"IMPOSSIBLE\";\n      }\n    } else if (n ==\
    \ \"spinning_blade\") {\n      int d;\n      cin >> d;\n      auto b = rows(h);\n\
    \      Matrix a(h, std::vector<int>(w));\n      for (int i = 0; i < h; ++i) {\n\
    \        for (int j = 0; j < w; ++j) {\n          a[i][j] = b[i][j] - '0' + d;\n\
    \        }\n      }\n      auto p = cornerless_balanced_blade(a);\n      if (p)\
    \ {\n        cout << p->first;\n      } else {\n        cout << \"IMPOSSIBLE\"\
    ;\n      }\n    } else if (n == \"making_chess_boards\") {\n      auto b = rows(h);\n\
    \      Bits a(h, std::string(w, '0'));\n      for (int r = 0; r < h; ++r) {\n\
    \        for (int c = 0; c < w; ++c) {\n          char z = b[r][c / 4];\n    \
    \      int v = z <= '9' ? z - '0' : 10 + z - 'A';\n          a[r][c] += (v >>\
    \ (3 - c % 4)) & 1;\n        }\n      }\n      std::map<int, int, std::greater<int>>\
    \ count;\n      for (auto p : greedy_checker_square_peeling(a)) {\n        ++count[p.size];\n\
    \      }\n      cout << count.size() << '\\n';\n      for (auto [k, v] : count)\
    \ {\n        cout << k << ' ' << v << '\\n';\n      }\n    } else if (n == \"\
    matrix_cutting\") {\n      cout << rectangle_minimum_cut_reward(mat(h, w));\n\
    \    } else if (n == \"bacterial_tactics\") {\n      cout << blocked_line_split_game(rows(h)).winning;\n\
    \    } else if (n == \"hamiltonian_tour\") {\n      auto a = rows(h);\n      for\
    \ (auto &row : a) {\n        for (char &c : row) {\n          c = c == '*' ? '1'\
    \ : '0';\n        }\n      }\n      std::string ref;\n      cin >> ref;\n    \
    \  auto p = doubled_block_hamilton_tour(a);\n      if (ref == \"IMPOSSIBLE\" ?\
    \ !p : (p && tour(a, ref) && tour(a, *p))) {\n        cout << \"OK\";\n      }\n\
    \    } else {\n      return 2;\n    }\n  }\n}\n"
  dependsOn:
  - daily/algorithm/LineHeightMowing.hpp
  - daily/algorithm/CompassArrowRetention.hpp
  - daily/algorithm/CornerlessBalancedBlade.hpp
  - daily/algorithm/GreedyCheckerSquarePeeling.hpp
  - daily/algorithm/RectangleMinimumCutReward.hpp
  - daily/algorithm/ArithmeticCenterCompletion.hpp
  - daily/algorithm/DirectionalMarketLocation.hpp
  - daily/algorithm/LayeredDiamondLanding.hpp
  - daily/algorithm/BlockedLineSplitGame.hpp
  - daily/algorithm/DoubledBlockHamiltonTour.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_29_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_29_samples.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_29_samples.cpp
- /library/tests/sequence_grid2_29_samples.cpp.html
title: tests/sequence_grid2_29_samples.cpp
---
