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
    #include <numeric>\n#include <random>\n#include <set>\nusing namespace eez::daily::board;\n\
    namespace {\nint checks = 0;\nvoid ck(bool b) {\n  ++checks;\n  if (!b) {\n  \
    \  throw std::logic_error(\"case \" + std::to_string(checks));\n  }\n}\nstd::mt19937\
    \ gen(233108);\nint rnd(int n) { return gen() % n; }\nint balance(const Matrix\
    \ &a, const Matrix &b) {\n  int h = a.size(), w = a[0].size(), ans = 1 << 27;\n\
    \  std::vector<int> v;\n  auto f = [&](auto &&self, int i, int j) -> void {\n\
    \    v.push_back(a[i][j] - b[i][j]);\n    if (i == h - 1 && j == w - 1) {\n  \
    \    for (unsigned mask = 0; mask < (1u << v.size()); ++mask) {\n        int z\
    \ = 0;\n        for (unsigned k = 0; k < v.size(); ++k) {\n          z += (mask\
    \ >> k & 1) ? v[k] : -v[k];\n        }\n        ans = std::min(ans, std::abs(z));\n\
    \      }\n    } else {\n      if (i + 1 < h) {\n        self(self, i + 1, j);\n\
    \      }\n      if (j + 1 < w) {\n        self(self, i, j + 1);\n      }\n   \
    \ }\n    v.pop_back();\n  };\n  f(f, 0, 0);\n  return ans;\n}\nint wages(const\
    \ Matrix &p, const Matrix &right, const Matrix &down) {\n  int h = p.size(), w\
    \ = p[0].size(), budget = 10 * (h + w);\n  using T = std::tuple<int, int, int>;\n\
    \  std::set<T> cur{{0, 0, 0}}, seen = cur;\n  for (int t = 0;; ++t) {\n    std::set<T>\
    \ next;\n    for (auto [r, c, m] : cur) {\n      if (r == h - 1 && c == w - 1)\
    \ {\n        return t;\n      }\n      auto push = [&](T z) {\n        if (seen.insert(z).second)\
    \ {\n          next.insert(z);\n        }\n      };\n      if (m < budget) {\n\
    \        push(T{r, c, std::min(budget, m + p[r][c])});\n      }\n      if (r +\
    \ 1 < h && m >= down[r][c]) {\n        push(T{r + 1, c, m - down[r][c]});\n  \
    \    }\n      if (c + 1 < w && m >= right[r][c]) {\n        push(T{r, c + 1, m\
    \ - right[r][c]});\n      }\n    }\n    if (next.empty()) {\n      throw std::logic_error(\"\
    oracle\");\n    }\n    cur.swap(next);\n  }\n}\nint lamp(const Bits &b, int mod)\
    \ {\n  int h = b.size(), w = b[0].size();\n  std::vector<int> free;\n  for (int\
    \ i = 0; i < h * w; ++i) {\n    if (b[i / w][i % w] == '0') {\n      free.push_back(i);\n\
    \    }\n  }\n  unsigned S = free.size();\n  int sum = 0;\n  for (unsigned mask\
    \ = 0; mask < 1u << S; ++mask) {\n    std::set<int> lit;\n    for (unsigned j\
    \ = 0; j < S; ++j) {\n      if (mask >> j & 1) {\n        int x = free[j] / w,\
    \ y = free[j] % w;\n        for (int d = 0; d < 4; ++d) {\n          int r = x,\
    \ c = y;\n          while (r >= 0 && r < h && c >= 0 && c < w && b[r][c] == '0')\
    \ {\n            lit.insert(r * w + c);\n            r += (d == 0) - (d == 2);\n\
    \            c += (d == 1) - (d == 3);\n          }\n        }\n      }\n    }\n\
    \    sum = (sum + lit.size()) % mod;\n  }\n  return sum;\n}\nint assign(const\
    \ std::vector<std::array<int, 4>> &rect) {\n  auto f = [&](auto &&self, int at,\
    \ int usedrows, int usedcols) -> int {\n    if (at == int(rect.size())) {\n  \
    \    return 0;\n    }\n    auto [t, l, b, r] = rect[at];\n    int best = self(self,\
    \ at + 1, usedrows, usedcols);\n    for (int y = t; y < b; ++y) {\n      for (int\
    \ x = l; x < r; ++x) {\n        if (!(usedrows >> y & 1) && !(usedcols >> x &\
    \ 1)) {\n          best = std::max(best, 1 + self(self, at + 1, usedrows | (1\
    \ << y), usedcols | (1 << x)));\n        }\n      }\n    }\n    return best;\n\
    \  };\n  return f(f, 0, 0, 0);\n}\nint zebra(const Bits &b) {\n  int h = b.size(),\
    \ w = b[0].size(), k = 0;\n  std::vector<int> u;\n  for (int i = 0; i < h * w;\
    \ ++i) {\n    if (b[i / w][i % w] == '?') {\n      u.push_back(i);\n    }\n  }\n\
    \  auto a = b;\n  for (unsigned z = 0; z < (1u << u.size()); ++z) {\n    for (unsigned\
    \ j = 0; j < u.size(); ++j) {\n      a[u[j] / w][u[j] % w] = (z >> j & 1) ? 'W'\
    \ : 'B';\n    }\n    int sc = 0;\n    for (int i = 0; i < h; ++i) {\n      for\
    \ (int j = 0; j < w; ++j) {\n        if (j) {\n          sc += a[i][j - 1] !=\
    \ a[i][j];\n        }\n        if (i) {\n          sc += a[i - 1][j] != a[i][j];\n\
    \        }\n      }\n    }\n    k = std::max(k, sc);\n  }\n  return k;\n}\n} //\
    \ namespace\nint main() {\n  for (int it = 0; it < 720; ++it) {\n    int h = 1\
    \ + rnd(4), w = 1 + rnd(4);\n    Matrix a(h, std::vector<std::int32_t>(w)), b\
    \ = a;\n    for (auto &row : a) {\n      for (auto &v : row) {\n        v = rnd(220)\
    \ - 110;\n      }\n    }\n    for (auto &row : b) {\n      for (auto &v : row)\
    \ {\n        v = rnd(256) - 128;\n      }\n    }\n    ck(signed_difference_monotone_path(a,\
    \ b) == balance(a, b));\n  }\n  for (int it = 0; it < 560; ++it) {\n    int h\
    \ = 1 + rnd(5), w = 1 + rnd(5);\n    Matrix a(h, std::vector<std::int32_t>(w));\n\
    \    for (auto &row : a) {\n      for (auto &x : row) {\n        x = rnd(18);\n\
    \      }\n    }\n    std::int64_t best = 0;\n    for (int r = 0; r < h; ++r) {\n\
    \      for (int c = 0; c < w; ++c) {\n        for (int b = r; b < h; ++b) {\n\
    \          for (int e = c; e < w; ++e) {\n            int low = 999, sum = 0;\n\
    \            for (int i = r; i <= b; ++i) {\n              for (int j = c; j <=\
    \ e; ++j) {\n                low = std::min(low, a[i][j]);\n                sum\
    \ += a[i][j];\n              }\n            }\n            best = std::max(best,\
    \ std::int64_t(low) * sum);\n          }\n        }\n      }\n    }\n    ck(rectangle_minimum_sum_product(a)\
    \ == best);\n  }\n  for (int it = 0; it < 480; ++it) {\n    int h = 1 + rnd(4),\
    \ w = 1 + rnd(4);\n    Matrix p(h, std::vector<std::int32_t>(w)), r(h, std::vector<std::int32_t>(w\
    \ - 1)),\n        d(h - 1, std::vector<std::int32_t>(w));\n    for (auto &row\
    \ : p) {\n      for (auto &x : row) {\n        x = 1 + rnd(9);\n      }\n    }\n\
    \    for (auto *a : {&r, &d}) {\n      for (auto &row : *a) {\n        for (auto\
    \ &x : row) {\n          x = rnd(9);\n        }\n      }\n    }\n    ck(monotone_wage_journey(p,\
    \ r, d) == wages(p, r, d));\n  }\n  for (int it = 0; it < 200; ++it) {\n    int\
    \ h = 1 + rnd(6), w = 1 + rnd(6), n = h * w, k = 1 + rnd(n + 2);\n    std::vector<int>\
    \ perm(n);\n    std::iota(perm.begin(), perm.end(), 0);\n    std::shuffle(perm.begin(),\
    \ perm.end(), gen);\n    Matrix a(h, std::vector<std::int32_t>(w));\n    for (int\
    \ i = 0; i < n; ++i) {\n      a[perm[i] / w][perm[i] % w] = i + 1;\n    }\n  \
    \  StrideLabelGridDistance s(a, k);\n    for (int l = 0; l < n; ++l) {\n     \
    \ int z = 0;\n      for (int r = l; r < n; r += k) {\n        if (r > l) {\n \
    \         z += std::abs(perm[r] / w - perm[r - k] / w) + std::abs(perm[r] % w\
    \ - perm[r - k] % w);\n        }\n        ck(s.distance(l + 1, r + 1) == z);\n\
    \      }\n    }\n  }\n  for (int it = 0; it < 350; ++it) {\n    int h = 1 + rnd(4),\
    \ w = 1 + rnd(5);\n    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto\
    \ &row : a) {\n      for (int &x : row) {\n        x = rnd(22) - 12;\n      }\n\
    \    }\n    AreaCappedRectangleLedger s(a);\n    for (int k = 0; k <= h * w +\
    \ 1; ++k) {\n      int best = -99999;\n      for (int y = 0; y < h; ++y) {\n \
    \       for (int x = 0; x < w; ++x) {\n          for (int u = y; u < h; ++u) {\n\
    \            for (int v = x; v < w; ++v) {\n              if ((u - y + 1) * (v\
    \ - x + 1) <= k) {\n                int z = 0;\n                for (int r = y;\
    \ r <= u; ++r) {\n                  for (int c = x; c <= v; ++c) {\n         \
    \           z += a[r][c];\n                  }\n                }\n          \
    \      best = std::max(best, z);\n              }\n            }\n          }\n\
    \        }\n      }\n      ck(s.best(k).value_or(-99999) == best);\n    }\n  }\n\
    \  for (int it = 0; it < 1100; ++it) {\n    int h = 1 + rnd(5), w = 1 + rnd(5),\
    \ p = 1 + rnd(4), q = 1 + rnd(4);\n    Bits a(h, std::string(w, 0)), b(p, std::string(q,\
    \ 0));\n    for (auto *g : {&a, &b}) {\n      for (auto &row : *g) {\n       \
    \ for (char &c : row) {\n          c = char(rnd(3) * 102);\n        }\n      }\n\
    \    }\n    std::vector<Cell> hits;\n    for (int i = 0; i + p <= h; ++i) {\n\
    \      for (int j = 0; j + q <= w; ++j) {\n        bool yes = true;\n        for\
    \ (int r = 0; r < p; ++r) {\n          yes &= a[i + r].substr(j, q) == b[r];\n\
    \        }\n        if (yes) {\n          hits.push_back({i, j});\n        }\n\
    \      }\n    }\n    ck(exact_subboard_occurrences(a, b) == hits);\n  }\n  for\
    \ (int mask = 0; mask < 512; ++mask) {\n    Bits a(3, std::string(3, '0'));\n\
    \    for (int i = 0; i < 9; ++i) {\n      a[i / 3][i % 3] += (mask >> i) & 1;\n\
    \    }\n    int mod = 1 + rnd(998);\n    ck(all_lamp_subset_illumination(a, mod)\
    \ == unsigned(lamp(a, mod)));\n  }\n  for (int it = 0; it < 600; ++it) {\n   \
    \ int h = 1 + rnd(4), w = 1 + rnd(4), n = rnd(7);\n    std::vector<std::array<int,\
    \ 4>> rect;\n    for (int j = 0; j < n; ++j) {\n      int a = rnd(h + 1), b =\
    \ rnd(h + 1), c = rnd(w + 1), d = rnd(w + 1);\n      rect.push_back({std::min(a,\
    \ b), std::min(c, d), std::max(a, b), std::max(c, d)});\n    }\n    auto a = rectangle_token_assignments(h,\
    \ w, rect);\n    std::set<int> rows, cols;\n    for (int i = 0; i < n; ++i) {\n\
    \      if (a[i]) {\n        auto [r, c] = *a[i];\n        auto [t, l, b, d] =\
    \ rect[i];\n        ck(t <= r && r < b && l <= c && c < d && rows.insert(r).second\
    \ && cols.insert(c).second);\n      }\n    }\n    ck(int(rows.size()) == assign(rect));\n\
    \  }\n  for (int it = 0; it < 600; ++it) {\n    int h = 1 + rnd(3), w = 1 + rnd(4);\n\
    \    Bits a(h, std::string(w, '?'));\n    for (auto &row : a) {\n      for (auto\
    \ &c : row) {\n        c = \"?BW\"[rnd(3)];\n      }\n    }\n    auto [b, g] =\
    \ maximum_zebra_neighbors(a);\n    ck(b == zebra(a) && b == zebra(g));\n    for\
    \ (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c) {\n        ck(g[r][c]\
    \ != '?' && (a[r][c] == '?' || g[r][c] == a[r][c]));\n      }\n    }\n  }\n  for\
    \ (int it = 0; it < 700; ++it) {\n    int h = 1 + rnd(6), w = 1 + rnd(6), unit\
    \ = rnd(8);\n    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto &row\
    \ : a) {\n      for (int &v : row) {\n        v = rnd(50) - 25;\n      }\n   \
    \ }\n    auto cost = [&](int i, int j) {\n      return a[i / w][i % w] + a[j /\
    \ w][j % w] +\n             unit * (std::abs(i / w - j / w) + std::abs(i % w -\
    \ j % w));\n    };\n    auto p = manhattan_station_pair(a, unit);\n    if (h *\
    \ w < 2) {\n      ck(!p);\n      continue;\n    }\n    int ans = 999;\n    for\
    \ (int i = 0; i < h * w; ++i) {\n      for (int j = 0; j < i; ++j) {\n       \
    \ ans = std::min(ans, cost(i, j));\n      }\n    }\n    ck(p && p->cost == ans\
    \ && p->first != p->second &&\n       cost(p->first.r * w + p->first.c, p->second.r\
    \ * w + p->second.c) == ans);\n  }\n  std::cout << checks << \" independent checks\\\
    n\";\n}\n"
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
  path: tests/sequence_grid2_19.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_19.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_19.cpp
- /library/tests/sequence_grid2_19.cpp.html
title: tests/sequence_grid2_19.cpp
---
