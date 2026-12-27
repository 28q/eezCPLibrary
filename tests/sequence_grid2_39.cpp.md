---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BinaryRetilingCost.hpp
    title: "\u4E8C\u8272\u76E4\u306E\u96A3\u63A5\u4EA4\u63DB\u3068\u4E00\u30DE\u30B9\
      \u53CD\u8EE2\u3092\u4F75\u7528\u3059\u308B\u6700\u5C0F\u8CBB\u7528\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BoxLatticeTriangleArea.hpp
    title: "\u9577\u65B9\u5F62\u5185\u306B\u6307\u5B9A\u306E\u9762\u7A4D\u3092\u3082\
      \u3064\u683C\u5B50\u4E09\u89D2\u5F62\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CrossDiagonalSwapLayout.hpp
    title: "\u884C\u30FB\u5217\u306E\u4E26\u3079\u66FF\u3048\u3067\u4E8C\u672C\u306E\
      \u5BFE\u89D2\u7DDA\u3060\u3051\u306B\u5370\u3092\u96C6\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MirrorRowLetterSelection.hpp
    title: "\u5404\u884C\u304B\u3089\u4E00\u6587\u5B57\u305A\u3064\u53D6\u308A\u8F9E\
      \u66F8\u9806\u6700\u5C0F\u306E\u56DE\u6587\u3068\u9078\u629E\u5217\u3092\u8FD4\
      \u3059"
  - icon: ':warning:'
    path: daily/algorithm/NoMonochromeCornersPalette.hpp
    title: "\u540C\u8272\u306E\u56DB\u9685\u3092\u4F5C\u3089\u306A\u304425\u8272\u4EE5\
      \u4E0B\u306E\u683C\u5B50\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedDigitFieldRoute.hpp
    title: "\u540C\u3058\u756A\u53F7\u304C\u8907\u6570\u3042\u308B\u683C\u5B50\u3067\
      \u6307\u5B9A\u9806\u306B\u5370\u3092\u8E0F\u3080\u6700\u77ED\u8DDD\u96E2\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SquareFullSideContactLimit.hpp
    title: "\u540C\u3058\u6B63\u65B9\u5F62\u3092\u91CD\u306D\u305A\u306B\u7F6E\u304F\
      \u3068\u304D\u8FBA\u5168\u4F53\u304C\u4E00\u81F4\u3059\u308B\u5BFE\u6570\u3092\
      \u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SwappedTransposeMatrixView.hpp
    title: "\u884C\u4EA4\u63DB\u30FB\u5217\u4EA4\u63DB\u30FB\u8EE2\u7F6E\u3092\u53D7\
      \u3051\u308B\u884C\u5217\u306E\u73FE\u5728\u5EA7\u6A19\u3068\u5143\u5EA7\u6A19\
      \u3092\u76F8\u4E92\u5909\u63DB\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UnequalNeighborRankCanvas.hpp
    title: "\u516B\u8FD1\u508D\u3067\u3088\u308A\u5C0F\u3055\u3044\u6570\u3068\u3088\
      \u308A\u5927\u304D\u3044\u6570\u304C\u540C\u6570\u3067\u306A\u3044\u9806\u4F4D\
      \u76E4\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UpwardActivationGridRoute.hpp
    title: "\u4EFB\u610F\u9577\u306E\u4E0A\u6607\u3060\u3051\u958B\u59CB\u6599\u304C\
      \u639B\u304B\u308B\u683C\u5B50\u306E\u6700\u5B89\u7D4C\u8DEF\u3092\u6C42\u3081\
      \u308B"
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
    \ daily/algorithm/SwappedTransposeMatrixView.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/SwappedTransposeMatrixView.hpp\"\n#include\
    \ \"../daily/algorithm/OrderedDigitFieldRoute.hpp\"\n#include \"../daily/algorithm/MirrorRowLetterSelection.hpp\"\
    \n#include \"../daily/algorithm/UpwardActivationGridRoute.hpp\"\n#include \"../daily/algorithm/UnequalNeighborRankCanvas.hpp\"\
    \n#include \"../daily/algorithm/NoMonochromeCornersPalette.hpp\"\n#include \"\
    ../daily/algorithm/SquareFullSideContactLimit.hpp\"\n#include \"../daily/algorithm/CrossDiagonalSwapLayout.hpp\"\
    \n#include \"../daily/algorithm/BinaryRetilingCost.hpp\"\n#include \"../daily/algorithm/BoxLatticeTriangleArea.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\n#include <set>\n\
    using namespace eez::daily::board;\nint count;\nvoid test(bool ok) {\n  assert(ok);\n\
    \  ++count;\n}\nBits bits(int h, int w, int mask) {\n  Bits b(h, std::string(w,\
    \ '0'));\n  for (int i = 0; i < h * w; ++i) {\n    b[i / w][i % w] += ((mask >>\
    \ i) & 1);\n  }\n  return b;\n}\nint main() {\n  std::mt19937 g(390751);\n  for\
    \ (int t = 0; t < 120; ++t) {\n    int h = 1 + g() % 7, w = 1 + g() % 8;\n   \
    \ SwappedTransposeMatrixView z(h, w);\n    Matrix a(h, std::vector<int>(w));\n\
    \    int orig = w;\n    for (int i = 0; i < h; ++i) {\n      std::iota(a[i].begin(),\
    \ a[i].end(), i * w);\n    }\n    for (int it = 0; it < 44; ++it) {\n      int\
    \ op = g() % 3;\n      if (op == 0) {\n        int r = g() % h, s = g() % h;\n\
    \        z.swap_rows(r, s);\n        std::swap(a[r], a[s]);\n      } else if (op\
    \ == 1) {\n        int c = g() % w, d = g() % w;\n        z.swap_cols(c, d);\n\
    \        for (auto &row : a) {\n          std::swap(row[c], row[d]);\n       \
    \ }\n      } else {\n        Matrix b(w, std::vector<int>(h));\n        for (int\
    \ i = 0; i < h; ++i) {\n          for (int j = 0; j < w; ++j) {\n            b[j][i]\
    \ = a[i][j];\n          }\n        }\n        a = std::move(b);\n        z.transpose();\n\
    \        std::swap(h, w);\n      }\n      test(z.height() == h && z.width() ==\
    \ w);\n      for (int i = 0; i < h; ++i) {\n        for (int j = 0; j < w; ++j)\
    \ {\n          Cell u{a[i][j] / orig, a[i][j] % orig};\n          test(z.original({i,\
    \ j}) == u && z.current(u) == Cell{i, j});\n        }\n      }\n    }\n  }\n \
    \ for (int t = 0; t < 600; ++t) {\n    int h = 1 + g() % 4, w = 1 + g() % 4, n\
    \ = h * w, L = 1 + g() % 6;\n    Bits a(h, std::string(w, 'A'));\n    std::string\
    \ s(L, 'A');\n    for (auto &r : a) {\n      for (char &x : r) {\n        x +=\
    \ g() % 4;\n      }\n    }\n    for (char &x : s) {\n      x += g() % 4;\n   \
    \ }\n    std::vector<int> d(n, 99999);\n    for (int i = 0; i < n; ++i) {\n  \
    \    if (a[i / w][i % w] == s[0]) {\n        d[i] = 0;\n      }\n    }\n    for\
    \ (int j = 1; j < L; ++j) {\n      std::vector<int> e(n, 99999);\n      for (int\
    \ i = 0; i < n; ++i) {\n        if (a[i / w][i % w] == s[j]) {\n          for\
    \ (int p = 0; p < n; ++p) {\n            e[i] = std::min(e[i], d[p] + std::abs(p\
    \ / w - i / w) + std::abs(p % w - i % w));\n          }\n        }\n      }\n\
    \      d = e;\n    }\n    auto z = ordered_digit_field_route(a, s);\n    test(z.value_or(99999)\
    \ == *std::min_element(d.begin(), d.end()));\n    std::set<std::string> paths{\"\
    \"};\n    for (auto &r : a) {\n      std::set<std::string> next;\n      for (auto\
    \ &v : paths) {\n        for (char c : r) {\n          next.insert(v + c);\n \
    \       }\n      }\n      paths.swap(next);\n    }\n    std::optional<std::string>\
    \ best;\n    for (auto &p : paths) {\n      if (std::equal(p.begin(), p.end(),\
    \ p.rbegin())) {\n        best = p;\n        break;\n      }\n    }\n    auto\
    \ m = mirror_row_letter_selection(a);\n    test(bool(m) == bool(best));\n    if\
    \ (m) {\n      test(m->word == *best);\n      for (int i = 0; i < h; ++i) {\n\
    \        test(a[i].at(m->columns[i]) == m->word[i]);\n      }\n    }\n  }\n  for\
    \ (int t = 0; t < 160; ++t) {\n    int h = 1 + g() % 4, w = 1 + g() % 4, n = h\
    \ * w, act = g() % 4, unit = g() % 4;\n    Matrix a(h, std::vector<int>(w - 1)),\
    \ b(h - 1, std::vector<int>(w));\n    for (auto &r : a) {\n      for (int &x :\
    \ r) {\n        x = g() % 9;\n      }\n    }\n    for (auto &r : b) {\n      for\
    \ (int &x : r) {\n        x = g() % 9;\n      }\n    }\n    Matrix d(n, std::vector<int>(n,\
    \ 999));\n    for (int p = 0; p < n; ++p) {\n      int r = p / w, c = p % w;\n\
    \      d[p][p] = 0;\n      if (c + 1 < w) {\n        d[p][p + 1] = d[p + 1][p]\
    \ = a[r][c];\n      }\n      if (r + 1 < h) {\n        d[p][p + w] = b[r][c];\n\
    \      }\n      for (int dr = 1; dr <= r; ++dr) {\n        d[p][p - dr * w] =\
    \ act + dr * unit;\n      }\n    }\n    for (int k = 0; k < n; ++k) {\n      for\
    \ (int i = 0; i < n; ++i) {\n        for (int j = 0; j < n; ++j) {\n         \
    \ d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);\n        }\n      }\n    }\n\
    \    for (int s = 0; s < n; ++s) {\n      for (int v = 0; v < n; ++v) {\n    \
    \    test(upward_activation_grid_route(a, b, {s / w, s % w}, {v / w, v % w}, act,\
    \ unit) ==\n             d[s][v]);\n      }\n    }\n  }\n  for (int h = 2; h <\
    \ 14; ++h) {\n    for (int w = 2; w < 14; ++w) {\n      auto a = unequal_neighbor_rank_canvas(h,\
    \ w);\n      std::set<int> v;\n      for (int i = 0; i < h; ++i) {\n        for\
    \ (int j = 0; j < w; ++j) {\n          v.insert(a[i][j]);\n          int bal =\
    \ 0;\n          for (int r = std::max(0, i - 1); r <= std::min(h - 1, i + 1);\
    \ ++r) {\n            for (int c = std::max(0, j - 1); c <= std::min(w - 1, j\
    \ + 1); ++c) {\n              bal += (a[r][c] > a[i][j]) - (a[r][c] < a[i][j]);\n\
    \            }\n          }\n          test(bal != 0);\n        }\n      }\n \
    \     test(int(v.size()) == h * w && *v.begin() == 1 && *v.rbegin() == h * w);\n\
    \    }\n  }\n  for (auto dims : std::array<Cell, 6>{Cell{7, 17}, Cell{25, 20},\
    \ Cell{150, 60}, Cell{500, 500},\n                                       Cell{529,\
    \ 529}, Cell{1, 4}}) {\n    auto a = no_monochrome_corners_palette(dims.r, dims.c);\n\
    \    for (int i = 0; i < dims.r; ++i) {\n      for (int x : a[i]) {\n        test(x\
    \ >= 1 && x <= 25);\n      }\n      for (int j = 0; j < i; ++j) {\n        int\
    \ seen = 0;\n        bool ok = true;\n        for (int c = 0; c < dims.c; ++c)\
    \ {\n          if (a[i][c] == a[j][c]) {\n            int bit = 1 << a[i][c];\n\
    \            if (seen & bit) {\n              ok = false;\n            }\n   \
    \         seen |= bit;\n          }\n        }\n        test(ok);\n      }\n \
    \   }\n  }\n  std::array<int, 17> best{};\n  for (int m = 1; m < (1 << 16); ++m)\
    \ {\n    int a = 0;\n    for (int i = 0; i < 16; ++i) {\n      if (m >> i & 1)\
    \ {\n        a += i % 4 < 3 && (m >> (i + 1) & 1);\n        a += i < 12 && (m\
    \ >> (i + 4) & 1);\n      }\n    }\n    int n = std::popcount(unsigned(m));\n\
    \    best[n] = std::max(best[n], a);\n  }\n  for (int n = 1; n <= 16; ++n) {\n\
    \    test(square_full_side_contact_limit(n).pairs == best[n]);\n  }\n  for (int\
    \ i = 0; i < 300; ++i) {\n    std::int64_t n = 1 + g() % 1000000;\n    auto z\
    \ = square_full_side_contact_limit(n);\n    auto c = z.full_rows * (z.width -\
    \ 1) + (z.full_rows - 1) * z.width +\n             std::max<std::int64_t>(z.tail\
    \ - 1, 0) + z.tail;\n    test(c == z.pairs && z.width * z.full_rows + z.tail ==\
    \ n);\n  }\n  for (int n : {1, 3}) {\n    for (int m = 0; m < (1 << (n * n));\
    \ ++m) {\n      Bits a = bits(n, n, m);\n      std::vector<int> p(n), q(n);\n\
    \      std::iota(p.begin(), p.end(), 0);\n      std::iota(q.begin(), q.end(),\
    \ 0);\n      bool ok = false;\n      do {\n        do {\n          bool good =\
    \ true;\n          for (int i = 0; i < n; ++i) {\n            for (int j = 0;\
    \ j < n; ++j) {\n              good &= (a[p[i]][q[j]] == '1') == (i == j || i\
    \ + j == n - 1);\n            }\n          }\n          ok |= good;\n        }\
    \ while (std::next_permutation(q.begin(), q.end()));\n      } while (std::next_permutation(p.begin(),\
    \ p.end()));\n      auto z = cross_diagonal_swap_layout(a);\n      test(ok ==\
    \ bool(z));\n      if (z) {\n        for (int i = 0; i < n; ++i) {\n         \
    \ for (int j = 0; j < n; ++j) {\n            test((a[z->rows[i]][z->cols[j]] ==\
    \ '1') == (i == j || i + j == n - 1));\n          }\n        }\n      }\n    }\n\
    \  }\n  for (int f : {0, 1, 5}) {\n    for (int s : {0, 1, 3}) {\n      for (int\
    \ src = 0; src < 64; ++src) {\n        std::vector<int> d(64, 999);\n        d[src]\
    \ = 0;\n        using E = std::pair<int, int>;\n        std::priority_queue<E,\
    \ std::vector<E>, std::greater<E>> q;\n        q.push({0, src});\n        while\
    \ (!q.empty()) {\n          auto [v, x] = q.top();\n          q.pop();\n     \
    \     if (v != d[x]) {\n            continue;\n          }\n          auto go\
    \ = [&](int t, int w) {\n            if (v + w < d[t]) {\n              d[t] =\
    \ v + w;\n              q.push({d[t], t});\n            }\n          };\n    \
    \      for (int p = 0; p < 6; ++p) {\n            go(x ^ (1 << p), f);\n     \
    \       for (int t = 0; t < 6; ++t) {\n              if (std::abs(t / 3 - p /\
    \ 3) + std::abs(t % 3 - p % 3) == 1 &&\n                  ((x >> t) ^ (x >> p))\
    \ % 2 != 0) {\n                go(x ^ (1 << p) ^ (1 << t), s);\n             \
    \ }\n            }\n          }\n        }\n        for (int tar = 0; tar < 64;\
    \ ++tar) {\n          test(binary_retiling_cost(bits(2, 3, src), bits(2, 3, tar),\
    \ f, s) == d[tar]);\n        }\n      }\n    }\n  }\n  for (int h = 0; h <= 6;\
    \ ++h) {\n    for (int w = 0; w <= 6; ++w) {\n      std::set<int> areas;\n   \
    \   std::vector<Cell> points;\n      for (int i = 0; i <= h; ++i) {\n        for\
    \ (int j = 0; j <= w; ++j) {\n          points.push_back({i, j});\n        }\n\
    \      }\n      for (auto a : points) {\n        for (auto b : points) {\n   \
    \       for (auto c : points) {\n            areas.insert(std::abs((b.r - a.r)\
    \ * (c.c - a.c) - (b.c - a.c) * (c.r - a.r)));\n          }\n        }\n     \
    \ }\n      for (int A = 1; A <= h * w + 2; ++A) {\n        auto v = box_lattice_triangle_area(w,\
    \ h, A);\n        test(bool(v) == areas.contains(A));\n        if (v) {\n    \
    \      auto [a, b, c] = *v;\n          test(std::abs((b.r - a.r) * (c.c - a.c)\
    \ - (b.c - a.c) * (c.r - a.r)) == A);\n          for (auto p : *v) {\n       \
    \     test(p.r >= 0 && p.r <= h && p.c >= 0 && p.c <= w);\n          }\n     \
    \   }\n      }\n    }\n  }\n  std::cout << count << \" independent grid comparisons\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/SwappedTransposeMatrixView.hpp
  - daily/algorithm/OrderedDigitFieldRoute.hpp
  - daily/algorithm/MirrorRowLetterSelection.hpp
  - daily/algorithm/UpwardActivationGridRoute.hpp
  - daily/algorithm/UnequalNeighborRankCanvas.hpp
  - daily/algorithm/NoMonochromeCornersPalette.hpp
  - daily/algorithm/SquareFullSideContactLimit.hpp
  - daily/algorithm/CrossDiagonalSwapLayout.hpp
  - daily/algorithm/BinaryRetilingCost.hpp
  - daily/algorithm/BoxLatticeTriangleArea.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_39.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_39.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_39.cpp
- /library/tests/sequence_grid2_39.cpp.html
title: tests/sequence_grid2_39.cpp
---
