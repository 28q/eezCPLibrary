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
    \n#include <iostream>\n#include <cassert>\n#include <random>\n#include <set>\n\
    #include <tuple>\nusing namespace eez::daily::board;\nint c;\nvoid test(bool ok)\
    \ {\n  assert(ok);\n  ++c;\n}\nint main() {\n  std::mt19937 g(411645);\n  for\
    \ (int t = 0; t < 550; ++t) {\n    int h = 1 + g() % 5, w = 1 + g() % 5;\n   \
    \ Matrix a(h, std::vector<int>(w));\n    Bits b(h, std::string(w, '0'));\n   \
    \ for (int i = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n       \
    \ a[i][j] = int(g() % 7) - 3;\n        b[i][j] += g() % 2;\n      }\n    }\n \
    \   auto s = a;\n    zero_line_snapshot(s);\n    for (int i = 0; i < h; ++i) {\n\
    \      for (int j = 0; j < w; ++j) {\n        bool zero = false;\n        for\
    \ (int r = 0; r < h; ++r) {\n          zero |= a[r][j] == 0;\n        }\n    \
    \    for (int p = 0; p < w; ++p) {\n          zero |= a[i][p] == 0;\n        }\n\
    \        test(s[i][j] == (zero ? 0 : a[i][j]));\n      }\n    }\n    int best\
    \ = 0;\n    for (int mask = 0; mask < (1 << (h + w)); ++mask) {\n      int val\
    \ = 0;\n      for (int r = 0; r < h; ++r) {\n        int row = 0;\n        for\
    \ (int j = 0; j < w; ++j) {\n          row = 2 * row + ((b[r][j] - '0') ^ ((mask\
    \ >> r) & 1) ^ ((mask >> (h + j)) & 1));\n        }\n        val += row;\n   \
    \   }\n      best = std::max(best, val);\n    }\n    auto z = binary_row_value_flip_plan(b);\n\
    \    test(z.score64 == std::uint64_t(best));\n    int witness = 0;\n    for (int\
    \ r = 0; r < h; ++r) {\n      for (int j = 0; j < w; ++j) {\n        witness +=\
    \ ((b[r][j] - '0') ^ int(z.rows[r]) ^ int(z.cols[j])) << (w - 1 - j);\n      }\n\
    \    }\n    test(witness == best);\n    int minimum = 999;\n    auto visit = [&](auto\
    \ &&self, int i, int last, int cost) -> void {\n      if (i == h) {\n        minimum\
    \ = std::min(minimum, cost);\n        return;\n      }\n      for (int j = 0;\
    \ j < w; ++j) {\n        if (j != last) {\n          self(self, i + 1, j, cost\
    \ + a[i][j]);\n        }\n      }\n    };\n    visit(visit, 0, -1, 0);\n    auto\
    \ d = distinct_column_descent(a);\n    test(bool(d) == (minimum != 999));\n  \
    \  if (d) {\n      int v = 0;\n      for (int i = 0; i < h; ++i) {\n        test(!i\
    \ || d->columns[i - 1] != d->columns[i]);\n        v += a[i][d->columns[i]];\n\
    \      }\n      test(v == d->value && v == minimum);\n    }\n    Matrix tiles(h,\
    \ std::vector<int>(w));\n    for (auto &r : tiles) {\n      for (int &x : r) {\n\
    \        x = 1 + g() % 6;\n      }\n    }\n    std::vector<std::string> str{\"\
    \", \"EW\", \"NS\", \"WS\", \"ES\", \"WN\", \"EN\"};\n    auto linked = [&](Cell\
    \ u, Cell v) {\n      char dir = u.r < v.r ? 'S' : u.r > v.r ? 'N' : u.c < v.c\
    \ ? 'E' : 'W';\n      char opp = dir == 'S' ? 'N' : dir == 'N' ? 'S' : dir ==\
    \ 'E' ? 'W' : 'E';\n      return std::abs(u.r - v.r) + std::abs(u.c - v.c) ==\
    \ 1 &&\n             str[tiles[u.r][u.c]].find(dir) != std::string::npos &&\n\
    \             str[tiles[v.r][v.c]].find(opp) != std::string::npos;\n    };\n \
    \   int n = h * w;\n    Matrix dst(n, std::vector<int>(n, 999));\n    for (int\
    \ i = 0; i < n; ++i) {\n      dst[i][i] = 0;\n      for (int j = 0; j < n; ++j)\
    \ {\n        if (linked({i / w, i % w}, {j / w, j % w})) {\n          dst[i][j]\
    \ = 1;\n        }\n      }\n    }\n    for (int k = 0; k < n; ++k) {\n      for\
    \ (int i = 0; i < n; ++i) {\n        for (int j = 0; j < n; ++j) {\n         \
    \ dst[i][j] = std::min(dst[i][j], dst[i][k] + dst[k][j]);\n        }\n      }\n\
    \    }\n    int p = g() % n, q = g() % n;\n    auto path = two_port_street_route(tiles,\
    \ {p / w, p % w}, {q / w, q % w});\n    test(bool(path) == (dst[p][q] < 999));\n\
    \    if (path) {\n      test(path->front() == Cell{p / w, p % w} && path->back()\
    \ == Cell{q / w, q % w} &&\n           int(path->size()) == 1 + dst[p][q]);\n\
    \      for (std::size_t j = 1; j < path->size(); ++j) {\n        test(linked((*path)[j\
    \ - 1], (*path)[j]));\n      }\n    }\n  }\n  Bits huge(2, std::string(66, '1'));\n\
    \  test(!binary_row_value_flip_plan(huge).score64);\n  for (int r = 1; r <= 26;\
    \ ++r) {\n    std::uint64_t total = 0, last = 0;\n    for (int i = -r; i <= r;\
    \ ++i) {\n      for (int j = -r; j <= r; ++j) {\n        total += std::abs(i)\
    \ + std::abs(j);\n        if (std::abs(i) < r && std::abs(j) < r) {\n        \
    \  last += std::abs(i) + std::abs(j);\n        }\n      }\n    }\n    for (auto\
    \ n : {last + 1, total, (last + total) / 2 + 1}) {\n      test(apple_garden_boundary(n).perimeter\
    \ == 8u * r);\n    }\n  }\n  test(apple_garden_boundary(0).perimeter == 0);\n\
    \  test(apple_garden_boundary(UINT64_MAX).radius > 0);\n  std::array<std::string,\
    \ 10> moves{\"46\", \"68\", \"79\", \"48\", \"039\", \"\", \"017\", \"26\", \"\
    13\", \"24\"};\n  for (unsigned mod : {1u, 3u, 1000000007u, UINT32_MAX}) {\n \
    \   KnightKeyCounts ref{};\n    for (int i = 0; i < 10; ++i) {\n      ref[i][i]\
    \ = 1 % mod;\n    }\n    for (int n = 1; n <= 55; ++n) {\n      auto z = knight_keypad_word_counts(n,\
    \ mod);\n      test(z == ref);\n      KnightKeyCounts next{};\n      for (int\
    \ i = 0; i < 10; ++i) {\n        for (int j = 0; j < 10; ++j) {\n          for\
    \ (char x : moves[j]) {\n            next[i][x - '0'] = (std::uint64_t(next[i][x\
    \ - '0']) + ref[i][j]) % mod;\n          }\n        }\n      }\n      ref = next;\n\
    \    }\n  }\n  for (int t = 0; t < 1200; ++t) {\n    int k = 1 + g() % 7;\n  \
    \  std::vector<MosaicRect> tiles;\n    std::vector<SquareHost> hosts;\n    int\
    \ xlo = 9, ylo = 9, xhi = -1, yhi = -1;\n    for (int i = 0; i < k; ++i) {\n \
    \     int x = g() % 5, y = g() % 5, X = x + 1 + g() % (6 - x), Y = y + 1 + g()\
    \ % (6 - y);\n      tiles.push_back({x, y, X, Y});\n      hosts.push_back({x,\
    \ y, X, Y});\n      xlo = std::min(xlo, x);\n      ylo = std::min(ylo, y);\n \
    \     xhi = std::max(xhi, X);\n      yhi = std::max(yhi, Y);\n    }\n    auto\
    \ count = [&](int x, int y) {\n      int v = 0;\n      for (auto a : tiles) {\n\
    \        v += a.x0 <= x && x < a.x1 && a.y0 <= y && y < a.y1;\n      }\n     \
    \ return v;\n    };\n    bool perfect = true;\n    for (int x = xlo; x < xhi;\
    \ ++x) {\n      for (int y = ylo; y < yhi; ++y) {\n        perfect &= count(x,\
    \ y) == 1;\n      }\n    }\n    auto a = exact_rectangle_mosaic(tiles);\n    test(a.perfect\
    \ == perfect);\n    for (int x = a.region.x0; x < a.region.x1; ++x) {\n      for\
    \ (int y = a.region.y0; y < a.region.y1; ++y) {\n        test(count(x, y) == a.multiplicity);\n\
    \      }\n    }\n    test(a.perfect == (a.multiplicity == 1));\n    int best =\
    \ 0;\n    for (int x = xlo; x < xhi; ++x) {\n      for (int y = ylo; y < yhi;\
    \ ++y) {\n        for (int len = 1; x + len <= xhi && y + len <= yhi; ++len) {\n\
    \          int cnt = 0;\n          for (auto q : tiles) {\n            cnt +=\
    \ q.x0 <= x && q.y0 <= y && q.x1 >= x + len && q.y1 >= y + len;\n          }\n\
    \          if (cnt >= 2) {\n            best = std::max(best, len);\n        \
    \  }\n        }\n      }\n    }\n    auto z = pair_intersection_inscribed_square(hosts);\n\
    \    test((z ? z->side : 0) == best);\n    if (z) {\n      for (auto i : {z->first,\
    \ z->second}) {\n        auto v = hosts[i];\n        test(v.x0 <= z->x && v.y0\
    \ <= z->y && v.x1 >= z->x + z->side && v.y1 >= z->y + z->side);\n      }\n   \
    \   test(z->first != z->second);\n    }\n    std::vector<Cell> p;\n    std::vector<int>\
    \ labels;\n    for (int i = 0; i < k; ++i) {\n      p.push_back({int(g() % 7)\
    \ - 3, int(g() % 7) - 3});\n      labels.push_back(g() % 4);\n    }\n    int bad\
    \ = -1;\n    std::vector<int> ids;\n    for (int rad = 0; rad <= 4; ++rad) {\n\
    \      std::set<int> seen;\n      std::vector<int> cand;\n      bool ok = true;\n\
    \      for (int i = 0; i < k; ++i) {\n        if (std::abs(p[i].r) <= rad && std::abs(p[i].c)\
    \ <= rad) {\n          ok &= seen.insert(labels[i]).second;\n          cand.push_back(i);\n\
    \        }\n      }\n      if (ok) {\n        ids = cand;\n      } else {\n  \
    \      bad = rad;\n        break;\n      }\n    }\n    auto v = unique_label_square_radius(p,\
    \ labels);\n    test(v.possible == (bad != 0) && v.ids == ids && v.first_bad.value_or(-1)\
    \ == bad);\n    std::vector<int> lens(k);\n    for (int &d : lens) {\n      d\
    \ = g() % 9;\n    }\n    std::vector<Cell> x;\n    for (int i = 0; i < k; ++i)\
    \ {\n      for (int j = 0; j < lens[i]; ++j) {\n        x.push_back({i, j});\n\
    \      }\n    }\n    std::sort(x.begin(), x.end(), [](Cell a, Cell b) {\n    \
    \  return std::pair{a.r + a.c, -a.r} < std::pair{b.r + b.c, -b.r};\n    });\n\
    \    test(x == ragged_diagonal_visit(lens));\n  }\n  std::cout << c << \" independent\
    \ grid comparisons\\n\";\n}\n"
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
  path: tests/sequence_grid2_41.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_41.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_41.cpp
- /library/tests/sequence_grid2_41.cpp.html
title: tests/sequence_grid2_41.cpp
---
