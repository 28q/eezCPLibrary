---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AllDirectionLabelPaths.hpp
    title: "\u53F3\u30FB\u4E0B\u30FB\u4E21\u65B9\u5411\u306E\u672A\u5B9A\u7FA9\u30BB\
      \u30EB\u306E\u88DC\u5B8C\u3068\u5358\u8ABF\u8DEF\u306E\u7D44\u6570"
  - icon: ':warning:'
    path: daily/algorithm/BitwiseMarginBoard.hpp
    title: "\u884C\u5217\u5225\u306EAND\u30FBOR\u76EE\u6A19\u306B\u4E00\u81F4\u3059\
      \u308B64\u30D3\u30C3\u30C8\u76E4\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ConnectedColorQuantities.hpp
    title: "\u6307\u5B9A\u500B\u6570\u306E\u5404\u8272\u3092\u9023\u7D50\u306B\u3057\
      \u3066\u76E4\u3092\u5857\u308A\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctMarginMaximumBoard.hpp
    title: "\u5168\u3066\u7570\u306A\u308B\u756A\u53F7\u3067\u6307\u5B9A\u3055\u308C\
      \u305F\u884C\u6700\u5927\u30FB\u5217\u6700\u5927\u3092\u5B9F\u73FE\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NonnegativeRowColumnSummands.hpp
    title: "\u5404\u30BB\u30EB\u3092\u975E\u8CA0\u306E\u884C\u5024\u3068\u5217\u5024\
      \u306E\u548C\u306B\u5206\u89E3\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NumberedCheckerRectangleSum.hpp
    title: "\u884C\u512A\u5148\u306E\u756A\u53F7\u76E4\u304B\u3089\u5E02\u677E\u6A21\
      \u69D8\u306B\u6B8B\u308B\u5024\u306E\u77E9\u5F62\u548C\u3092\u5F97\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicWordBoardWalk.hpp
    title: "\u6307\u5B9A\u8A9E\u3092\u7E70\u308A\u8FD4\u3057\u8AAD\u3080\u7D4C\u8DEF\
      \u3067\u7D42\u70B9\u306B\u7740\u304F"
  - icon: ':warning:'
    path: daily/algorithm/PinnedRegularBinaryBoard.hpp
    title: "\u5FC5\u9808\u306E1\u3092\u4FDD\u3061\u5168\u884C\u30FB\u5168\u5217\u306B\
      \u540C\u6570\u306E1\u3092\u7F6E\u304F"
  - icon: ':warning:'
    path: daily/algorithm/ToggleDoorMazeRoute.hpp
    title: "\u6307\u5B9A\u30BB\u30EB\u3067\u72B6\u614B\u30D3\u30C3\u30C8\u3092\u53CD\
      \u8EE2\u3059\u308B\u4E8C\u7A2E\u985E\u306E\u901A\u904E\u6761\u4EF6\u4ED8\u304D\
      \u683C\u5B50\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/TwoRowDominoColorings.hpp
    title: "\u6577\u304D\u8A70\u3081\u6E08\u307F\u4E8C\u6BB5\u30C9\u30DF\u30CE\u3092\
      \u96A3\u63A5\u7570\u8272\u306B\u5857\u308B"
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
    \ daily/algorithm/BitwiseMarginBoard.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/BitwiseMarginBoard.hpp\"\n#include \"../daily/algorithm/NonnegativeRowColumnSummands.hpp\"\
    \n#include \"../daily/algorithm/ConnectedColorQuantities.hpp\"\n#include \"../daily/algorithm/TwoRowDominoColorings.hpp\"\
    \n#include \"../daily/algorithm/PinnedRegularBinaryBoard.hpp\"\n#include \"../daily/algorithm/NumberedCheckerRectangleSum.hpp\"\
    \n#include \"../daily/algorithm/ToggleDoorMazeRoute.hpp\"\n#include \"../daily/algorithm/DistinctMarginMaximumBoard.hpp\"\
    \n#include \"../daily/algorithm/AllDirectionLabelPaths.hpp\"\n#include \"../daily/algorithm/PeriodicWordBoardWalk.hpp\"\
    \n#include <iostream>\n#include <numeric>\n#include <random>\n#include <set>\n\
    using namespace eez::daily::board;\nnamespace {\nint checks = 0;\nvoid ck(bool\
    \ b) {\n  ++checks;\n  if (!b) {\n    throw std::logic_error(\"case \" + std::to_string(checks));\n\
    \  }\n}\nstd::mt19937 gen(283434);\nint rnd(int n) { return gen() % n; }\nint\
    \ aggregate(const Bits &a, const std::string &ro, const std::string &co) {\n \
    \ int h = a.size(), w = a[0].size(), mask = 0;\n  for (int r = 0; r < h; ++r)\
    \ {\n    bool b = ro[r] == 'A';\n    for (int c = 0; c < w; ++c) {\n      b =\
    \ ro[r] == 'A' ? (b && a[r][c] == '1') : (b || a[r][c] == '1');\n    }\n    if\
    \ (b) {\n      mask |= 1 << r;\n    }\n  }\n  for (int c = 0; c < w; ++c) {\n\
    \    bool b = co[c] == 'A';\n    for (int r = 0; r < h; ++r) {\n      b = co[c]\
    \ == 'A' ? (b && a[r][c] == '1') : (b || a[r][c] == '1');\n    }\n    if (b) {\n\
    \      mask |= 1 << (h + c);\n    }\n  }\n  return mask;\n}\nint domino(const\
    \ std::string &v, int colors) {\n  std::vector<int> a, b;\n  int k = 0;\n  for\
    \ (char z : v) {\n    if (z == 'V') {\n      a.push_back(k);\n      b.push_back(k);\n\
    \      ++k;\n    } else {\n      a.insert(a.end(), 2, k);\n      b.insert(b.end(),\
    \ 2, k + 1);\n      k += 2;\n    }\n  }\n  std::set<std::pair<int, int>> e;\n\
    \  auto edge = [&](int i, int j) {\n    if (i != j) {\n      e.emplace(std::min(i,\
    \ j), std::max(i, j));\n    }\n  };\n  for (int j = 0; j < int(a.size()); ++j)\
    \ {\n    edge(a[j], b[j]);\n    if (j) {\n      edge(a[j - 1], a[j]);\n      edge(b[j\
    \ - 1], b[j]);\n    }\n  }\n  std::vector<int> c(k);\n  auto f = [&](auto &&self,\
    \ int i) -> int {\n    if (i == k) {\n      return 1;\n    }\n    int ways = 0;\n\
    \    for (int col = 0; col < colors; ++col) {\n      bool ok = true;\n      for\
    \ (auto [p, q] : e) {\n        if (q == i && c[p] == col) {\n          ok = false;\n\
    \        }\n      }\n      if (ok) {\n        c[i] = col;\n        ways += self(self,\
    \ i + 1);\n      }\n    }\n    return ways;\n  };\n  return f(f, 0);\n}\nint toggle(const\
    \ Bits &a) {\n  int h = a.size(), w = a[0].size();\n  using T = std::pair<int,\
    \ Bits>;\n  std::set<T> front, seen;\n  for (int i = 0; i < h * w; ++i) {\n  \
    \  if (a[i / w][i % w] == 'S') {\n      front.insert({i, a});\n    }\n  }\n  seen\
    \ = front;\n  for (int t = 0; !front.empty(); ++t) {\n    std::set<T> next;\n\
    \    for (auto [i, g] : front) {\n      if (g[i / w][i % w] == 'G') {\n      \
    \  return t;\n      }\n      for (int j = 0; j < h * w; ++j) {\n        if (std::abs(i\
    \ / w - j / w) + std::abs(i % w - j % w) == 1 && g[j / w][j % w] != 'x' &&\n \
    \           g[j / w][j % w] != '#') {\n          auto z = g;\n          if (g[j\
    \ / w][j % w] == '?') {\n            for (auto &row : z) {\n              for\
    \ (char &x : row) {\n                if (x == 'o') {\n                  x = 'x';\n\
    \                } else if (x == 'x') {\n                  x = 'o';\n        \
    \        }\n              }\n            }\n          }\n          T st{j, z};\n\
    \          if (seen.insert(st).second) {\n            next.insert(st);\n     \
    \     }\n        }\n      }\n    }\n    front.swap(next);\n  }\n  return -1;\n\
    }\nstd::pair<std::vector<int>, std::vector<int>> margins(const Matrix &a) {\n\
    \  int w = a[0].size();\n  std::vector<int> rows, cols(w);\n  for (auto &row :\
    \ a) {\n    rows.push_back(*std::max_element(row.begin(), row.end()));\n    for\
    \ (int j = 0; j < w; ++j) {\n      cols[j] = std::max(cols[j], row[j]);\n    }\n\
    \  }\n  return {rows, cols};\n}\nint label(Bits a) {\n  int h = a.size(), w =\
    \ a[0].size();\n  auto route = [&](auto &&self, int i, int j) -> int {\n    if\
    \ (i == h - 1 && j == w - 1) {\n      return 1;\n    }\n    int ans = 0;\n   \
    \ if (i + 1 < h && a[i][j] != 'R') {\n      ans += self(self, i + 1, j);\n   \
    \ }\n    if (j + 1 < w && a[i][j] != 'D') {\n      ans += self(self, i, j + 1);\n\
    \    }\n    return ans;\n  };\n  auto set = [&](auto &&self, int i) -> int {\n\
    \    if (i == h * w) {\n      return route(route, 0, 0);\n    }\n    auto &x =\
    \ a[i / w][i % w];\n    if (x != '?') {\n      return self(self, i + 1);\n   \
    \ }\n    int ans = 0;\n    for (char c : {'R', 'D', 'X'}) {\n      x = c;\n  \
    \    ans += self(self, i + 1);\n    }\n    x = '?';\n    return ans;\n  };\n \
    \ return set(set, 0);\n}\nint wordwalk(const Bits &a, const std::string &word,\
    \ Cell s, Cell t) {\n  int h = a.size(), w = a[0].size();\n  if (a[s.r][s.c] !=\
    \ word.front()) {\n    return -1;\n  }\n  std::set<int> cur{s.r * w + s.c};\n\
    \  for (int k = 0; k <= int(h * w * word.size()); ++k) {\n    if (cur.contains(t.r\
    \ * w + t.c)) {\n      return k;\n    }\n    std::set<int> next;\n    for (int\
    \ v : cur) {\n      for (int j = 0; j < h * w; ++j) {\n        if (std::abs(v\
    \ / w - j / w) + std::abs(v % w - j % w) == 1 &&\n            a[j / w][j % w]\
    \ == word[(k + 1) % word.size()]) {\n          next.insert(j);\n        }\n  \
    \    }\n    }\n    cur.swap(next);\n  }\n  return -1;\n}\n} // namespace\nint\
    \ main() {\n  for (int h = 1; h <= 2; ++h) {\n    for (int w = 1; w <= 3; ++w)\
    \ {\n      for (int ops = 0; ops < 1 << (h + w); ++ops) {\n        std::string\
    \ ro(h, 'A'), co(w, 'A');\n        for (int r = 0; r < h; ++r) {\n          if\
    \ (ops >> r & 1) {\n            ro[r] = 'O';\n          }\n        }\n       \
    \ for (int c = 0; c < w; ++c) {\n          if (ops >> (h + c) & 1) {\n       \
    \     co[c] = 'O';\n          }\n        }\n        std::set<int> possible;\n\
    \        Bits b(h, std::string(w, '0'));\n        for (int m = 0; m < 1 << (h\
    \ * w); ++m) {\n          for (int i = 0; i < h * w; ++i) {\n            b[i /\
    \ w][i % w] = char('0' + (m >> i & 1));\n          }\n          possible.insert(aggregate(b,\
    \ ro, co));\n        }\n        for (int want = 0; want < 1 << (h + w); ++want)\
    \ {\n          std::vector<std::uint64_t> r(h), c(w);\n          for (int i =\
    \ 0; i < h; ++i) {\n            r[i] = (want >> i & 1) ? ~std::uint64_t(0) : 0;\n\
    \          }\n          for (int j = 0; j < w; ++j) {\n            c[j] = (want\
    \ >> (h + j) & 1) ? ~std::uint64_t(0) : 0;\n          }\n          auto p = bitwise_margin_board(ro,\
    \ co, r, c);\n          ck(bool(p) == possible.contains(want));\n          if\
    \ (p) {\n            for (int k : {0, 17, 63}) {\n              for (int i = 0;\
    \ i < h * w; ++i) {\n                b[i / w][i % w] = char('0' + ((*p)[i / w][i\
    \ % w] >> k & 1));\n              }\n              ck(aggregate(b, ro, co) ==\
    \ want);\n            }\n          }\n        }\n      }\n    }\n  }\n  for (int\
    \ it = 0; it < 550; ++it) {\n    int h = 1 + rnd(4), w = 1 + rnd(4);\n    Matrix\
    \ a(h, std::vector<std::int32_t>(w));\n    for (auto &row : a) {\n      for (int\
    \ &z : row) {\n        z = rnd(7);\n      }\n    }\n    bool feasible = false;\n\
    \    for (int root = 0; root <= a[0][0]; ++root) {\n      bool yes = true;\n \
    \     for (int i = 0; i < h; ++i) {\n        for (int j = 0; j < w; ++j) {\n \
    \         int row = a[i][0] - (a[0][0] - root), col = a[0][j] - root;\n      \
    \    if (row < 0 || col < 0 || row + col != a[i][j]) {\n            yes = false;\n\
    \          }\n        }\n      }\n      feasible |= yes;\n    }\n    auto q =\
    \ nonnegative_row_column_summands(a);\n    ck(bool(q) == feasible);\n    if (q)\
    \ {\n      for (int i = 0; i < h; ++i) {\n        for (int j = 0; j < w; ++j)\
    \ {\n          ck(q->first[i] + q->second[j] == a[i][j]);\n        }\n      }\n\
    \    }\n  }\n  for (int it = 0; it < 350; ++it) {\n    int h = 1 + rnd(6), w =\
    \ 1 + rnd(6);\n    std::vector<int> f;\n    for (int left = h * w; left > 0;)\
    \ {\n      int k = 1 + rnd(left);\n      f.push_back(k);\n      left -= k;\n \
    \   }\n    auto a = connected_color_quantities(h, w, f);\n    for (int k = 0;\
    \ k < int(f.size()); ++k) {\n      std::set<int> s, front;\n      for (int i =\
    \ 0; i < h * w; ++i) {\n        if (a[i / w][i % w] == k + 1) {\n          s.insert(i);\n\
    \        }\n      }\n      ck(int(s.size()) == f[k]);\n      front.insert(*s.begin());\n\
    \      for (int t = 0; t < h * w; ++t) {\n        auto old = front;\n        for\
    \ (int x : old) {\n          for (int v : s) {\n            if (std::abs(v / w\
    \ - x / w) + std::abs(v % w - x % w) == 1) {\n              front.insert(v);\n\
    \            }\n          }\n        }\n        if (old == front) {\n        \
    \  break;\n        }\n      }\n      ck(s == front);\n    }\n  }\n  for (int len\
    \ = 0; len <= 4; ++len) {\n    for (int m = 0; m < 1 << len; ++m) {\n      std::string\
    \ b(len, 'V');\n      for (int j = 0; j < len; ++j) {\n        if (m >> j & 1)\
    \ {\n          b[j] = 'H';\n        }\n      }\n      for (int k = 0; k <= 4;\
    \ ++k) {\n        ck(two_row_domino_colorings(b, k, 1000000007) == unsigned(domino(b,\
    \ k)));\n      }\n    }\n  }\n  for (int n = 1; n <= 9; ++n) {\n    for (int k\
    \ = 0; k <= n; ++k) {\n      for (int it = 0; it < 20; ++it) {\n        std::vector<Cell>\
    \ pin;\n        for (int i = 0; i < k; ++i) {\n          pin.push_back({rnd(n),\
    \ rnd(n)});\n        }\n        auto a = pinned_regular_binary_board(n, k, pin);\n\
    \        std::set<std::pair<int, int>> v;\n        std::vector<int> r(n), c(n);\n\
    \        for (auto [y, x] : a) {\n          ++r.at(y);\n          ++c.at(x);\n\
    \          v.emplace(y, x);\n        }\n        ck(v.size() == a.size() && std::count(r.begin(),\
    \ r.end(), k) == n &&\n           std::count(c.begin(), c.end(), k) == n);\n \
    \       for (auto [y, x] : pin) {\n          ck(v.contains({y, x}));\n       \
    \ }\n      }\n    }\n  }\n  for (int it = 0; it < 1000; ++it) {\n    int w = 1\
    \ + rnd(9), t = rnd(13), b = t + rnd(17), l = rnd(w + 1), r = l + rnd(w - l +\
    \ 1),\n        p = 1 + rnd(300);\n    int z = 0;\n    for (int y = t; y < b; ++y)\
    \ {\n      for (int x = l; x < r; ++x) {\n        if ((x + y) % 2 == 0) {\n  \
    \        z += (y * w + x + 1);\n        }\n      }\n    }\n    ck(numbered_checker_rectangle_sum(w,\
    \ t, l, b, r, p) == unsigned(z % p));\n  }\n  auto U = std::numeric_limits<std::uint64_t>::max();\n\
    \  ck(numbered_checker_rectangle_sum(U, U - 1, 0, U, 1, 17) == ((U - 1) % 17 *\
    \ (U % 17) + 1) % 17);\n  for (int it = 0; it < 480; ++it) {\n    int h = 2 +\
    \ rnd(3), w = 2 + rnd(3);\n    Bits a(h, std::string(w, '.'));\n    for (auto\
    \ &row : a) {\n      for (char &c : row) {\n        c = \"?#.ox\"[rnd(5)];\n \
    \     }\n    }\n    a[0][0] = 'S';\n    a[h - 1][w - 1] = 'G';\n    ck(toggle_door_maze_route(a)\
    \ == toggle(a));\n  }\n  for (int h = 1; h <= 2; ++h) {\n    for (int w = 1; w\
    \ <= 3; ++w) {\n      int n = h * w;\n      std::vector<int> p(n);\n      std::iota(p.begin(),\
    \ p.end(), 1);\n      std::set<std::pair<std::vector<int>, std::vector<int>>>\
    \ ok;\n      do {\n        Matrix a(h, std::vector<std::int32_t>(w));\n      \
    \  for (int i = 0; i < n; ++i) {\n          a[i / w][i % w] = p[i];\n        }\n\
    \        ok.insert(margins(a));\n      } while (std::next_permutation(p.begin(),\
    \ p.end()));\n      for (int k = 0; k < 1100; ++k) {\n        std::vector<int>\
    \ r(h), c(w);\n        for (int &x : r) {\n          x = 1 + rnd(n);\n       \
    \ }\n        for (int &x : c) {\n          x = 1 + rnd(n);\n        }\n      \
    \  auto q = distinct_margin_maximum_board(r, c);\n        ck(bool(q) == ok.contains({r,\
    \ c}));\n        if (q) {\n          std::set<int> nums;\n          for (auto\
    \ &row : *q) {\n            nums.insert(row.begin(), row.end());\n          }\n\
    \          ck(nums.size() == std::size_t(n) && *nums.begin() == 1 && *nums.rbegin()\
    \ == n &&\n             margins(*q) == std::pair{r, c});\n        }\n      }\n\
    \    }\n  }\n  for (int it = 0; it < 460; ++it) {\n    int h = 1 + rnd(3), w =\
    \ 1 + rnd(3);\n    Bits a(h, std::string(w, '?'));\n    for (auto &row : a) {\n\
    \      for (char &x : row) {\n        x = \"?DRX\"[rnd(4)];\n      }\n    }\n\
    \    ck(all_direction_label_paths(a) == unsigned(label(a)));\n  }\n  for (int\
    \ it = 0; it < 600; ++it) {\n    int h = 1 + rnd(4), w = 1 + rnd(4), len = 1 +\
    \ rnd(5);\n    Bits b(h, std::string(w, 's'));\n    for (auto &row : b) {\n  \
    \    for (char &x : row) {\n        x = \"abc\"[rnd(3)];\n      }\n    }\n   \
    \ std::string v(len, 'a');\n    for (auto &x : v) {\n      x = \"abc\"[rnd(3)];\n\
    \    }\n    Cell s{rnd(h), rnd(w)}, g{rnd(h), rnd(w)};\n    ck(periodic_word_board_walk(b,\
    \ v, s, g) == wordwalk(b, v, s, g));\n  }\n  std::cout << checks << \" independent\
    \ checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/BitwiseMarginBoard.hpp
  - daily/algorithm/NonnegativeRowColumnSummands.hpp
  - daily/algorithm/ConnectedColorQuantities.hpp
  - daily/algorithm/TwoRowDominoColorings.hpp
  - daily/algorithm/PinnedRegularBinaryBoard.hpp
  - daily/algorithm/NumberedCheckerRectangleSum.hpp
  - daily/algorithm/ToggleDoorMazeRoute.hpp
  - daily/algorithm/DistinctMarginMaximumBoard.hpp
  - daily/algorithm/AllDirectionLabelPaths.hpp
  - daily/algorithm/PeriodicWordBoardWalk.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_21.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_21.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_21.cpp
- /library/tests/sequence_grid2_21.cpp.html
title: tests/sequence_grid2_21.cpp
---
