---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BoundedColumnVariationChain.hpp
    title: "\u5168\u884C\u306E\u96A3\u63A5\u5DEE\u3092\u4E0A\u9650\u4EE5\u4E0B\u306B\
      \u4FDD\u3064\u6700\u9577\u306E\u5217\u90E8\u5206\u5217\u3092\u5FA9\u5143\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/DualScanPatternCoverage.hpp
    title: "\u884C\u8D70\u67FB\u30FB\u5217\u8D70\u67FB\u306E\u4E21\u65B9\u3067\u8A9E\
      \u306E\u51FA\u73FE\u306B\u542B\u307E\u308C\u308B\u30BB\u30EB\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/FewMonotonePathCanvas.hpp
    title: "\u5358\u8ABF\u8DEF\u304C\u3061\u3087\u3046\u3069\u6307\u5B9A\u672C\u6570\
      \u306B\u306A\u308B\u969C\u5BB3\u7269\u76E4\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonotoneDigitPathInterval.hpp
    title: "\u6570\u5B57\u3092\u76E4\u306B\u4E26\u3079\u305F\u3068\u304D\u6307\u5B9A\
      \u7D4C\u8DEF\u304C\u975E\u6E1B\u5C11\u306B\u306A\u308B\u533A\u9593\u5185\u306E\
      \u6574\u6570\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ParallelRectangleSectionCuts.hpp
    title: "\u9577\u65B9\u5F62\u3092\u6A2A\u65AD\u305B\u305A\u306B\u5E73\u884C\u7DDA\
      \u3067\u6307\u5B9A\u6570\u306E\u975E\u7A7A\u533A\u753B\u3078\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PerimeterCommandRobot.hpp
    title: "\u9577\u65B9\u5F62\u306E\u7E01\u3092\u53CD\u6642\u8A08\u56DE\u308A\u306B\
      \u9032\u3080\u30ED\u30DC\u30C3\u30C8\u306E\u4F4D\u7F6E\u3068\u5230\u7740\u65B9\
      \u5411\u3092\u5F97\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RemovableDividerSquareHole.hpp
    title: "\u53D6\u308A\u9664\u3051\u308B\u4ED5\u5207\u308A\u7DDA\u304B\u3089\u6700\
      \u5927\u306E\u6B63\u65B9\u5F62\u306E\u7A74\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SlidingDistinctValueGap.hpp
    title: "\u5404\u7A93\u3067\u7570\u306A\u308B\u4E8C\u5024\u306E\u6700\u5C0F\u5DEE\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SquareAreaBisector.hpp
    title: "\u8EF8\u5E73\u884C\u6B63\u65B9\u5F62\u306E\u9762\u7A4D\u3092\u4E8C\u7B49\
      \u5206\u3059\u308B\u6700\u3082\u4F4E\u3044\u6C34\u5E73\u7DDA\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoRegionPaletteRepaint.hpp
    title: "\u6307\u5B9A\u3057\u305F\u5F62\u3068\u80CC\u666F\u3092\u7570\u306A\u308B\
      \u5358\u8272\u306B\u3059\u308B\u6700\u5C11\u5909\u66F4\u3092\u6C42\u3081\u308B"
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
    \ daily/algorithm/TwoRegionPaletteRepaint.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/TwoRegionPaletteRepaint.hpp\"\n#include \"\
    ../daily/algorithm/RemovableDividerSquareHole.hpp\"\n#include \"../daily/algorithm/SlidingDistinctValueGap.hpp\"\
    \n#include \"../daily/algorithm/ParallelRectangleSectionCuts.hpp\"\n#include \"\
    ../daily/algorithm/DualScanPatternCoverage.hpp\"\n#include \"../daily/algorithm/BoundedColumnVariationChain.hpp\"\
    \n#include \"../daily/algorithm/PerimeterCommandRobot.hpp\"\n#include \"../daily/algorithm/SquareAreaBisector.hpp\"\
    \n#include \"../daily/algorithm/FewMonotonePathCanvas.hpp\"\n#include \"../daily/algorithm/MonotoneDigitPathInterval.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\nusing namespace\
    \ eez::daily::board;\nstatic int ck;\nvoid test(bool x) {\n  assert(x);\n  ++ck;\n\
    }\nint main() {\n  std::mt19937 rng(340808);\n  for (int q = 0; q < 800; ++q)\
    \ {\n    int h = 1 + rng() % 5, w = 1 + rng() % 5;\n    Matrix a(h, std::vector<int>(w));\n\
    \    Bits mask(h, std::string(w, '0'));\n    for (int i = 0; i < h * w; ++i) {\n\
    \      a[i / w][i % w] = rng() % 3;\n      mask[i / w][i % w] = char('0' + rng()\
    \ % 2);\n    }\n    auto p = two_region_palette_repaint(a, mask);\n    int best\
    \ = h * w + 1, observed = -1;\n    for (int x = 0; x < 3; ++x) {\n      for (int\
    \ y = 0; y < 3; ++y) {\n        if (x != y) {\n          int s = 0;\n        \
    \  for (int i = 0; i < h * w; ++i) {\n            s += a[i / w][i % w] != (mask[i\
    \ / w][i % w] == '1' ? x : y);\n          }\n          best = std::min(best, s);\n\
    \          if (x == p.inside && y == p.outside) {\n            observed = s;\n\
    \          }\n        }\n      }\n    }\n    test(p.edits == best && p.edits ==\
    \ observed);\n  }\n  for (int h = 1; h <= 6; ++h) {\n    for (int w = 1; w <=\
    \ 6; ++w) {\n      for (int bits = 0; bits < 1 << (h + w - 2); ++bits) {\n   \
    \     std::vector<int> a, b;\n        for (int i = 1; i < h; ++i) {\n        \
    \  if (bits >> (i - 1) & 1) {\n            a.push_back(i);\n          }\n    \
    \    }\n        for (int j = 1; j < w; ++j) {\n          if (bits >> (h - 2 +\
    \ j) & 1) {\n            b.push_back(j);\n          }\n        }\n        int\
    \ expected = 0;\n        bool witness = false;\n        auto z = removable_divider_square_hole(h,\
    \ w, a, b);\n        for (int r = 0; r < h; ++r) {\n          for (int c = 0;\
    \ c < w; ++c) {\n            for (int k = 1; r + k <= h && c + k <= w; ++k) {\n\
    \              bool ok = true;\n              for (int d = 1; d < k; ++d) {\n\
    \                if (std::find(a.begin(), a.end(), r + d) == a.end() ||\n    \
    \                std::find(b.begin(), b.end(), c + d) == b.end()) {\n        \
    \          ok = false;\n                }\n              }\n              if (ok)\
    \ {\n                expected = std::max(expected, k);\n                witness\
    \ |= z.corner == Cell{r, c} && z.side == k;\n              }\n            }\n\
    \          }\n        }\n        test(z.side == expected && witness);\n      }\n\
    \    }\n  }\n  for (int q = 0; q < 720; ++q) {\n    int h = 1 + rng() % 5, w =\
    \ 1 + rng() % 6;\n    Matrix a(h, std::vector<int>(w));\n    for (auto &r : a)\
    \ {\n      for (auto &v : r) {\n        v = int(rng() % 17) - 8;\n      }\n  \
    \  }\n    if (q % 40 == 0) {\n      a[0][0] = INT32_MAX;\n      a.back().back()\
    \ = INT32_MIN;\n    }\n    for (int k = 1; k <= std::min(h, w); ++k) {\n     \
    \ auto z = sliding_distinct_value_gap(a, k);\n      for (int r = 0; r + k <= h;\
    \ ++r) {\n        for (int c = 0; c + k <= w; ++c) {\n          std::int64_t gap\
    \ = INT64_MAX;\n          for (int i = 0; i < k * k; ++i) {\n            for (int\
    \ j = 0; j < i; ++j) {\n              auto u = a[r + i / k][c + i % k], v = a[r\
    \ + j / k][c + j % k];\n              if (u != v) {\n                gap = std::min(gap,\
    \ std::abs(std::int64_t(u) - v));\n              }\n            }\n          }\n\
    \          test(z[r][c] == (gap == INT64_MAX ? 0 : gap));\n        }\n      }\n\
    \    }\n    int limit = rng() % 10;\n    auto z = bounded_column_variation_chain(a,\
    \ limit);\n    auto valid = [&](const std::vector<int> &v) {\n      for (std::size_t\
    \ i = 1; i < v.size(); ++i) {\n        if (v[i - 1] >= v[i]) {\n          return\
    \ false;\n        }\n        for (auto &r : a) {\n          if (std::abs(std::int64_t(r[v[i\
    \ - 1]]) - r[v[i]]) > limit) {\n            return false;\n          }\n     \
    \   }\n      }\n      return true;\n    };\n    std::size_t len = 0;\n    for\
    \ (int mask = 1; mask < (1 << w); ++mask) {\n      std::vector<int> v;\n     \
    \ for (int j = 0; j < w; ++j) {\n        if (mask >> j & 1) {\n          v.push_back(j);\n\
    \        }\n      }\n      if (valid(v)) {\n        len = std::max(len, v.size());\n\
    \      }\n    }\n    test(z.size() == len && valid(z));\n  }\n  for (int q = 0;\
    \ q < 600; ++q) {\n    std::vector<std::array<int, 4>> v;\n    for (int j = rng()\
    \ % 7; j--;) {\n      int x = rng() % 5, y = rng() % 5;\n      v.push_back({x,\
    \ y, x + 1 + int(rng() % (5 - x)), y + 1 + int(rng() % (5 - y))});\n    }\n  \
    \  for (int k = 1; k <= 4; ++k) {\n      auto ok = [&](int axis, const std::vector<int>\
    \ &line) {\n        std::vector<int> occup(line.size() + 1);\n        for (auto\
    \ a : v) {\n          int band = 0;\n          for (int x : line) {\n        \
    \    if (a[axis] < x && x < a[axis + 2]) {\n              return false;\n    \
    \        }\n            if (a[axis] >= x) {\n              ++band;\n         \
    \   }\n          }\n          ++occup[band];\n        }\n        return std::find(occup.begin(),\
    \ occup.end(), 0) == occup.end();\n      };\n      bool possible = false;\n  \
    \    for (int mask = 0; mask < 16; ++mask) {\n        if (std::popcount(unsigned(mask))\
    \ == k - 1) {\n          std::vector<int> s;\n          for (int j = 0; j < 4;\
    \ ++j) {\n            if (mask >> j & 1) {\n              s.push_back(j + 1);\n\
    \            }\n          }\n          possible |= ok(0, s) || ok(1, s);\n   \
    \     }\n      }\n      auto cuts = parallel_rectangle_section_cuts(v, k);\n \
    \     test(bool(cuts) == possible);\n      if (cuts) {\n        test(ok(cuts->axis,\
    \ cuts->lines) && int(cuts->lines.size()) == k - 1);\n      }\n    }\n  }\n  for\
    \ (int h = 1; h <= 3; ++h) {\n    for (int w = 1; w <= 3; ++w) {\n      for (int\
    \ bits = 0; bits < (1 << h * w); ++bits) {\n        std::vector<std::string> a(h,\
    \ std::string(w, 'a'));\n        for (int i = 0; i < h * w; ++i) {\n         \
    \ if (bits >> i & 1) {\n            a[i / w][i % w] = 'b';\n          }\n    \
    \    }\n        for (const std::string s : {\"a\", \"b\", \"aa\", \"ab\", \"aaa\"\
    , \"bab\", \"aba\"}) {\n          Bits u(h, std::string(w, '0')), v = u;\n   \
    \       for (int start = 0; start + int(s.size()) <= h * w; ++start) {\n     \
    \       for (int dir = 0; dir < 2; ++dir) {\n              std::vector<Cell> cells;\n\
    \              std::string seq;\n              for (int t = start; t < start +\
    \ int(s.size()); ++t) {\n                Cell p = dir ? Cell{t % h, t / h} : Cell{t\
    \ / w, t % w};\n                cells.push_back(p);\n                seq += a[p.r][p.c];\n\
    \              }\n              if (seq == s) {\n                for (auto p :\
    \ cells) {\n                  (dir ? v : u)[p.r][p.c] = '1';\n               \
    \ }\n              }\n            }\n          }\n          int count = 0;\n \
    \         for (int i = 0; i < h * w; ++i) {\n            if (v[i / w][i % w] ==\
    \ '0') {\n              u[i / w][i % w] = '0';\n            }\n            count\
    \ += u[i / w][i % w] == '1';\n          }\n          auto found = dual_scan_pattern_coverage(a,\
    \ s);\n          test(found.cells == u && found.count == count);\n        }\n\
    \      }\n    }\n  }\n  for (int w = 2; w <= 7; ++w) {\n    for (int h = 2; h\
    \ <= 7; ++h) {\n      int x = 0, y = 0, dir = 0;\n      std::array<int, 4> dx{1,\
    \ 0, -1, 0}, dy{0, 1, 0, -1};\n      std::array<std::string, 4> name{\"East\"\
    , \"North\", \"West\", \"South\"};\n      PerimeterCommandRobot robot(w, h);\n\
    \      for (int q = 0; q < 70; ++q) {\n        int k = rng() % 38;\n        robot.step(k);\n\
    \        while (k--) {\n          int nx = x + dx[dir], ny = y + dy[dir];\n  \
    \        if (nx < 0 || ny < 0 || nx >= w || ny >= h) {\n            dir = (dir\
    \ + 1) % 4;\n          }\n          x += dx[dir];\n          y += dy[dir];\n \
    \       }\n        auto z = robot.pose();\n        test(z.x == x && z.y == y &&\
    \ z.direction == name[dir]);\n      }\n    }\n  }\n  for (int q = 0; q < 900;\
    \ ++q) {\n    std::vector<std::array<int, 3>> v;\n    int cells[9][9]{};\n   \
    \ for (int i = 1 + rng() % 5; i--;) {\n      int x = rng() % 5, y = rng() % 5,\
    \ l = 1 + rng() % 4;\n      v.push_back({x, y, l});\n      for (int r = y; r <\
    \ y + l; ++r) {\n        for (int c = x; c < x + l; ++c) {\n          ++cells[r][c];\n\
    \        }\n      }\n    }\n    for (int mode = 0; mode <= 1; ++mode) {\n    \
    \  int total = 0, rows[9]{};\n      for (int r = 0; r < 9; ++r) {\n        for\
    \ (int c = 0; c < 9; ++c) {\n          rows[r] += mode ? (cells[r][c] > 0) : cells[r][c];\n\
    \          total += mode ? (cells[r][c] > 0) : cells[r][c];\n        }\n     \
    \ }\n      int prev = 0;\n      auto level = *square_area_bisector(v, mode);\n\
    \      for (int r = 0; r < 9; ++r) {\n        if (2 * (prev + rows[r]) >= total)\
    \ {\n          auto lhs =\n              (level.base_y - r) * 2 * rows[r] * level.denominator\
    \ + 2 * rows[r] * level.numerator;\n          test(lhs == (total - 2 * prev) *\
    \ level.denominator);\n          break;\n        }\n        prev += rows[r];\n\
    \      }\n    }\n  }\n  for (int h = 1; h <= 4; ++h) {\n    for (int w = 1; w\
    \ <= 4; ++w) {\n      std::array<bool, 5> possible{};\n      auto dp = [&](auto\
    \ free) {\n        int d[4]{};\n        d[0] = 1;\n        for (int r = 0; r <\
    \ h; ++r) {\n          for (int c = 0; c < w; ++c) {\n            if (!free(r,\
    \ c)) {\n              d[c] = 0;\n            } else if (c) {\n              d[c]\
    \ += d[c - 1];\n            }\n          }\n        }\n        return d[w - 1];\n\
    \      };\n      for (int mask = 0; mask < 1 << (h * w); ++mask) {\n        int\
    \ n = dp([&](int r, int c) { return mask >> (r * w + c) & 1; });\n        if (n\
    \ <= 4) {\n          possible[n] = true;\n        }\n      }\n      for (int k\
    \ = 0; k <= 4; ++k) {\n        auto b = few_monotone_path_canvas(h, w, k);\n \
    \       test(bool(b) == possible[k]);\n        if (b) {\n          test(dp([&](int\
    \ r, int c) { return (*b)[r][c] == '.'; }) == k);\n        }\n      }\n    }\n\
    \  }\n  std::string dir = \"DDDRRR\";\n  do {\n    for (int q = 0; q < 22; ++q)\
    \ {\n      std::uint64_t lo = std::uint64_t(rng()) * 100000 % 9999999999990000ULL,\n\
    \                    hi = lo + rng() % 150 + 1;\n      std::uint64_t count = 0;\n\
    \      for (auto x = lo; x <= hi; ++x) {\n        auto s = std::to_string(x);\n\
    \        s = std::string(16 - s.size(), '0') + s;\n        int j = 0;\n      \
    \  char last = s[0];\n        bool ok = true;\n        for (char c : dir) {\n\
    \          j += c == 'D' ? 4 : 1;\n          ok &= last <= s[j];\n          last\
    \ = s[j];\n        }\n        count += ok;\n      }\n      test(monotone_digit_path_interval(lo,\
    \ hi, dir) == count);\n    }\n  } while (std::next_permutation(dir.begin(), dir.end()));\n\
    \  test(!square_area_bisector({}));\n  auto huge = square_area_bisector({{0, 0,\
    \ 1000000000}, {0, 1000000000, 1000000000}}, true);\n  test(huge && huge->base_y\
    \ + huge->numerator / huge->denominator == 1000000000);\n  std::cout << ck <<\
    \ \" independent grid comparisons\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/TwoRegionPaletteRepaint.hpp
  - daily/algorithm/RemovableDividerSquareHole.hpp
  - daily/algorithm/SlidingDistinctValueGap.hpp
  - daily/algorithm/ParallelRectangleSectionCuts.hpp
  - daily/algorithm/DualScanPatternCoverage.hpp
  - daily/algorithm/BoundedColumnVariationChain.hpp
  - daily/algorithm/PerimeterCommandRobot.hpp
  - daily/algorithm/SquareAreaBisector.hpp
  - daily/algorithm/FewMonotonePathCanvas.hpp
  - daily/algorithm/MonotoneDigitPathInterval.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_34.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_34.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_34.cpp
- /library/tests/sequence_grid2_34.cpp.html
title: tests/sequence_grid2_34.cpp
---
