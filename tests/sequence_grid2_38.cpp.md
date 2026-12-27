---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DistinctBlackRectangleOutcomes.hpp
    title: "\u4E00\u56DE\u306E\u9ED2\u9577\u65B9\u5F62\u5857\u308A\u3067\u3067\u304D\
      \u308B\u7570\u306A\u308B\u76E4\u9762\u6570\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualScorePathCompletion.hpp
    title: "\u3069\u306E\u53F3\u4E0B\u5358\u8ABF\u7D4C\u8DEF\u3067\u3082\u5408\u8A08\
      \u304C\u7B49\u3057\u304F\u306A\u308B\u6570\u5B57\u76E4\u3092\u88DC\u5B8C\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/ForwardKnightArrangements.hpp
    title: "\u4E8C\u7A2E\u985E\u306E\u524D\u9032\u30CA\u30A4\u30C8\u8DF3\u8E8D\u3060\
      \u3051\u3067\u5230\u9054\u3059\u308B\u7D4C\u8DEF\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LineFlipUniformRectangle.hpp
    title: "\u884C\u30FB\u5217\u3092\u53CD\u8EE2\u3057\u3066\u5358\u8272\u306B\u3067\
      \u304D\u308B\u6700\u5927\u9577\u65B9\u5F62\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NonemptyLineProjection.hpp
    title: "\u7A7A\u884C\u30FB\u7A7A\u5217\u3092\u6D88\u3057\u3066\u5143\u5EA7\u6A19\
      \u3068\u306E\u5BFE\u5FDC\u3092\u8FD4\u3059"
  - icon: ':warning:'
    path: daily/algorithm/PointQuotaBoundingRectangle.hpp
    title: "K\u70B9\u4EE5\u4E0A\u3092\u542B\u3080\u8EF8\u5E73\u884C\u9577\u65B9\u5F62\
      \u306E\u6700\u5C0F\u9762\u7A4D\u3068\u4F4D\u7F6E\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/QuadrantHalfTurnStream.hpp
    title: "\u7E26\u6A2A\u306E\u5207\u308C\u76EE\u3067\u56DB\u5206\u3057\u305F\u5404\
      \u9818\u57DF\u306E\u534A\u56DE\u8EE2\u3092\u4E00\u62EC\u9069\u7528\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RookPawnSeparationCapacity.hpp
    title: "\u4E92\u3044\u3092\u653B\u6483\u3057\u306A\u3044\u30EB\u30FC\u30AF\u3068\
      \u4E0A\u5411\u304D\u6B69\u5175\u306E\u914D\u7F6E\u5BB9\u91CF\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/ScaledDiskLatticeCount.hpp
    title: "\u56FA\u5B9A\u5C0F\u6570\u3067\u4E0E\u3048\u305F\u5186\u76E4\u5185\u306E\
      \u6574\u6570\u683C\u5B50\u70B9\u3092\u4E38\u3081\u305A\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WildcardMonotoneTrailUnion.hpp
    title: "\u65B9\u5411\u30EF\u30A4\u30EB\u30C9\u30AB\u30FC\u30C9\u306E\u5168\u5358\
      \u8ABF\u7D4C\u8DEF\u304C\u8986\u3046\u9818\u57DF\u3092\u5C64\u5225\u306B\u6C42\
      \u3081\u308B"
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
    \ daily/algorithm/PointQuotaBoundingRectangle.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/PointQuotaBoundingRectangle.hpp\"\n#include\
    \ \"../daily/algorithm/NonemptyLineProjection.hpp\"\n#include \"../daily/algorithm/ScaledDiskLatticeCount.hpp\"\
    \n#include \"../daily/algorithm/LineFlipUniformRectangle.hpp\"\n#include \"../daily/algorithm/QuadrantHalfTurnStream.hpp\"\
    \n#include \"../daily/algorithm/RookPawnSeparationCapacity.hpp\"\n#include \"\
    ../daily/algorithm/WildcardMonotoneTrailUnion.hpp\"\n#include \"../daily/algorithm/EqualScorePathCompletion.hpp\"\
    \n#include \"../daily/algorithm/DistinctBlackRectangleOutcomes.hpp\"\n#include\
    \ \"../daily/algorithm/ForwardKnightArrangements.hpp\"\n#include <cassert>\n#include\
    \ <cmath>\n#include <iostream>\n#include <random>\n#include <set>\nusing namespace\
    \ eez::daily::board;\nint check;\nvoid test(bool b) {\n  assert(b);\n  ++check;\n\
    }\nint main() {\n  std::mt19937 g(380873);\n  for (int q = 0; q < 400; ++q) {\n\
    \    int n = 1 + g() % 9, k = 1 + g() % (n + 1);\n    std::vector<Cell> p(n);\n\
    \    for (auto &v : p) {\n      v = {int(g() % 7) - 3, int(g() % 7) - 3};\n  \
    \  }\n    auto z = point_quota_bounding_rectangle(p, k);\n    if (k > n) {\n \
    \     test(!z);\n      continue;\n    }\n    int best = 100;\n    for (int r =\
    \ -3; r <= 3; ++r) {\n      for (int b = r; b <= 3; ++b) {\n        for (int c\
    \ = -3; c <= 3; ++c) {\n          for (int R = c; R <= 3; ++R) {\n           \
    \ int cnt = 0;\n            for (auto v : p) {\n              cnt += v.r >= r\
    \ && v.r <= b && v.c >= c && v.c <= R;\n            }\n            if (cnt >=\
    \ k) {\n              best = std::min(best, (R - c) * (b - r));\n            }\n\
    \          }\n        }\n      }\n    }\n    int cnt = 0;\n    for (auto v : p)\
    \ {\n      cnt += z->lo.r <= v.r && v.r <= z->hi.r && z->lo.c <= v.c && v.c <=\
    \ z->hi.c;\n    }\n    test(z->area == unsigned(best) && cnt >= k);\n  }\n  test(point_quota_bounding_rectangle({{INT32_MIN,\
    \ INT32_MIN}, {INT32_MAX, INT32_MAX}}, 2)->area ==\n       18446744065119617025ULL);\n\
    \  for (int scale = 1; scale <= 6; ++scale) {\n    for (int x = -6; x <= 6; ++x)\
    \ {\n      for (int y = -6; y <= 6; ++y) {\n        for (int R = 0; R <= 9; ++R)\
    \ {\n          int cnt = 0;\n          for (int i = -16; i <= 16; ++i) {\n   \
    \         for (int j = -16; j <= 16; ++j) {\n              int a = x - i * scale,\
    \ b = y - j * scale;\n              cnt += (a * a + b * b <= R * R);\n       \
    \     }\n          }\n          test(scaled_disk_lattice_count(x, y, R, scale)\
    \ == unsigned(cnt));\n        }\n      }\n    }\n  }\n  for (int h = 1; h <= 3;\
    \ ++h) {\n    for (int w = 1; w <= 3; ++w) {\n      for (int mask = 0; mask <\
    \ 1 << (h * w); ++mask) {\n        Bits a(h, std::string(w, '0'));\n        for\
    \ (int i = 0; i < h * w; ++i) {\n          if (mask >> i & 1) {\n            a[i\
    \ / w][i % w] = '1';\n          }\n        }\n        auto z = nonempty_line_projection(a,\
    \ '0');\n        std::vector<int> rows, cols;\n        for (int r = 0; r < h;\
    \ ++r) {\n          if (a[r].find('1') != std::string::npos) {\n            rows.push_back(r);\n\
    \          }\n        }\n        for (int c = 0; c < w; ++c) {\n          bool\
    \ black = false;\n          for (int r = 0; r < h; ++r) {\n            black |=\
    \ a[r][c] == '1';\n          }\n          if (black) {\n            cols.push_back(c);\n\
    \          }\n        }\n        Bits projected;\n        for (int r : rows) {\n\
    \          std::string s;\n          for (int c : cols) {\n            s += a[r][c];\n\
    \          }\n          projected.push_back(s);\n        }\n        test(z.rows\
    \ == rows && z.cols == cols && z.board == projected);\n        auto rect = line_flip_uniform_rectangle(a);\n\
    \        int best = 0;\n        std::set<int> outcomes{mask};\n        for (int\
    \ r = 0; r < h; ++r) {\n          for (int b = r; b < h; ++b) {\n            for\
    \ (int c = 0; c < w; ++c) {\n              for (int e = c; e < w; ++e) {\n   \
    \             int selected = 0;\n                for (int i = r; i <= b; ++i)\
    \ {\n                  for (int j = c; j <= e; ++j) {\n                    selected\
    \ |= 1 << (i * w + j);\n                  }\n                }\n             \
    \   outcomes.insert(mask | selected);\n                for (int flips = 0; flips\
    \ < 1 << (h + w); ++flips) {\n                  bool ok = true;\n            \
    \      for (int i = r; i <= b; ++i) {\n                    for (int j = c; j <=\
    \ e; ++j) {\n                      if (((mask >> (i * w + j)) ^ (flips >> i) ^\
    \ (flips >> (h + j))) & 1) {\n                        ok = false;\n          \
    \            }\n                    }\n                  }\n                 \
    \ if (ok) {\n                    best = std::max(best, (b - r + 1) * (e - c +\
    \ 1));\n                    break;\n                  }\n                }\n \
    \             }\n            }\n          }\n        }\n        test(distinct_black_rectangle_outcomes(a)\
    \ == outcomes.size());\n        test(rect.height * rect.width == best);\n    \
    \    for (int r = 0; r < rect.height; ++r) {\n          for (int c = 0; c < rect.width;\
    \ ++c) {\n            test((a[rect.corner.r + r][rect.corner.c + c] - '0') ==\n\
    \                 ((rect.row_flip[r] - '0') ^ (rect.col_flip[c] - '0')));\n  \
    \        }\n        }\n      }\n    }\n  }\n  for (int q = 0; q < 500; ++q) {\n\
    \    int h = 1 + g() % 6, w = 1 + g() % 6;\n    std::vector<std::string> a(h,\
    \ std::string(w, 'A'));\n    for (auto &r : a) {\n      for (auto &v : r) {\n\
    \        v = char('A' + g() % 26);\n      }\n    }\n    auto naive = a;\n    std::vector<Cell>\
    \ cut;\n    for (int m = g() % 12; m--;) {\n      int u = g() % (h + 1), v = g()\
    \ % (w + 1);\n      cut.push_back({u, v});\n      auto b = naive;\n      for (int\
    \ r = 0; r < h; ++r) {\n        for (int c = 0; c < w; ++c) {\n          int y\
    \ = r < u ? u - 1 - r : u + h - 1 - r, x = c < v ? v - 1 - c : v + w - 1 - c;\n\
    \          b[y][x] = naive[r][c];\n        }\n      }\n      naive.swap(b);\n\
    \    }\n    test(quadrant_half_turn_stream(a, cut) == naive);\n  }\n  for (int\
    \ n = 0; n <= 3; ++n) {\n    std::vector<int> max(n + 1, -1);\n    int all = 1;\n\
    \    for (int i = 0; i < n * n; ++i) {\n      all *= 3;\n    }\n    for (int m\
    \ = 0; m < all; ++m) {\n      std::vector<int> a(n * n);\n      int z = m, R =\
    \ 0, B = 0;\n      for (auto &x : a) {\n        x = z % 3;\n        z /= 3;\n\
    \        R += (x == 1);\n        B += (x == 2);\n      }\n      if (R > n) {\n\
    \        continue;\n      }\n      bool ok = true;\n      for (int i = 0; i <\
    \ n * n; ++i) {\n        if (a[i] == 1) {\n          for (int j = 0; j < n * n;\
    \ ++j) {\n            if (i != j && a[j] && (i / n == j / n || i % n == j % n))\
    \ {\n              ok = false;\n            }\n          }\n        } else if\
    \ (a[i] == 2 && i >= n && a[i - n]) {\n          ok = false;\n        }\n    \
    \  }\n      if (ok) {\n        max[R] = std::max(max[R], B);\n      }\n    }\n\
    \    for (int R = 0; R <= n; ++R) {\n      test(rook_pawn_capacity(n, R) == max[R]);\n\
    \      for (int B = 0; B <= max[R] + 1; ++B) {\n        auto v = rook_pawn_layout(n,\
    \ R, B);\n        test(bool(v) == (B <= max[R]));\n        if (v) {\n        \
    \  std::set<std::pair<int, int>> occupied;\n          for (auto p : v->rooks)\
    \ {\n            occupied.emplace(p.r, p.c);\n          }\n          for (auto\
    \ p : v->pawns) {\n            occupied.emplace(p.r, p.c);\n          }\n    \
    \      test(int(occupied.size()) == R + B);\n          for (auto p : v->rooks)\
    \ {\n            for (auto [y, x] : occupied) {\n              if (p != Cell{y,\
    \ x}) {\n                test(y != p.r && x != p.c);\n              }\n      \
    \      }\n          }\n          for (auto p : v->pawns) {\n            test(!occupied.count({p.r\
    \ - 1, p.c}));\n          }\n        }\n      }\n    }\n  }\n  for (int h = 1;\
    \ h <= 4; ++h) {\n    for (int w = 1; w <= 4; ++w) {\n      int l = h + w - 2,\
    \ variation = 1;\n      for (int i = 0; i < l; ++i) {\n        variation *= 3;\n\
    \      }\n      for (int q = 0; q < variation; ++q) {\n        std::string s(l,\
    \ '?');\n        int m = q;\n        for (auto &ch : s) {\n          ch = \"DR?\"\
    [m % 3];\n          m /= 3;\n        }\n        std::vector<std::set<int>> reach(l\
    \ + 1);\n        for (int b = 0; b < (1 << l); ++b) {\n          int r = 0, c\
    \ = 0;\n          std::vector<int> route{0};\n          bool good = true;\n  \
    \        for (int j = 0; j < l; ++j) {\n            char d = (b >> j & 1) ? 'D'\
    \ : 'R';\n            if (s[j] != '?' && d != s[j]) {\n              good = false;\n\
    \            }\n            r += d == 'D';\n            c += d == 'R';\n     \
    \       route.push_back(r);\n          }\n          if (good && r + 1 == h &&\
    \ c + 1 == w) {\n            for (int j = 0; j <= l; ++j) {\n              reach[j].insert(route[j]);\n\
    \            }\n          }\n        }\n        auto z = wildcard_monotone_trail_union(h,\
    \ w, s);\n        test(bool(z) == !reach[0].empty());\n        if (z) {\n    \
    \      int sum = 0;\n          for (int j = 0; j <= l; ++j) {\n            test(z->rows[j]\
    \ == std::pair{*reach[j].begin(), *reach[j].rbegin()});\n            sum += reach[j].size();\n\
    \          }\n          test(z->count == unsigned(sum));\n        }\n      }\n\
    \    }\n  }\n  for (int q = 0; q < 500; ++q) {\n    int h = 1 + g() % 3, w = 1\
    \ + g() % 4;\n    std::vector<std::string> a(h, std::string(w, '?'));\n    int\
    \ unknown = 0;\n    for (auto &r : a) {\n      for (auto &v : r) {\n        v\
    \ = \"01122?\"[g() % 6];\n        unknown += v == '?';\n      }\n    }\n    int\
    \ variants = 1;\n    for (int i = 0; i < unknown; ++i) {\n      variants *= 3;\n\
    \    }\n    auto equal = [](const auto &a) {\n      auto [h, w] = detail::shape(a);\n\
    \      std::set<int> scores;\n      auto paths = [&](auto &&self, int r, int c,\
    \ int sum) -> void {\n        sum += a[r][c] - '0';\n        if (r + 1 == h &&\
    \ c + 1 == w) {\n          scores.insert(sum);\n        }\n        if (r + 1 <\
    \ h) {\n          self(self, r + 1, c, sum);\n        }\n        if (c + 1 < w)\
    \ {\n          self(self, r, c + 1, sum);\n        }\n      };\n      paths(paths,\
    \ 0, 0, 0);\n      return scores;\n    };\n    bool possible = false;\n    for\
    \ (int m = 0; m < variants && !possible; ++m) {\n      auto b = a;\n      int\
    \ k = m;\n      for (auto &r : b) {\n        for (auto &v : r) {\n          if\
    \ (v == '?') {\n            v = char('0' + k % 3);\n            k /= 3;\n    \
    \      }\n        }\n      }\n      possible = equal(b).size() == 1;\n    }\n\
    \    auto z = equal_score_path_completion(a);\n    test(bool(z) == possible);\n\
    \    if (z) {\n      auto sums = equal(z->board);\n      test(sums.size() == 1\
    \ && *sums.begin() == z->score);\n      for (int r = 0; r < h; ++r) {\n      \
    \  for (int c = 0; c < w; ++c) {\n          test(a[r][c] == '?' || a[r][c] ==\
    \ z->board[r][c]);\n        }\n      }\n    }\n  }\n  int d[45][45]{};\n  d[0][0]\
    \ = 1;\n  for (int r = 0; r < 45; ++r) {\n    for (int c = 0; c < 45; ++c) {\n\
    \      if (r >= 2 && c) {\n        d[r][c] = (d[r][c] + d[r - 2][c - 1]) % 1000000007;\n\
    \      }\n      if (c >= 2 && r) {\n        d[r][c] = (d[r][c] + d[r - 1][c -\
    \ 2]) % 1000000007;\n      }\n      auto z = forward_knight_arrangements(r, c);\n\
    \      test(z ? z->count == d[r][c] && z->one_two + 2 * z->two_one == r &&\n \
    \                  2 * z->one_two + z->two_one == c\n             : d[r][c] ==\
    \ 0);\n    }\n  }\n  std::cout << check << \" independent grid comparisons\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/PointQuotaBoundingRectangle.hpp
  - daily/algorithm/NonemptyLineProjection.hpp
  - daily/algorithm/ScaledDiskLatticeCount.hpp
  - daily/algorithm/LineFlipUniformRectangle.hpp
  - daily/algorithm/QuadrantHalfTurnStream.hpp
  - daily/algorithm/RookPawnSeparationCapacity.hpp
  - daily/algorithm/WildcardMonotoneTrailUnion.hpp
  - daily/algorithm/EqualScorePathCompletion.hpp
  - daily/algorithm/DistinctBlackRectangleOutcomes.hpp
  - daily/algorithm/ForwardKnightArrangements.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_38.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_38.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_38.cpp
- /library/tests/sequence_grid2_38.cpp.html
title: tests/sequence_grid2_38.cpp
---
