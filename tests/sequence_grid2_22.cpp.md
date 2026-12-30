---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DihedralStarClusters.hpp
    title: "\u56DB\u9023\u7D50\u6210\u5206\u306E\u4E8C\u9762\u4F53\u7FA4\u4F5C\u7528\
      \u30FB\u5E73\u884C\u79FB\u52D5\u306B\u3088\u308B\u5F62\u72B6\u5206\u985E"
  - icon: ':warning:'
    path: daily/algorithm/DownwardCascadeSelection.hpp
    title: "\u5DE6\u30FB\u53F3\u30FB\u4E0B\u65B9\u5411\u306E\u5230\u9054\u9589\u5305\
      \u306E\u524A\u9664\u306B\u3088\u308B\u6B8B\u5B58\u91CD\u307F\u548C\u6700\u5927\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/EqualLineDominoTouches.hpp
    title: "\u5168\u3066\u306E\u884C\u5217\u304C\u540C\u3058\u679A\u6570\u306E\u30C9\
      \u30DF\u30CE\u306B\u89E6\u308C\u308B\u914D\u7F6E\u3092\u69CB\u6210\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExactRightEdgeMaze.hpp
    title: "\u53F3\u4E0A\u3068\u53F3\u4E0B\u3092\u7D50\u3076 K \u9802\u70B9\u306E\u683C\
      \u5B50\u5358\u7D14\u8DEF\u306E\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/MonochromaticAxisSubsets.hpp
    title: "\u884C\u96C6\u5408\u3068\u5217\u96C6\u5408\u306E\u76F4\u7A4D\u3092\u5358\
      \u8272\u306B\u3057\u3066\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PlusSilhouetteCover.hpp
    title: "\u4E8C\u5024\u30BB\u30EB\u96C6\u5408\u3092\u5341\u5B57\u5F62\u306E\u548C\
      \u96C6\u5408\u3067\u8868\u3059\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/PrescribedLineMinorities.hpp
    title: "\u5168\u884C\u30FB\u5168\u5217\u3067 min(0 \u306E\u500B\u6570,1 \u306E\
      \u500B\u6570) \u3092\u6307\u5B9A\u3057\u305F\u4E8C\u5024\u884C\u5217\u69CB\u6210"
  - icon: ':warning:'
    path: daily/algorithm/SaddleFreeGridPermutations.hpp
    title: "\u884C\u6700\u5C0F\u304B\u3064\u5217\u6700\u5927\u306E\u30BB\u30EB\u304C\
      \u306A\u3044\u9806\u5217\u76E4\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SquaredNeighborLabelFill.hpp
    title: "\u65E2\u77E5\u306E\u5024\u3092\u4FDD\u3061\u96A3\u63A5\u5DEE\u306E\u4E8C\
      \u4E57\u548C\u304C\u6700\u5C0F\u306E\u30E9\u30D9\u30EB\u76E4\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/TargetSumRectangleCount.hpp
    title: "\u548C\u304C\u6307\u5B9A\u5024\u306B\u306A\u308B\u975E\u7A7A\u9577\u65B9\
      \u5F62\u3092\u6570\u3048\u308B"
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
    \ daily/algorithm/SquaredNeighborLabelFill.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/SquaredNeighborLabelFill.hpp\"\n#include \"\
    ../daily/algorithm/ExactRightEdgeMaze.hpp\"\n#include \"../daily/algorithm/TargetSumRectangleCount.hpp\"\
    \n#include \"../daily/algorithm/MonochromaticAxisSubsets.hpp\"\n#include \"../daily/algorithm/SaddleFreeGridPermutations.hpp\"\
    \n#include \"../daily/algorithm/PrescribedLineMinorities.hpp\"\n#include \"../daily/algorithm/EqualLineDominoTouches.hpp\"\
    \n#include \"../daily/algorithm/DownwardCascadeSelection.hpp\"\n#include \"../daily/algorithm/PlusSilhouetteCover.hpp\"\
    \n#include \"../daily/algorithm/DihedralStarClusters.hpp\"\n#include <iostream>\n\
    #include <random>\n#include <numeric>\n#include <set>\nusing namespace eez::daily::board;\n\
    namespace {\nint checks = 0;\nvoid ck(bool b) {\n  ++checks;\n  if (!b) {\n  \
    \  throw std::logic_error(\"case \" + std::to_string(checks));\n  }\n}\nstd::mt19937\
    \ gen(17722);\nint rnd(int n) { return gen() % n; }\nint energy(const Matrix &a)\
    \ {\n  int z = 0;\n  for (int i = 0; i < int(a.size()); ++i) {\n    for (int j\
    \ = 0; j < int(a[0].size()); ++j) {\n      if (i) {\n        z += (a[i][j] - a[i\
    \ - 1][j]) * (a[i][j] - a[i - 1][j]);\n      }\n      if (j) {\n        z += (a[i][j]\
    \ - a[i][j - 1]) * (a[i][j] - a[i][j - 1]);\n      }\n    }\n  }\n  return z;\n\
    }\nbool path(const std::vector<Cell> &a, int h, int w, int k) {\n  if (int(a.size())\
    \ != k || a.front() != Cell{0, w - 1} || a.back() != Cell{h - 1, w - 1}) {\n \
    \   return false;\n  }\n  std::set<std::pair<int, int>> visited;\n  for (int j\
    \ = 0; j < k; ++j) {\n    auto [r, c] = a[j];\n    if (r < 0 || r >= h || c <\
    \ 0 || c >= w || !visited.emplace(r, c).second) {\n      return false;\n    }\n\
    \    if (j && std::abs(r - a[j - 1].r) + std::abs(c - a[j - 1].c) != 1) {\n  \
    \    return false;\n    }\n  }\n  return true;\n}\nint cascade(const Bits &b)\
    \ {\n  int h = b.size(), w = b[0].size(), n = h * w, all = 0;\n  for (int i =\
    \ 0; i < n; ++i) {\n    if (b[i / w][i % w] != '#') {\n      all |= 1 << i;\n\
    \    }\n  }\n  std::set<int> seen{all};\n  std::vector<int> q{all};\n  int best\
    \ = 0;\n  for (std::size_t z = 0; z < q.size(); ++z) {\n    int mask = q[z], score\
    \ = 0;\n    for (int i = 0; i < n; ++i) {\n      if (mask >> i & 1) {\n      \
    \  score += b[i / w][i % w] == '+' ? 1 : -1;\n      }\n    }\n    best = std::max(best,\
    \ score);\n    for (int i = 0; i < n; ++i) {\n      if (mask >> i & 1) {\n   \
    \     int kill = 1 << i;\n        for (int t = 0; t < n; ++t) {\n          int\
    \ old = kill;\n          for (int v = 0; v < n; ++v) {\n            if (old >>\
    \ v & 1) {\n              for (int j = 0; j < n; ++j) {\n                if ((mask\
    \ >> j & 1) && j / w >= v / w &&\n                    std::abs(v / w - j / w)\
    \ + std::abs(v % w - j % w) == 1) {\n                  kill |= 1 << j;\n     \
    \           }\n              }\n            }\n          }\n          if (old\
    \ == kill) {\n            break;\n          }\n        }\n        int next = mask\
    \ & ~kill;\n        if (seen.insert(next).second) {\n          q.push_back(next);\n\
    \        }\n      }\n    }\n  }\n  return best;\n}\nusing Points = std::set<std::pair<int,\
    \ int>>;\nbool same(const Points &a, const Points &b) {\n  if (a.size() != b.size())\
    \ {\n    return false;\n  }\n  for (int sy : {-1, 1}) {\n    for (int sx : {-1,\
    \ 1}) {\n      for (bool transpose : {false, true}) {\n        auto loc = *a.begin();\n\
    \        int firstR = (transpose ? loc.second : loc.first) * sy,\n           \
    \ firstC = (transpose ? loc.first : loc.second) * sx;\n        for (auto [r, c]\
    \ : b) {\n          bool match = true;\n          for (auto [x, y] : a) {\n  \
    \          int p = (transpose ? y : x) * sy + r - firstR,\n                q =\
    \ (transpose ? x : y) * sx + c - firstC;\n            if (!b.contains({p, q}))\
    \ {\n              match = false;\n              break;\n            }\n     \
    \     }\n          if (match) {\n            return true;\n          }\n     \
    \   }\n      }\n    }\n  }\n  return false;\n}\n} // namespace\nint main() {\n\
    \  for (int it = 0; it < 460; ++it) {\n    int h = 1 + rnd(3), w = 1 + rnd(3),\
    \ k = 1 + rnd(4);\n    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto\
    \ &row : a) {\n      for (auto &x : row) {\n        x = rnd(5) < 2 ? 0 : 1 + rnd(k);\n\
    \      }\n    }\n    auto b = a;\n    auto f = [&](auto &&self, int i) -> int\
    \ {\n      if (i == h * w) {\n        return energy(b);\n      }\n      if (a[i\
    \ / w][i % w]) {\n        return self(self, i + 1);\n      }\n      int best =\
    \ 99999;\n      for (int x = 1; x <= k; ++x) {\n        b[i / w][i % w] = x;\n\
    \        best = std::min(best, self(self, i + 1));\n      }\n      return best;\n\
    \    };\n    auto [v, z] = squared_neighbor_label_fill(a, k);\n    ck(v == f(f,\
    \ 0) && v == energy(z));\n    for (int i = 0; i < h * w; ++i) {\n      ck(z[i\
    \ / w][i % w] >= 1 && z[i / w][i % w] <= k &&\n         (!a[i / w][i % w] || z[i\
    \ / w][i % w] == a[i / w][i % w]));\n    }\n  }\n  for (int h = 1; h <= 4; ++h)\
    \ {\n    for (int w = 1; w <= 4; ++w) {\n      int n = h * w;\n      std::set<int>\
    \ possible;\n      auto f = [&](auto &&self, int v, int used) -> void {\n    \
    \    if (v == n - 1) {\n          possible.insert(std::popcount(unsigned(used)));\n\
    \          return;\n        }\n        for (int j = 0; j < n; ++j) {\n       \
    \   if (!(used >> j & 1) && std::abs(v / w - j / w) + std::abs(v % w - j % w)\
    \ == 1) {\n            self(self, j, used | (1 << j));\n          }\n        }\n\
    \      };\n      f(f, w - 1, 1 << (w - 1));\n      for (int k = 0; k <= n + 1;\
    \ ++k) {\n        auto p = exact_right_edge_maze(h, w, k);\n        ck(bool(p)\
    \ == possible.contains(k) && (!p || path(*p, h, w, k)));\n      }\n    }\n  }\n\
    \  for (int h = 5; h <= 12; ++h) {\n    for (int w = 1; w <= 13; ++w) {\n    \
    \  for (int k = h; k <= h * w; k += 2) {\n        auto p = exact_right_edge_maze(h,\
    \ w, k);\n        ck(p && path(*p, h, w, k));\n      }\n    }\n  }\n  for (int\
    \ it = 0; it < 850; ++it) {\n    int h = 1 + rnd(5), w = 1 + rnd(5), k = rnd(20)\
    \ - 6;\n    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto &row : a)\
    \ {\n      for (auto &x : row) {\n        x = it % 2 ? rnd(5) : rnd(7) - 3;\n\
    \      }\n    }\n    int count = 0;\n    for (int r = 0; r < h; ++r) {\n     \
    \ for (int c = 0; c < w; ++c) {\n        for (int i = r; i < h; ++i) {\n     \
    \     for (int j = c; j < w; ++j) {\n            int sum = 0;\n            for\
    \ (int y = r; y <= i; ++y) {\n              for (int x = c; x <= j; ++x) {\n \
    \               sum += a[y][x];\n              }\n            }\n            count\
    \ += sum == k;\n          }\n        }\n      }\n    }\n    ck(target_sum_rectangle_count(a,\
    \ k) == unsigned(count));\n  }\n  ck(target_sum_rectangle_count({{-1}}, std::numeric_limits<std::int64_t>::min())\
    \ == 0);\n  for (int it = 0; it < 460; ++it) {\n    int h = 1 + rnd(5), w = 1\
    \ + rnd(5);\n    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto &row\
    \ : a) {\n      for (auto &x : row) {\n        x = rnd(5) - 2;\n      }\n    }\n\
    \    int best = 0;\n    for (int r = 1; r < 1 << h; ++r) {\n      for (int c =\
    \ 1; c < 1 << w; ++c) {\n        std::set<int> vals;\n        for (int i = 0;\
    \ i < h; ++i) {\n          for (int j = 0; j < w; ++j) {\n            if ((r >>\
    \ i & 1) && (c >> j & 1)) {\n              vals.insert(a[i][j]);\n           \
    \ }\n          }\n        }\n        if (vals.size() == 1) {\n          best =\
    \ std::max(best, std::popcount(unsigned(r)) * std::popcount(unsigned(c)));\n \
    \       }\n      }\n    }\n    auto p = monochromatic_axis_subsets(a);\n    ck(p\
    \ && p->area == best && int(p->rows.size() * p->columns.size()) == best);\n  \
    \  for (int i : p->rows) {\n      for (int j : p->columns) {\n        ck(a[i][j]\
    \ == p->value);\n      }\n    }\n  }\n  for (int h = 1; h <= 3; ++h) {\n    for\
    \ (int w = 1; w <= 4; ++w) {\n      if (h * w <= 8) {\n        int n = h * w;\n\
    \        std::vector<int> a(n);\n        std::iota(a.begin(), a.end(), 1);\n \
    \       int good = 0;\n        do {\n          bool ok = true;\n          for\
    \ (int i = 0; i < n; ++i) {\n            bool pass = false;\n            for (int\
    \ j = 0; j < n; ++j) {\n              if ((j % w == i % w && a[j] > a[i]) || (j\
    \ / w == i / w && a[j] < a[i])) {\n                pass = true;\n            \
    \  }\n            }\n            if (!pass) {\n              ok = false;\n   \
    \         }\n          }\n          good += ok;\n        } while (std::next_permutation(a.begin(),\
    \ a.end()));\n        ck(saddle_free_grid_permutations(h, w) == good);\n     \
    \ }\n    }\n  }\n  for (int h = 1; h <= 9; ++h) {\n    for (int w = 1; w <= 10;\
    \ ++w) {\n      for (int a = 0; a <= w / 2 + 1; ++a) {\n        for (int b = 0;\
    \ b <= h / 2 + 1; ++b) {\n          auto p = prescribed_line_minorities(h, w,\
    \ a, b);\n          bool yes = 2 * a <= w && 2 * b <= h;\n          ck(bool(p)\
    \ == yes);\n          if (!p) {\n            continue;\n          }\n        \
    \  for (auto &row : *p) {\n            int ones = std::count(row.begin(), row.end(),\
    \ '1');\n            ck(std::min(ones, w - ones) == a);\n          }\n       \
    \   for (int c = 0; c < w; ++c) {\n            int v = 0;\n            for (auto\
    \ &row : *p) {\n              v += row[c] == '1';\n            }\n           \
    \ ck(std::min(v, h - v) == b);\n          }\n        }\n      }\n    }\n  }\n\
    \  for (int n = 1; n <= 100; ++n) {\n    auto p = equal_line_domino_touches(n);\n\
    \    ck(bool(p) == (n >= 3));\n    if (!p) {\n      continue;\n    }\n    std::vector<std::set<int>>\
    \ row(n), col(n);\n    std::set<std::pair<int, int>> used;\n    for (int i = 0;\
    \ i < int(p->size()); ++i) {\n      auto [v, u] = (*p)[i];\n      ck(std::abs(v.r\
    \ - u.r) + std::abs(v.c - u.c) == 1);\n      for (Cell z : {v, u}) {\n       \
    \ ck(z.r >= 0 && z.r < n && z.c >= 0 && z.c < n && used.emplace(z.r, z.c).second);\n\
    \        row[z.r].insert(i);\n        col[z.c].insert(i);\n      }\n    }\n  \
    \  for (int j = 0; j < n; ++j) {\n      ck(row[j].size() == row[0].size() && col[j].size()\
    \ == row[0].size() && !row[j].empty());\n    }\n  }\n  for (int it = 0; it < 370;\
    \ ++it) {\n    int h = 1 + rnd(3), w = 1 + rnd(4);\n    Bits a(h, std::string(w,\
    \ '+'));\n    for (auto &row : a) {\n      for (auto &x : row) {\n        x =\
    \ \"+-#\"[rnd(3)];\n      }\n    }\n    auto [v, b] = downward_cascade_selection(a);\n\
    \    int score = 0;\n    for (int i = 0; i < h; ++i) {\n      for (int j = 0;\
    \ j < w; ++j) {\n        if (b[i][j] == '1') {\n          ck(a[i][j] != '#');\n\
    \          score += a[i][j] == '+' ? 1 : -1;\n          for (auto [r, c] : {std::pair{i\
    \ - 1, j}, std::pair{i, j - 1}, std::pair{i, j + 1}}) {\n            if (r >=\
    \ 0 && c >= 0 && c < w && a[r][c] != '#') {\n              ck(b[r][c] == '1');\n\
    \            }\n          }\n        }\n      }\n    }\n    ck(v == score && v\
    \ == cascade(a));\n  }\n  for (int h = 1; h <= 4; ++h) {\n    for (int w = 1;\
    \ w <= 4; ++w) {\n      int n = h * w;\n      std::set<int> unions{0};\n     \
    \ for (int r = 1; r < h - 1; ++r) {\n        for (int c = 1; c < w - 1; ++c) {\n\
    \          int m = (1 << (r * w + c)) | (1 << ((r - 1) * w + c)) | (1 << ((r +\
    \ 1) * w + c)) |\n                  (1 << (r * w + c - 1)) | (1 << (r * w + c\
    \ + 1));\n          auto old = unions;\n          for (int v : old) {\n      \
    \      unions.insert(v | m);\n          }\n        }\n      }\n      for (int\
    \ t = 0; t < 80; ++t) {\n        int m = gen() & ((1 << n) - 1);\n        if (t\
    \ % 2 == 0) {\n          m = *std::next(unions.begin(), rnd(unions.size()));\n\
    \        }\n        Bits b(h, std::string(w, '0'));\n        for (int i = 0; i\
    \ < n; ++i) {\n          b[i / w][i % w] += m >> i & 1;\n        }\n        auto\
    \ p = plus_silhouette_cover(b);\n        ck(bool(p) == unions.contains(m));\n\
    \        if (p) {\n          int cover = 0;\n          for (auto [v, d] : *p)\
    \ {\n            for (int k = -d; k <= d; ++k) {\n              cover |= 1 <<\
    \ (v.r * w + v.c + k);\n              cover |= 1 << ((v.r + k) * w + v.c);\n \
    \           }\n          }\n          ck(cover == m);\n        }\n      }\n  \
    \  }\n  }\n  for (int it = 0; it < 380; ++it) {\n    int h = 1 + rnd(7), w = 1\
    \ + rnd(7);\n    Bits b(h, std::string(w, '0'));\n    Points left;\n    for (int\
    \ i = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n        if (rnd(4)\
    \ == 0) {\n          b[i][j] = '1';\n          left.emplace(i, j);\n        }\n\
    \      }\n    }\n    auto a = dihedral_star_clusters(b);\n    std::vector<Points>\
    \ groups;\n    while (!left.empty()) {\n      Points c{*left.begin()};\n     \
    \ left.erase(left.begin());\n      for (;;) {\n        auto old = c;\n       \
    \ for (auto [r, x] : old) {\n          for (int y = r - 1; y <= r + 1; ++y) {\n\
    \            for (int j = x - 1; j <= x + 1; ++j) {\n              if (left.erase({y,\
    \ j})) {\n                c.emplace(y, j);\n              }\n            }\n \
    \         }\n        }\n        if (c == old) {\n          break;\n        }\n\
    \      }\n      int id = 1;\n      for (; id <= int(groups.size()); ++id) {\n\
    \        if (same(groups[id - 1], c)) {\n          break;\n        }\n      }\n\
    \      if (id > int(groups.size())) {\n        groups.push_back(c);\n      }\n\
    \      for (auto [r, x] : c) {\n        ck(a[r][x] == id);\n      }\n    }\n \
    \   for (int i = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n     \
    \   ck((a[i][j] == 0) == (b[i][j] == '0'));\n      }\n    }\n  }\n  std::cout\
    \ << checks << \" independent checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/SquaredNeighborLabelFill.hpp
  - daily/graph/MaxFlow.hpp
  - daily/algorithm/ExactRightEdgeMaze.hpp
  - daily/algorithm/TargetSumRectangleCount.hpp
  - daily/algorithm/MonochromaticAxisSubsets.hpp
  - daily/algorithm/SaddleFreeGridPermutations.hpp
  - daily/algorithm/PrescribedLineMinorities.hpp
  - daily/algorithm/EqualLineDominoTouches.hpp
  - daily/algorithm/DownwardCascadeSelection.hpp
  - daily/algorithm/PlusSilhouetteCover.hpp
  - daily/algorithm/DihedralStarClusters.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_22.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_22.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_22.cpp
- /library/tests/sequence_grid2_22.cpp.html
title: tests/sequence_grid2_22.cpp
---
