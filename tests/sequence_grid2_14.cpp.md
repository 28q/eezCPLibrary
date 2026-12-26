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
    \n#include <iostream>\n#include <numeric>\n#include <random>\n#include <set>\n\
    using namespace eez::daily::board;\nnamespace {\nint checks = 0;\nvoid ck(bool\
    \ x) {\n  ++checks;\n  if (!x) {\n    throw std::runtime_error(\"check \" + std::to_string(checks));\n\
    \  }\n}\nstd::mt19937 gen(142243);\nint rnd(int n) { return gen() % n; }\nconstexpr\
    \ int dy[] = {-1, 0, 1, 0}, dx[] = {0, 1, 0, -1};\nbool spell(Bits g, std::string\
    \ word) {\n  int h = g.size(), w = g[0].size();\n  auto dfs = [&](auto &&self,\
    \ int r, int c, std::size_t i) -> bool {\n    if (r < 0 || c < 0 || r >= h ||\
    \ c >= w || g[r][c] != word[i]) {\n      return false;\n    }\n    if (i + 1 ==\
    \ word.size()) {\n      return true;\n    }\n    g[r][c] = '!';\n    bool found\
    \ = false;\n    for (int d = 0; d < 4; ++d) {\n      if (self(self, r + dy[d],\
    \ c + dx[d], i + 1)) {\n        found = true;\n        break;\n      }\n    }\n\
    \    g[r][c] = word[i];\n    return found;\n  };\n  for (int r = 0; r < h; ++r)\
    \ {\n    for (int c = 0; c < w; ++c) {\n      if (dfs(dfs, r, c, 0)) {\n     \
    \   return true;\n      }\n    }\n  }\n  return false;\n}\nint all_paths(const\
    \ Bits &g, Cell s, Cell t) {\n  int h = g.size(), w = g[0].size(), start = s.r\
    \ * w + s.c, end = t.r * w + t.c;\n  std::vector<int> mid;\n  for (int i = 0;\
    \ i < h * w; ++i) {\n    if (g[i / w][i % w] == '.' && i != start && i != end)\
    \ {\n      mid.push_back(i);\n    }\n  }\n  if (start == end) {\n    return mid.empty();\n\
    \  }\n  int count = 0;\n  do {\n    int at = start;\n    bool ok = true;\n   \
    \ for (int v : mid) {\n      if (std::abs(at / w - v / w) + std::abs(at % w -\
    \ v % w) != 1) {\n        ok = false;\n        break;\n      }\n      at = v;\n\
    \    }\n    if (ok && std::abs(at / w - end / w) + std::abs(at % w - end % w)\
    \ == 1) {\n      ++count;\n    }\n  } while (std::next_permutation(mid.begin(),\
    \ mid.end()));\n  return count;\n}\nint flood(const Matrix &a, int s, int k) {\n\
    \  int h = a.size(), w = a[0].size();\n  if (a[s / w][s % w] >= k) {\n    return\
    \ 0;\n  }\n  std::set<int> seen{s};\n  for (;;) {\n    auto prev = seen;\n   \
    \ for (int p : prev) {\n      for (int d = 0; d < 4; ++d) {\n        int r = p\
    \ / w + dy[d], c = p % w + dx[d];\n        if (r >= 0 && c >= 0 && r < h && c\
    \ < w && a[r][c] < k) {\n          seen.insert(r * w + c);\n        }\n      }\n\
    \    }\n    if (prev == seen) {\n      return seen.size();\n    }\n  }\n}\nint\
    \ digit_plan(const Matrix &a) {\n  int h = a.size(), w = a[0].size(), best = h\
    \ * w;\n  auto dfs = [&](auto &&self, int c, int prev, int cost) -> void {\n \
    \   if (c == w) {\n      best = std::min(best, cost);\n      return;\n    }\n\
    \    for (int d = 0; d < 10; ++d) {\n      if (d == prev) {\n        continue;\n\
    \      }\n      int misses = 0;\n      for (auto row : a) {\n        misses +=\
    \ row[c] != d;\n      }\n      self(self, c + 1, d, cost + misses);\n    }\n \
    \ };\n  dfs(dfs, 0, -1, 0);\n  return best;\n}\nstd::optional<long long> prod(const\
    \ Matrix &a) {\n  int h = a.size(), w = a[0].size();\n  std::string paths(h -\
    \ 1, 'D');\n  paths += std::string(w - 1, 'R');\n  std::optional<long long> b;\n\
    \  do {\n    int r = 0, c = 0;\n    long long p = a[0][0];\n    for (char x :\
    \ paths) {\n      r += x == 'D';\n      c += x == 'R';\n      p *= a[r][c];\n\
    \    }\n    if (p >= 0 && (!b || p > *b)) {\n      b = p;\n    }\n  } while (std::next_permutation(paths.begin(),\
    \ paths.end()));\n  return b;\n}\nlong long fruit(const Matrix &a) {\n  int n\
    \ = a.size();\n  std::vector<std::set<int>> aa, bb;\n  for (int rot : {0, 1})\
    \ {\n    auto &plans = rot ? bb : aa;\n    std::set<int> cells;\n    auto visit\
    \ = [&](auto &&self, int t, int y) -> void {\n      if (y < 0 || y >= n) {\n \
    \       return;\n      }\n      int id = rot ? y * n + t : t * n + y;\n      cells.insert(id);\n\
    \      if (t == n - 1) {\n        if (y == n - 1) {\n          plans.push_back(cells);\n\
    \        }\n      } else {\n        for (int d = -1; d <= 1; ++d) {\n        \
    \  self(self, t + 1, y + d);\n        }\n      }\n      cells.erase(id);\n   \
    \ };\n    visit(visit, 0, n - 1);\n  }\n  long long best = 0;\n  for (auto A :\
    \ aa) {\n    for (auto const &B : bb) {\n      auto s = A;\n      s.insert(B.begin(),\
    \ B.end());\n      for (int i = 0; i < n; ++i) {\n        s.insert(i * n + i);\n\
    \      }\n      long long sum = 0;\n      for (int p : s) {\n        sum += a[p\
    \ / n][p % n];\n      }\n      best = std::max(sum, best);\n    }\n  }\n  return\
    \ best;\n}\nint vshape(const Matrix &a) {\n  int h = a.size(), w = a[0].size(),\
    \ best = 0;\n  constexpr int r[] = {1, 1, -1, -1}, c[] = {1, -1, -1, 1};\n  auto\
    \ test = [&](int y, int x) { return y >= 0 && x >= 0 && y < h && x < w; };\n \
    \ for (int y = 0; y < h; ++y) {\n    for (int x = 0; x < w; ++x) {\n      if (a[y][x]\
    \ != 1) {\n        continue;\n      }\n      for (int d = 0; d < 4; ++d) {\n \
    \       for (int turns = 0; turns <= std::min(h, w); ++turns) {\n          int\
    \ length = 1, yy = y, xx = x;\n          for (int j = 0;; ++j) {\n           \
    \ int e = j < turns ? d : (d + 1) % 4;\n            yy += r[e];\n            xx\
    \ += c[e];\n            if (!test(yy, xx) || a[yy][xx] != (j % 2 ? 0 : 2)) {\n\
    \              break;\n            }\n            ++length;\n          }\n   \
    \       best = std::max(best, length);\n        }\n      }\n    }\n  }\n  return\
    \ best;\n}\nbool discount_ok(const Matrix &a, DiscountCut p) {\n  int h = a.size(),\
    \ w = a[0].size(), D = p.horizontal ? h : w;\n  int at = p.boundary;\n  if (at\
    \ < 1 || at >= D) {\n    return false;\n  }\n  std::array<std::set<int>, 2> pts;\n\
    \  std::array<long long, 2> sums{};\n  for (int r = 0; r < h; ++r) {\n    for\
    \ (int c = 0; c < w; ++c) {\n      if (p.discount == Cell{r, c}) {\n        continue;\n\
    \      }\n      bool z = (p.horizontal ? r : c) >= at;\n      pts[z].insert(r\
    \ * w + c);\n      sums[z] += a[r][c];\n    }\n  }\n  if (sums[0] != sums[1] ||\
    \ pts[0].empty() || pts[1].empty()) {\n    return false;\n  }\n  for (auto const\
    \ &s : pts) {\n    std::vector<int> q{*s.begin()};\n    std::set<int> seen{q[0]};\n\
    \    for (std::size_t i = 0; i < q.size(); ++i) {\n      int p = q[i];\n     \
    \ for (auto j : s) {\n        if (std::abs(j / w - p / w) + std::abs(j % w - p\
    \ % w) == 1 && seen.insert(j).second) {\n          q.push_back(j);\n        }\n\
    \      }\n    }\n    if (seen.size() != s.size()) {\n      return false;\n   \
    \ }\n  }\n  return true;\n}\nint litter(const Bits &g, int cap) {\n  int h = g.size(),\
    \ w = g[0].size(), s = 0, full = 0;\n  for (int i = 0; i < h * w; ++i) {\n   \
    \ if (g[i / w][i % w] == 'L') {\n      full |= 1 << i;\n    }\n    if (g[i / w][i\
    \ % w] == 'S') {\n      s = i;\n    }\n  }\n  using State = std::tuple<int, int,\
    \ int>;\n  std::set<State> layer{{s, 0, cap}}, seen = layer;\n  for (int t = 0;\
    \ !layer.empty(); ++t) {\n    std::set<State> next;\n    for (auto [v, m, e] :\
    \ layer) {\n      if (m == full) {\n        return t;\n      }\n      if (!e)\
    \ {\n        continue;\n      }\n      for (int d = 0; d < 4; ++d) {\n       \
    \ int r = v / w + dy[d], c = v % w + dx[d];\n        if (r < 0 || c < 0 || r >=\
    \ h || c >= w || g[r][c] == 'X') {\n          continue;\n        }\n        int\
    \ u = r * w + c;\n        State x{u, m | (full & (1 << u)), g[r][c] == 'R' ? cap\
    \ : e - 1};\n        if (seen.insert(x).second) {\n          next.insert(x);\n\
    \        }\n      }\n    }\n    layer.swap(next);\n  }\n  return -1;\n}\n} //\
    \ namespace\nint main() {\n  for (int z = 0; z < 350; ++z) {\n    int h = 1 +\
    \ rnd(3), w = 1 + rnd(3);\n    Bits g(h, std::string(w, 'a'));\n    for (auto\
    \ &row : g) {\n      for (auto &x : row) {\n        x += rnd(3);\n      }\n  \
    \  }\n    std::vector<std::string> words, expected;\n    std::set<std::string>\
    \ seen;\n    for (int k = 0; k < 12; ++k) {\n      std::string s(1 + rnd(5), 'a');\n\
    \      for (auto &x : s) {\n        x += rnd(3);\n      }\n      words.push_back(s);\n\
    \      if (seen.insert(s).second && spell(g, s)) {\n        expected.push_back(s);\n\
    \      }\n    }\n    ck(expected == board_dictionary_words(g, words));\n  }\n\
    \  for (int m = 0; m < 64; ++m) {\n    Bits g(2, std::string(3, '.'));\n    for\
    \ (int i = 0; i < 6; ++i) {\n      if (m >> i & 1) {\n        g[i / 3][i % 3]\
    \ = '#';\n      }\n    }\n    for (int i = 0; i < 6; ++i) {\n      for (int j\
    \ = 0; j < 6; ++j) {\n        if (g[i / 3][i % 3] == '.' && g[j / 3][j % 3] ==\
    \ '.') {\n          Cell s{i / 3, i % 3}, e{j / 3, j % 3};\n          ck(visit_every_floor_path(g,\
    \ s, e) == static_cast<unsigned>(all_paths(g, s, e)));\n        }\n      }\n \
    \   }\n  }\n  for (int t = 0; t < 550; ++t) {\n    int h = 1 + rnd(4), w = 1 +\
    \ rnd(4), s = rnd(h * w);\n    Matrix a(h, std::vector<std::int32_t>(w));\n  \
    \  for (auto &row : a) {\n      for (auto &x : row) {\n        x = rnd(9) - 4;\n\
    \      }\n    }\n    ThresholdFloodProfile p(a, {s / w, s % w});\n    for (int\
    \ x = -5; x <= 6; ++x) {\n      ck(p.count_below(x) == flood(a, s, x));\n    }\n\
    \    ck(max_signed_path_product(a) == prod(a));\n    for (auto &row : a) {\n \
    \     for (auto &x : row) {\n        x = rnd(4);\n      }\n    }\n    if (t <\
    \ 120) {\n      auto d = distinct_neighbor_digit_columns(a);\n      ck(d.changes\
    \ == digit_plan(a));\n      int misses = 0;\n      for (int c = 0; c < w; ++c)\
    \ {\n        if (c) {\n          ck(d.digits[c] != d.digits[c - 1]);\n       \
    \ }\n        for (int r = 0; r < h; ++r) {\n          misses += d.digits[c] !=\
    \ a[r][c];\n        }\n      }\n      ck(misses == d.changes);\n    }\n    for\
    \ (auto &row : a) {\n      for (auto &x : row) {\n        x = rnd(3);\n      }\n\
    \    }\n    ck(clockwise_v_pattern(a) == vshape(a));\n    for (auto &row : a)\
    \ {\n      for (auto &x : row) {\n        x = 1 + rnd(8);\n      }\n    }\n  \
    \  bool possible = false;\n    for (bool hor : {true, false}) {\n      for (int\
    \ c = 1; c < (hor ? h : w); ++c) {\n        for (int i = -1; i < h * w; ++i) {\n\
    \          DiscountCut cut{hor, c, {}};\n          if (i >= 0) {\n           \
    \ cut.discount = Cell{i / w, i % w};\n          }\n          possible |= discount_ok(a,\
    \ cut);\n        }\n      }\n    }\n    auto plan = balanced_cut_with_discount(a);\n\
    \    ck(possible == plan.has_value());\n    if (plan) {\n      ck(discount_ok(a,\
    \ *plan));\n    }\n    for (auto &row : a) {\n      for (auto &x : row) {\n  \
    \      x = rnd(20) - 10;\n      }\n    }\n    std::set<long long, std::greater<long\
    \ long>> sums;\n    for (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w;\
    \ ++c) {\n        for (int k = 0; k <= std::min({r, c, h - 1 - r, w - 1 - c});\
    \ ++k) {\n          long long sum = 0;\n          for (int i = 0; i < h; ++i)\
    \ {\n            for (int j = 0; j < w; ++j) {\n              if (std::abs(i -\
    \ r) + std::abs(j - c) == k) {\n                sum += a[i][j];\n            \
    \  }\n            }\n          }\n          sums.insert(sum);\n        }\n   \
    \   }\n    }\n    std::vector<std::int64_t> want;\n    for (auto x : sums) {\n\
    \      if (want.size() < 3) {\n        want.push_back(x);\n      }\n    }\n  \
    \  ck(want == top_rhombus_borders(a));\n  }\n  for (int t = 0; t < 270; ++t) {\n\
    \    int n = 1 + rnd(5);\n    Matrix a(n, std::vector<std::int32_t>(n));\n   \
    \ for (auto &row : a) {\n      for (auto &x : row) {\n        x = rnd(12);\n \
    \     }\n    }\n    ck(three_corner_fruit_tour(a) == fruit(a));\n  }\n  for (int\
    \ t = 0; t < 550; ++t) {\n    int h = 1 + rnd(3), w = 1 + rnd(3), c = rnd(5),\
    \ s = rnd(h * w);\n    Bits g(h, std::string(w, '.'));\n    for (auto &row : g)\
    \ {\n      for (auto &x : row) {\n        x = std::string(\"..XRL\")[rnd(5)];\n\
    \      }\n    }\n    g[s / w][s % w] = 'S';\n    ck(recharge_litter_tour(g, c).value_or(-1)\
    \ == litter(g, c));\n  }\n  std::cout << checks << \" checks\\n\";\n}\n"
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
  path: tests/sequence_grid2_14.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_14.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_14.cpp
- /library/tests/sequence_grid2_14.cpp.html
title: tests/sequence_grid2_14.cpp
---
