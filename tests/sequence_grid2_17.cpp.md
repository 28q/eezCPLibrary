---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CarvedCubeLines.hpp
    title: "\u4E09\u6B21\u5143\u683C\u5B50\u306E\u70B9\u524A\u9664\u3068\u8EF8\u5E73\
      \u884C\u306E\u5168\u9577\u76F4\u7DDA\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ColoredHopscotchPaths.hpp
    title: "\u884C\u30FB\u5217\u304C\u3068\u3082\u306B\u5897\u52A0\u3057\u96A3\u63A5\
      \u5024\u304C\u7570\u306A\u308B\u683C\u5B50\u7D4C\u8DEF\u6570"
  - icon: ':warning:'
    path: daily/algorithm/ExpandingRobotFootprint.hpp
    title: "\u5468\u671F\u7684\u306A\u5341\u5B57\u8FD1\u508D\u5897\u6B96\u3068\u5171\
      \u901A\u65B9\u5411\u79FB\u52D5\u3067\u5360\u6709\u53EF\u80FD\u306A\u5168\u30BB\
      \u30EB"
  - icon: ':warning:'
    path: daily/algorithm/InvertedGravityRescue.hpp
    title: "\u5782\u76F4\u79FB\u52D5\u3092\u5F37\u5236\u3059\u308B\u683C\u5B50\u3067\
      \u6307\u5B9A\u30BB\u30EB\u3092\u901A\u308B\u6700\u5C11\u65B9\u5411\u53CD\u8EE2\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/MaximalTwoColorPatches.hpp
    title: "\u4E8C\u8272\u306E\u9023\u7D50\u6210\u5206\u6761\u4EF6\u3092\u6E80\u305F\
      \u3059\u6975\u5927\u9577\u65B9\u5F62\u3092\u5217\u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NearRegularOneBoard.hpp
    title: "\u884C\u548C\u3068\u5217\u548C\u306E\u3070\u3089\u3064\u304D\u304C\u6700\
      \u5C0F\u306E\u914D\u7F6E\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OddEvenSquareFlips.hpp
    title: "\u5076\u6570\u8FBA\u306E\u5168\u6B63\u65B9\u5F62\u306E1\u306E\u500B\u6570\
      \u3092\u5947\u6570\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicGrassTollRoute.hpp
    title: "\u4E00\u5B9A\u6B69\u6570\u3054\u3068\u306B\u7740\u5730\u6599\u91D1\u3092\
      \u6255\u3046\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/RoutedBorderHerd.hpp
    title: "\u53F3\u30FB\u4E0B\u306E\u6A5F\u80FD\u30B0\u30E9\u30D5\u306E\u4E00\u70B9\
      \u53CD\u8EE2\u3068\u51FA\u53E3\u91CD\u307F\u306E\u5168\u59CB\u70B9\u7DCF\u548C"
  - icon: ':warning:'
    path: daily/algorithm/TwoRowToggleCorridor.hpp
    title: "2\xD7W \u306E\u4E8C\u5024\u683C\u5B50\u306E\u30BB\u30EB\u53CD\u8EE2\u3068\
      \u5BFE\u89D2\u7AEF\u70B9\u9593\u9023\u7D50\u6027"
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
    \ daily/algorithm/ColoredHopscotchPaths.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/ColoredHopscotchPaths.hpp\"\n#include \"../daily/algorithm/InvertedGravityRescue.hpp\"\
    \n#include \"../daily/algorithm/ExpandingRobotFootprint.hpp\"\n#include \"../daily/algorithm/RoutedBorderHerd.hpp\"\
    \n#include \"../daily/algorithm/CarvedCubeLines.hpp\"\n#include \"../daily/algorithm/MaximalTwoColorPatches.hpp\"\
    \n#include \"../daily/algorithm/PeriodicGrassTollRoute.hpp\"\n#include \"../daily/algorithm/TwoRowToggleCorridor.hpp\"\
    \n#include \"../daily/algorithm/NearRegularOneBoard.hpp\"\n#include \"../daily/algorithm/OddEvenSquareFlips.hpp\"\
    \n#include <iostream>\n#include <random>\n#include <numeric>\nusing namespace\
    \ eez::daily::board;\nnamespace {\nint checks = 0;\nvoid ck(bool t) {\n  ++checks;\n\
    \  if (!t) {\n    throw std::logic_error(\"case \" + std::to_string(checks));\n\
    \  }\n}\nstd::mt19937 gen(71529);\nint rnd(int n) { return gen() % n; }\nBits\
    \ binary(int h, int w, int mask) {\n  Bits g(h, std::string(w, '0'));\n  for (int\
    \ i = 0; i < h * w; ++i) {\n    g[i / w][i % w] += (mask >> i) & 1;\n  }\n  return\
    \ g;\n}\ntemplate <class F> void near(int h, int w, int i, F f) {\n  for (int\
    \ j = 0; j < h * w; ++j) {\n    if (std::abs(i / w - j / w) + std::abs(i % w -\
    \ j % w) == 1) {\n      f(j);\n    }\n  }\n}\nint gravity(const Bits &a, Cell\
    \ st, Cell to) {\n  int h = a.size(), w = a[0].size(), n = h * w;\n  std::vector<int>\
    \ d(n * 2, 999);\n  d[2 * (st.r * w + st.c)] = 0;\n  int ans = 999;\n  for (int\
    \ iter = 0; iter < 2 * n; ++iter) {\n    bool ch = false;\n    for (int i = 0;\
    \ i < n * 2; ++i) {\n      if (d[i] < 999) {\n        int r = i / 2 / w, c = i\
    \ / 2 % w, dir = (i & 1) ? -1 : 1;\n        while (true) {\n          if (Cell{r,\
    \ c} == to) {\n            ans = std::min(ans, d[i]);\n          }\n         \
    \ int nr = r + dir;\n          if (nr < 0 || nr == h) {\n            break;\n\
    \          }\n          if (a[nr][c] == '0') {\n            r = nr;\n        \
    \    continue;\n          }\n          auto relax = [&](int j, int cost) {\n \
    \           if (d[j] > d[i] + cost) {\n              d[j] = d[i] + cost;\n   \
    \           ch = true;\n            }\n          };\n          for (int b : {c\
    \ - 1, c + 1}) {\n            if (b >= 0 && b < w && a[r][b] == '0') {\n     \
    \         relax(2 * (r * w + b) + (i & 1), 0);\n            }\n          }\n \
    \         relax(2 * (r * w + c) + !(i & 1), 1);\n          break;\n        }\n\
    \      }\n    }\n    if (!ch) {\n      break;\n    }\n  }\n  return ans == 999\
    \ ? -1 : ans;\n}\nBits replicate(const Bits &a, int d) {\n  using U = std::uint64_t;\n\
    \  int h = a.size(), w = a[0].size();\n  U walls = 0, found = 0;\n  std::set<U>\
    \ cur;\n  for (int i = 0; i < h * w; ++i) {\n    U b = U(1) << i;\n    if (a[i\
    \ / w][i % w] == '#') {\n      walls |= b;\n    }\n    if (a[i / w][i % w] ==\
    \ 'S') {\n      found |= b;\n      cur.insert(b);\n    }\n  }\n  auto shift =\
    \ [&](U b, int k) {\n    return k == 0 ? b << 1 : k == 1 ? b >> 1 : k == 2 ? b\
    \ << w : b >> w;\n  };\n  for (int t = 1; !cur.empty() && t <= d * (h + w + 2);\
    \ ++t) {\n    std::set<U> next;\n    for (auto b : cur) {\n      for (int k =\
    \ 0; k < 4; ++k) {\n        auto z = shift(b, k);\n        if (z & walls) {\n\
    \          continue;\n        }\n        found |= z;\n        if (t % d == 0)\
    \ {\n          auto old = z;\n          for (int j = 0; j < 4; ++j) {\n      \
    \      z |= shift(old, j);\n          }\n          if (z & walls) {\n        \
    \    continue;\n          }\n          found |= z;\n        }\n        next.insert(z);\n\
    \      }\n    }\n    cur.swap(next);\n  }\n  Bits ans(h, std::string(w, '0'));\n\
    \  for (int i = 0; i < h * w; ++i) {\n    if ((found >> i) & 1) {\n      ans[i\
    \ / w][i % w] = '1';\n    }\n  }\n  return ans;\n}\nstd::set<std::array<int, 4>>\
    \ patches(const Bits &a) {\n  int h = a.size(), w = a[0].size();\n  using B =\
    \ std::array<int, 4>;\n  std::vector<B> good;\n  for (int t = 0; t < h; ++t) {\n\
    \    for (int b = t + 1; b <= h; ++b) {\n      for (int l = 0; l < w; ++l) {\n\
    \        for (int r = l + 1; r <= w; ++r) {\n          std::set<int> left;\n \
    \         for (int i = t; i < b; ++i) {\n            for (int j = l; j < r; ++j)\
    \ {\n              left.insert(i * w + j);\n            }\n          }\n     \
    \     std::map<char, int> components;\n          while (!left.empty()) {\n   \
    \         int i = *left.begin();\n            char x = a[i / w][i % w];\n    \
    \        ++components[x];\n            std::set<int> frontier{i};\n          \
    \  left.erase(i);\n            while (!frontier.empty()) {\n              int\
    \ z = *frontier.begin();\n              frontier.erase(z);\n              near(h,\
    \ w, z, [&](int j) {\n                if (a[j / w][j % w] == x && left.erase(j))\
    \ {\n                  frontier.insert(j);\n                }\n              });\n\
    \            }\n          }\n          if (components.size() == 2 &&\n       \
    \       ((components.begin()->second == 1) != (components.rbegin()->second ==\
    \ 1))) {\n            good.push_back({t, l, b, r});\n          }\n        }\n\
    \      }\n    }\n  }\n  std::set<B> answer;\n  for (auto x : good) {\n    bool\
    \ max = true;\n    for (auto y : good) {\n      if (y != x && y[0] <= x[0] &&\
    \ y[1] <= x[1] && x[2] <= y[2] && x[3] <= y[3]) {\n        max = false;\n    \
    \  }\n    }\n    if (max) {\n      answer.insert(x);\n    }\n  }\n  return answer;\n\
    }\nint grass(const Matrix &a, int p, int price, Cell s, Cell t) {\n  int h = a.size(),\
    \ w = a[0].size(), n = h * w, inf = 1 << 26;\n  std::vector<int> cur(n, inf);\n\
    \  cur[s.r * w + s.c] = 0;\n  int ans = cur[t.r * w + t.c];\n  for (int k = 1;\
    \ k < n * p; ++k) {\n    std::vector<int> next(n, inf);\n    for (int i = 0; i\
    \ < n; ++i) {\n      if (cur[i] != inf) {\n        near(h, w, i, [&](int j) {\n\
    \          next[j] = std::min(next[j], cur[i] + price + (k % p ? 0 : a[j / w][j\
    \ % w]));\n        });\n      }\n    }\n    cur.swap(next);\n    ans = std::min(ans,\
    \ cur[t.r * w + t.c]);\n  }\n  return ans;\n}\n} // namespace\nint main() {\n\
    \  for (int iter = 0; iter < 900; ++iter) {\n    int h = 1 + rnd(5), w = 1 + rnd(6);\n\
    \    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto &row : a) {\n \
    \     for (auto &x : row) {\n        x = rnd(4);\n      }\n    }\n    std::vector<std::vector<int>>\
    \ d(h, std::vector<int>(w));\n    d[0][0] = 1;\n    for (int i = 0; i < h; ++i)\
    \ {\n      for (int j = 0; j < w; ++j) {\n        for (int r = 0; r < i; ++r)\
    \ {\n          for (int c = 0; c < j; ++c) {\n            if (a[r][c] != a[i][j])\
    \ {\n              d[i][j] += d[r][c];\n            }\n          }\n        }\n\
    \      }\n    }\n    auto p = 1u + gen() % 99;\n    ck(colored_hopscotch_paths(a,\
    \ p) == d.back().back() % p);\n  }\n  for (int m = 0; m < 512; ++m) {\n    auto\
    \ a = binary(3, 3, m);\n    for (int j = 0; j < 5; ++j) {\n      Cell p{rnd(3),\
    \ rnd(3)}, q{rnd(3), rnd(3)};\n      a[p.r][p.c] = a[q.r][q.c] = '0';\n      ck(inverted_gravity_rescue(a,\
    \ p, q) == gravity(a, p, q));\n    }\n  }\n  for (int i = 0; i < 1100; ++i) {\n\
    \    int h = 4 + rnd(4), w = 4 + rnd(4), d = 1 + rnd(4);\n    Bits g(h, std::string(w,\
    \ '#'));\n    for (int r = 1; r < h - 1; ++r) {\n      for (int c = 1; c < w -\
    \ 1; ++c) {\n        int z = rnd(10);\n        g[r][c] = z < 2 ? '#' : z < 4 ?\
    \ 'S' : '.';\n      }\n    }\n    ck(expanding_robot_footprint(g, d) == replicate(g,\
    \ d));\n  }\n  for (int it = 0; it < 200; ++it) {\n    int h = 1 + rnd(6), w =\
    \ 1 + rnd(6);\n    Bits a(h, std::string(w, 'R'));\n    for (auto &row : a) {\n\
    \      for (auto &x : row) {\n        if (rnd(2)) {\n          x = 'D';\n    \
    \    }\n      }\n    }\n    std::vector<int> r(h), b(w);\n    for (auto &x : r)\
    \ {\n      x = rnd(99);\n    }\n    for (auto &x : b) {\n      x = rnd(99);\n\
    \    }\n    auto calc = [&]() {\n      int z = 0;\n      for (int u = 0; u < h;\
    \ ++u) {\n        for (int v = 0; v < w; ++v) {\n          int x = u, y = v;\n\
    \          while (x < h && y < w) {\n            if (a[x][y] == 'R') {\n     \
    \         ++y;\n            } else {\n              ++x;\n            }\n    \
    \      }\n          z += x == h ? b[y] : r[x];\n        }\n      }\n      return\
    \ z;\n    };\n    RoutedBorderHerd a0(a, r, b);\n    ck(a0.total() == calc());\n\
    \    for (int j = 0; j < 25; ++j) {\n      int x = rnd(h), y = rnd(w);\n     \
    \ a[x][y] = a[x][y] == 'R' ? 'D' : 'R';\n      ck(a0.flip({x, y}) == calc());\n\
    \    }\n  }\n  for (int n = 2; n <= 4; ++n) {\n    for (int ii = 0; ii < 40; ++ii)\
    \ {\n      CarvedCubeLines c(n);\n      std::set<std::array<int, 3>> gone;\n \
    \     for (int q = 0; q < 2 * n * n * n; ++q) {\n        int x = rnd(n), y = rnd(n),\
    \ z = rnd(n);\n        gone.insert({x, y, z});\n        int ans = 0;\n       \
    \ for (int i = 0; i < n; ++i) {\n          for (int j = 0; j < n; ++j) {\n   \
    \         for (int axis = 0; axis < 3; ++axis) {\n              bool all = true;\n\
    \              for (int k = 0; k < n; ++k) {\n                std::array pp{i,\
    \ j, k};\n                std::rotate(pp.begin(), pp.begin() + axis, pp.end());\n\
    \                all &= gone.contains(pp);\n              }\n              ans\
    \ += all;\n            }\n          }\n        }\n        ck(c.erase(x, y, z)\
    \ == ans);\n      }\n    }\n  }\n  for (int i = 0; i < 350; ++i) {\n    int h\
    \ = 1 + rnd(4), w = 1 + rnd(4);\n    Bits b(h, std::string(w, 'A'));\n    for\
    \ (auto &row : b) {\n      for (char &x : row) {\n        x += rnd(3);\n     \
    \ }\n    }\n    auto v = maximal_two_color_patches(b);\n    ck(std::set<std::array<int,\
    \ 4>>(v.begin(), v.end()) == patches(b));\n  }\n  for (int i = 0; i < 450; ++i)\
    \ {\n    int h = 1 + rnd(4), w = 1 + rnd(4), p = 1 + rnd(4), step = rnd(5);\n\
    \    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto &row : a) {\n \
    \     for (auto &x : row) {\n        x = rnd(16);\n      }\n    }\n    Cell s{rnd(h),\
    \ rnd(w)}, t{rnd(h), rnd(w)};\n    ck(periodic_grass_toll_route(a, s, t, step,\
    \ p) == grass(a, p, step, s, t));\n  }\n  for (int w = 1; w <= 7; ++w) {\n   \
    \ TwoRowToggleCorridor a(w);\n    int prev = 0;\n    for (int i = 0; i < (1 <<\
    \ (2 * w)); ++i) {\n      int g = i ^ (i >> 1);\n      if (i) {\n        int j\
    \ = std::countr_zero(static_cast<unsigned>(g ^ prev));\n        a.toggle({j /\
    \ w, j % w});\n      }\n      prev = g;\n      std::set<int> s;\n      if (!(g\
    \ & 1)) {\n        s.insert(0);\n      }\n      for (int k = 0; k < 2 * w; ++k)\
    \ {\n        auto v = s;\n        for (int j : v) {\n          near(2, w, j, [&](int\
    \ x) {\n            if (!(g & (1 << x))) {\n              s.insert(x);\n     \
    \       }\n          });\n        }\n      }\n      ck(a.connected() == s.contains(2\
    \ * w - 1));\n    }\n  }\n  for (int n = 1; n <= 3; ++n) {\n    std::vector<int>\
    \ best(n * n + 1, 99);\n    for (int mask = 0; mask < 1 << (n * n); ++mask) {\n\
    \      auto a = binary(n, n, mask);\n      std::vector<int> r(n), c(n);\n    \
    \  for (int i = 0; i < n; ++i) {\n        for (int j = 0; j < n; ++j) {\n    \
    \      int v = a[i][j] - '0';\n          r[i] += v;\n          c[j] += v;\n  \
    \      }\n      }\n      auto span = [](auto &x) {\n        auto lo = *std::min_element(x.begin(),\
    \ x.end()), hi = *std::max_element(x.begin(), x.end());\n        return (hi -\
    \ lo) * (hi - lo);\n      };\n      int k = std::popcount(unsigned(mask));\n \
    \     best[k] = std::min(best[k], span(r) + span(c));\n    }\n    for (int k =\
    \ 0; k <= n * n; ++k) {\n      ck(near_regular_one_board(n, k).first == best[k]);\n\
    \    }\n  }\n  for (int h = 1; h <= 3; ++h) {\n    for (int w = 1; w <= 3; ++w)\
    \ {\n      std::vector<int> good;\n      for (int y = 0; y < 1 << (h * w); ++y)\
    \ {\n        auto a = binary(h, w, y);\n        bool valid = true;\n        for\
    \ (int r = 1; r < h; ++r) {\n          for (int c = 1; c < w; ++c) {\n       \
    \     int cnt = (a[r - 1][c - 1] - '0') + (a[r][c - 1] - '0') + (a[r - 1][c] -\
    \ '0') +\n                      (a[r][c] - '0');\n            if (cnt % 2 == 0)\
    \ {\n              valid = false;\n            }\n          }\n        }\n   \
    \     if (valid) {\n          good.push_back(y);\n        }\n      }\n      for\
    \ (int x = 0; x < 1 << (h * w); ++x) {\n        int ans = 16;\n        for (int\
    \ y : good) {\n          ans = std::min(ans, std::popcount(unsigned(x ^ y)));\n\
    \        }\n        ck(odd_even_square_flips(binary(h, w, x)) == ans);\n     \
    \ }\n    }\n  }\n  ck(odd_even_square_flips({\"0000\", \"0000\", \"0000\", \"\
    0000\"}) == -1);\n  std::cout << checks << \" independent checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ColoredHopscotchPaths.hpp
  - daily/algorithm/InvertedGravityRescue.hpp
  - daily/algorithm/ExpandingRobotFootprint.hpp
  - daily/algorithm/RoutedBorderHerd.hpp
  - daily/algorithm/CarvedCubeLines.hpp
  - daily/algorithm/MaximalTwoColorPatches.hpp
  - daily/algorithm/PeriodicGrassTollRoute.hpp
  - daily/algorithm/TwoRowToggleCorridor.hpp
  - daily/algorithm/NearRegularOneBoard.hpp
  - daily/algorithm/OddEvenSquareFlips.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_17.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_17.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_17.cpp
- /library/tests/sequence_grid2_17.cpp.html
title: tests/sequence_grid2_17.cpp
---
