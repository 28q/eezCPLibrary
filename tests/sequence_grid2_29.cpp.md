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
    \n#include <iostream>\n#include <random>\n#include <set>\n#include <tuple>\nusing\
    \ namespace eez::daily::board;\nnamespace {\nint checks = 0;\nvoid ck(bool b)\
    \ {\n  if (!b) {\n    throw std::logic_error(\"case \" + std::to_string(checks));\n\
    \  }\n  ++checks;\n}\nstd::mt19937 rng(29123);\nint rd(int n) { return rng() %\
    \ n; }\nvoid pointwise() {\n  for (int it = 0; it < 1500; ++it) {\n    int h =\
    \ 1 + rd(3), w = 1 + rd(3);\n    Matrix a(h, std::vector<int>(w));\n    for (auto\
    \ &r : a) {\n      for (int &v : r) {\n        v = rd(3);\n      }\n    }\n  \
    \  bool ok = false;\n    int power = 1;\n    for (int i = 0; i < h + w; ++i) {\n\
    \      power *= 3;\n    }\n    for (int code = 0; code < power && !ok; ++code)\
    \ {\n      int x = code;\n      std::vector<int> line(h + w);\n      for (int\
    \ &v : line) {\n        v = x % 3;\n        x /= 3;\n      }\n      ok = true;\n\
    \      for (int r = 0; r < h; ++r) {\n        for (int c = 0; c < w; ++c) {\n\
    \          ok &= std::min(line[r], line[h + c]) == a[r][c];\n        }\n     \
    \ }\n    }\n    auto plan = line_height_mowing(a, 2);\n    ck(bool(plan) == ok);\n\
    \    if (plan) {\n      for (int r = 0; r < h; ++r) {\n        for (int c = 0;\
    \ c < w; ++c) {\n          ck(std::min(plan->first[r], plan->second[c]) == a[r][c]);\n\
    \        }\n      }\n    }\n  }\n  for (int it = 0; it < 3000; ++it) {\n    Matrix\
    \ a(3, std::vector<int>(3));\n    for (auto &r : a) {\n      for (int &v : r)\
    \ {\n        v = rd(13) - 6;\n      }\n    }\n    auto score = [&](int mid) {\n\
    \      a[1][1] = mid;\n      int s = 0;\n      for (int r = 0; r < 3; ++r) {\n\
    \        s += a[r][0] + a[r][2] == 2 * a[r][1];\n        s += a[0][r] + a[2][r]\
    \ == 2 * a[1][r];\n      }\n      return s + (a[0][0] + a[2][2] == 2 * mid) +\
    \ (a[2][0] + a[0][2] == 2 * mid);\n    };\n    int best = 0;\n    for (int k =\
    \ -8; k <= 8; ++k) {\n      best = std::max(best, score(k));\n    }\n    auto\
    \ v = arithmetic_center_completion(a);\n    ck(v.first == best && score(v.second)\
    \ == best);\n  }\n  for (int it = 0; it < 3000; ++it) {\n    int q = rd(9), p\
    \ = rd(18);\n    std::vector<MarketVoter> vs(p);\n    for (auto &v : vs) {\n \
    \     v = {rd(q + 1), rd(q + 1), \"NESW\"[rd(4)]};\n    }\n    int opt = -1, bx\
    \ = 0, by = 0;\n    for (int x = 0; x <= q; ++x) {\n      for (int y = 0; y <=\
    \ q; ++y) {\n        int sc = 0;\n        for (auto v : vs) {\n          sc +=\
    \ (v.direction == 'E' && x > v.x) || (v.direction == 'W' && x < v.x) ||\n    \
    \            (v.direction == 'N' && y > v.y) || (v.direction == 'S' && y < v.y);\n\
    \        }\n        if (opt < sc) {\n          opt = sc;\n          bx = x;\n\
    \          by = y;\n        }\n      }\n    }\n    auto pnt = directional_market_location(q,\
    \ vs);\n    ck(pnt.x == bx && pnt.y == by && pnt.votes == opt);\n  }\n}\nvoid\
    \ cuts() {\n  for (int it = 0; it < 1500; ++it) {\n    int h = 1 + rd(7), w =\
    \ 1 + rd(7);\n    Bits a(h, std::string(w, '0'));\n    Matrix val(h, std::vector<int>(w));\n\
    \    for (int i = 0; i < h * w; ++i) {\n      a[i / w][i % w] += rd(2);\n    \
    \  val[i / w][i % w] = rd(5);\n    }\n    auto v = greedy_checker_square_peeling(a);\n\
    \    int index = 0;\n    for (;;) {\n      int best = 0, rr = 0, cc = 0;\n   \
    \   for (int r = 0; r < h; ++r) {\n        for (int c = 0; c < w; ++c) {\n   \
    \       for (int d = 1; r + d <= h && c + d <= w; ++d) {\n            bool ok\
    \ = true;\n            for (int y = r; y < r + d && ok; ++y) {\n             \
    \ for (int x = c; x < c + d; ++x) {\n                ok &= a[y][x] != 'X' &&\n\
    \                      int(a[y][x] - '0') == ((a[r][c] - '0') ^ ((x - c + y -\
    \ r) & 1));\n              }\n            }\n            if (!ok) {\n        \
    \      break;\n            }\n            if (best < d) {\n              best\
    \ = d;\n              rr = r;\n              cc = c;\n            }\n        \
    \  }\n        }\n      }\n      if (!best) {\n        break;\n      }\n      ck(index\
    \ < int(v.size()) && v[index].size == best && v[index].first == Cell{rr, cc});\n\
    \      ++index;\n      for (int r = rr; r < rr + best; ++r) {\n        for (int\
    \ c = cc; c < cc + best; ++c) {\n          a[r][c] = 'X';\n        }\n      }\n\
    \    }\n    ck(index == int(v.size()));\n    int max = 0, br = 0, bc = 0;\n  \
    \  for (int n = 3; n <= std::min(w, h); ++n) {\n      for (int r = 0; r + n <=\
    \ h; ++r) {\n        for (int c = 0; c + n <= w; ++c) {\n          int xx = 0,\
    \ yy = 0;\n          for (int i = 0; i < n; ++i) {\n            for (int j = 0;\
    \ j < n; ++j) {\n              if ((i == 0 || i == n - 1) && (j == 0 || j == n\
    \ - 1)) {\n                continue;\n              }\n              xx += val[r\
    \ + i][c + j] * (2 * j - n + 1);\n              yy += val[r + i][c + j] * (2 *\
    \ i - n + 1);\n            }\n          }\n          if (xx == 0 && yy == 0 &&\
    \ n > max) {\n            max = n;\n            br = r;\n            bc = c;\n\
    \          }\n        }\n      }\n    }\n    auto blade = cornerless_balanced_blade(val);\n\
    \    ck(bool(blade) == bool(max) &&\n       (!blade || (blade->first == max &&\
    \ blade->second == Cell{br, bc})));\n  }\n  for (int it = 0; it < 700; ++it) {\n\
    \    int h = 1 + rd(2), w = 1 + rd(3), n = h * w;\n    Matrix a(h, std::vector<int>(w));\n\
    \    for (auto &r : a) {\n      for (int &v : r) {\n        v = rd(9) - 4;\n \
    \     }\n    }\n    int best = -100;\n    auto f = [&](auto &&self, const std::vector<unsigned>\
    \ &parts, int score) -> void {\n      if (int(parts.size()) == n) {\n        best\
    \ = std::max(best, score);\n        return;\n      }\n      for (int k = 0; k\
    \ < int(parts.size()); ++k) {\n        auto mask = parts[k];\n        int mn =\
    \ 100;\n        for (int i = 0; i < n; ++i) {\n          if (mask >> i & 1U) {\n\
    \            mn = std::min(mn, a[i / w][i % w]);\n          }\n        }\n   \
    \     for (int dir = 0; dir < 2; ++dir) {\n          for (int split = 1; split\
    \ < (dir ? h : w); ++split) {\n            unsigned half = 0;\n            for\
    \ (int i = 0; i < n; ++i) {\n              if ((mask >> i & 1U) && (dir ? i /\
    \ w : i % w) < split) {\n                half |= 1U << i;\n              }\n \
    \           }\n            if (!half || half == mask) {\n              continue;\n\
    \            }\n            auto next = parts;\n            next[k] = half;\n\
    \            next.push_back(mask ^ half);\n            self(self, next, score\
    \ + mn);\n          }\n        }\n      }\n    };\n    f(f, {(1U << n) - 1}, 0);\n\
    \    ck(rectangle_minimum_cut_reward(a) == best);\n  }\n}\nvoid arrows() {\n \
    \ for (int it = 0; it < 450; ++it) {\n    int h = 1 + rd(2), w = 1 + rd(3);\n\
    \    Bits a(h, std::string(w, '.'));\n    std::vector<int> pts;\n    std::string\
    \ dirs = \"^>v<\";\n    for (int i = 0; i < h * w; ++i) {\n      if (rd(3)) {\n\
    \        pts.push_back(i);\n        a[i / w][i % w] = dirs[rd(4)];\n      }\n\
    \    }\n    auto cost = [&](const Bits &b) {\n      int k = 0;\n      for (int\
    \ i : pts) {\n        k += b[i / w][i % w] != a[i / w][i % w];\n        int d\
    \ = dirs.find(b[i / w][i % w]), r = i / w, c = i % w;\n        do {\n        \
    \  r += detail::dr[d];\n          c += detail::dc[d];\n          if (r < 0 ||\
    \ c < 0 || r >= h || c >= w) {\n            return 99;\n          }\n        }\
    \ while (b[r][c] == '.');\n      }\n      return k;\n    };\n    int best = 99;\n\
    \    for (int s = 0; s < (1 << int(pts.size() * 2)); ++s) {\n      auto b = a;\n\
    \      for (int j = 0; j < int(pts.size()); ++j) {\n        b[pts[j] / w][pts[j]\
    \ % w] = dirs[(s >> (2 * j)) & 3];\n      }\n      best = std::min(best, cost(b));\n\
    \    }\n    auto p = compass_arrow_retention(a);\n    ck((!p && best == 99) ||\
    \ (p && p->first == best && cost(p->second) == best));\n  }\n}\nvoid split_games()\
    \ {\n  for (int h = 1; h <= 3; ++h) {\n    for (int w = 1; w <= 3; ++w) {\n  \
    \    int n = h * w;\n      for (int forbid = 0; forbid < (1 << n); ++forbid) {\n\
    \        Bits b(h, std::string(w, '.'));\n        for (int i = 0; i < n; ++i)\
    \ {\n          if (forbid >> i & 1) {\n            b[i / w][i % w] = '#';\n  \
    \        }\n        }\n        std::vector<int> memo(1 << n, -1);\n        int\
    \ wins = 0;\n        auto solve = [&](auto &&self, int used) -> int {\n      \
    \    if (memo[used] >= 0) {\n            return memo[used];\n          }\n   \
    \       std::set<int> got;\n          int good = 0;\n          for (int i = 0;\
    \ i < n; ++i) {\n            if (!((used | forbid) >> i & 1)) {\n            \
    \  for (int step = 0; step < 2; ++step) {\n                bool unsafe = false;\n\
    \                int next = used | 1 << i;\n                for (int sign : {-1,\
    \ 1}) {\n                  int r = i / w, c = i % w;\n                  while\
    \ (true) {\n                    if (step) {\n                      r += sign;\n\
    \                    } else {\n                      c += sign;\n            \
    \        }\n                    if (r < 0 || c < 0 || r >= h || c >= w || (used\
    \ >> (r * w + c) & 1)) {\n                      break;\n                    }\n\
    \                    unsafe |= forbid >> (r * w + c) & 1;\n                  \
    \  next |= 1 << (r * w + c);\n                  }\n                }\n       \
    \         if (!unsafe) {\n                  int v = self(self, next);\n      \
    \            got.insert(v);\n                  good += v == 0;\n             \
    \   }\n              }\n            }\n          }\n          int g = 0;\n   \
    \       while (got.count(g)) {\n            ++g;\n          }\n          if (!used)\
    \ {\n            wins = good;\n          }\n          return memo[used] = g;\n\
    \        };\n        int g = solve(solve, 0);\n        auto ans = blocked_line_split_game(b);\n\
    \        ck(ans.grundy == g && ans.winning == wins);\n      }\n    }\n  }\n}\n\
    void routes() {\n  for (int it = 0; it < 2200; ++it) {\n    int h = 1 + rd(7),\
    \ w = 1 + rd(7);\n    Bits a(h, std::string(w, '0'));\n    int count = 0;\n  \
    \  for (auto &r : a) {\n      for (char &x : r) {\n        x += rd(2);\n     \
    \   count += x == '1';\n      }\n    }\n    std::set<std::pair<int, int>> span;\n\
    \    if (a[0][0] == '1') {\n      span.emplace(0, 0);\n    }\n    for (int t =\
    \ 0; t < h * w; ++t) {\n      for (int r = 0; r < h; ++r) {\n        for (int\
    \ c = 0; c < w; ++c) {\n          if (a[r][c] == '1') {\n            for (int\
    \ d = 0; d < 4; ++d) {\n              if (span.count({r + detail::dr[d], c + detail::dc[d]}))\
    \ {\n                span.emplace(r, c);\n              }\n            }\n   \
    \       }\n        }\n      }\n    }\n    auto p = doubled_block_hamilton_tour(a);\n\
    \    ck(bool(p) == (count && int(span.size()) == count));\n    if (p) {\n    \
    \  std::set<std::pair<int, int>> seen;\n      int r = 0, c = 0;\n      for (char\
    \ z : *p) {\n        ck(r >= 0 && c >= 0 && r < 2 * h && c < 2 * w && a[r / 2][c\
    \ / 2] == '1' &&\n           seen.emplace(r, c).second);\n        int d = std::string(\"\
    NESW\").find(z);\n        r += detail::dr[d];\n        c += detail::dc[d];\n \
    \     }\n      ck(int(seen.size()) == 4 * count && r == 0 && c == 0);\n    }\n\
    \  }\n  using Point = std::pair<int, int>;\n  using Occupied = std::set<Point>;\n\
    \  std::map<Occupied, double> states{{{}, 1}};\n  for (int n = 0; n <= 15; ++n)\
    \ {\n    for (int x = -8; x <= 8; ++x) {\n      for (int y = 0; y <= 7; ++y) {\n\
    \        double val = 0;\n        for (const auto &[grid, p] : states) {\n   \
    \       if (grid.count({x, y})) {\n            val += p;\n          }\n      \
    \  }\n        ck(std::abs(layered_diamond_landing(n, x, y) - val) < 1e-12L);\n\
    \      }\n    }\n    std::map<Occupied, double> next;\n    for (auto &[grid, prob]\
    \ : states) {\n      auto drop = [&](auto &&self, int x, int y, double p) -> void\
    \ {\n        if (!y) {\n          auto g = grid;\n          g.emplace(x, y);\n\
    \          next[g] += p;\n          return;\n        }\n        bool left = grid.count({x\
    \ - 1, y - 1}), right = grid.count({x + 1, y - 1});\n        if (left && right)\
    \ {\n          auto g = grid;\n          g.emplace(x, y);\n          next[g] +=\
    \ p;\n        } else if (!left && !right && y >= 2 && !grid.count({x, y - 2}))\
    \ {\n          self(self, x, y - 2, p);\n        } else {\n          if (!left)\
    \ {\n            self(self, x - 1, y - 1, right ? p : p * .5);\n          }\n\
    \          if (!right) {\n            self(self, x + 1, y - 1, left ? p : p *\
    \ .5);\n          }\n        }\n      };\n      drop(drop, 0, 20, prob);\n   \
    \ }\n    states = std::move(next);\n  }\n}\n} // namespace\nint main() {\n  pointwise();\n\
    \  cuts();\n  arrows();\n  split_games();\n  routes();\n  std::cout << checks\
    \ << \" independent grid comparisons\\n\";\n}\n"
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
  path: tests/sequence_grid2_29.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_29.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_29.cpp
- /library/tests/sequence_grid2_29.cpp.html
title: tests/sequence_grid2_29.cpp
---
