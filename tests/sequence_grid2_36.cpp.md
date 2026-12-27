---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AxisStrokeOverlapCount.hpp
    title: "\u6C34\u5E73\u30FB\u5782\u76F4\u7DDA\u5206\u306E\u3046\u30612\u672C\u4EE5\
      \u4E0A\u3067\u8986\u308F\u308C\u308B\u683C\u5B50\u70B9\u3092\u91CD\u8907\u306A\
      \u304F\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EmptyBandGalaxyDistances.hpp
    title: "\u7A7A\u306E\u884C\u30FB\u5217\u3092\u62E1\u5E45\u3057\u305F\u5F8C\u306E\
      \u5168\u70B9\u5BFE\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u548C\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ForestEdgeSightProfile.hpp
    title: "\u5916\u304B\u3089\u898B\u3048\u308B\u6728\u3068\u56DB\u65B9\u306E\u8996\
      \u8DDD\u96E2\u306E\u7A4D\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/InfiniteNeighborhoodImage.hpp
    title: "\u7121\u9650\u80CC\u666F\u304C\u53CD\u8EE2\u3059\u308B\u5834\u5408\u3082\
      \u542B\u3081\u3066\u8FD1\u508D\u753B\u50CF\u3092\u66F4\u65B0\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LatticeRopeTrace.hpp
    title: "\u982D\u3092\u4E00\u6B69\u305A\u3064\u52D5\u304B\u3059\u7D50\u3073\u76EE\
      \u5217\u306E\u672B\u5C3E\u8ECC\u8DE1\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PeriodicBlizzardCrossing.hpp
    title: "\u5468\u671F\u7684\u306B\u6D41\u308C\u308B\u5439\u96EA\u306E\u8C37\u3092\
      \u5F85\u6A5F\u3082\u4F7F\u3063\u3066\u6700\u901F\u3067\u6A2A\u65AD\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RockShelfSandFill.hpp
    title: "\u6BB5\u72B6\u306E\u5CA9\u306E\u9593\u3067\u7802\u3092\u4E00\u7C92\u305A\
      \u3064\u843D\u3068\u3057\u3001\u505C\u6B62\u307E\u3067\u306E\u5806\u7A4D\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RotatingPreferenceCrowd.hpp
    title: "\u79FB\u52D5\u5019\u88DC\u306E\u512A\u5148\u9806\u304C\u6BCE\u56DE\u56DE\
      \u308B\u7FA4\u96C6\u306E\u885D\u7A81\u56DE\u907F\u3092\u6A21\u64EC\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SchematicNumberContacts.hpp
    title: "\u56F3\u9762\u306E\u5404\u8A18\u53F7\u306B\u96A3\u63A5\u3059\u308B\u6A2A\
      \u66F8\u304D\u6570\u5024\u3092\u4E00\u5EA6\u305A\u3064\u5BFE\u5FDC\u3065\u3051\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/TransparentDotFolds.hpp
    title: "\u6307\u5B9A\u306E\u6298\u7DDA\u3067\u900F\u660E\u306A\u70B9\u7FA4\u3092\
      \u6298\u308A\u91CD\u306D\u308B"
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
    \ daily/algorithm/AxisStrokeOverlapCount.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "#include \"../daily/algorithm/AxisStrokeOverlapCount.hpp\"\n#include \"../daily/algorithm/TransparentDotFolds.hpp\"\
    \n#include \"../daily/algorithm/InfiniteNeighborhoodImage.hpp\"\n#include \"../daily/algorithm/ForestEdgeSightProfile.hpp\"\
    \n#include \"../daily/algorithm/LatticeRopeTrace.hpp\"\n#include \"../daily/algorithm/RockShelfSandFill.hpp\"\
    \n#include \"../daily/algorithm/RotatingPreferenceCrowd.hpp\"\n#include \"../daily/algorithm/PeriodicBlizzardCrossing.hpp\"\
    \n#include \"../daily/algorithm/SchematicNumberContacts.hpp\"\n#include \"../daily/algorithm/EmptyBandGalaxyDistances.hpp\"\
    \n#include <cassert>\n#include <iostream>\n#include <random>\nusing namespace\
    \ eez::daily::board;\nusing P = std::pair<int, int>;\nusing L = std::pair<std::int64_t,\
    \ std::int64_t>;\nint ck = 0;\nvoid test(bool b) {\n  assert(b);\n  ++ck;\n}\n\
    int main() {\n  std::mt19937 g(365998);\n  for (int t = 0; t < 4000; ++t) {\n\
    \    int n = g() % 15;\n    std::vector<std::array<int, 4>> s;\n    std::map<P,\
    \ int> coverage;\n    for (int i = 0; i < n; ++i) {\n      int x = int(g() % 11)\
    \ - 5, y = int(g() % 11) - 5, X = x, Y = y;\n      if (g() % 2) {\n        X =\
    \ int(g() % 11) - 5;\n      } else {\n        Y = int(g() % 11) - 5;\n      }\n\
    \      s.push_back({x, y, X, Y});\n      for (int r = std::min(y, Y); r <= std::max(y,\
    \ Y); ++r) {\n        for (int c = std::min(x, X); c <= std::max(x, X); ++c) {\n\
    \          ++coverage[{r, c}];\n        }\n      }\n    }\n    int twice = 0;\n\
    \    for (auto &v : coverage) {\n      twice += v.second >= 2;\n    }\n    test(axis_stroke_overlap_count(s)\
    \ == twice);\n  }\n  test(axis_stroke_overlap_count({{INT32_MIN, 0, INT32_MAX,\
    \ 0}, {INT32_MAX, 0, INT32_MIN, 0}}) ==\n       4294967296LL);\n  for (int t =\
    \ 0; t < 600; ++t) {\n    std::vector<Cell> p;\n    std::vector<L> v;\n    for\
    \ (int i = g() % 20; i--;) {\n      Cell c{int(g() % 15) - 7, int(g() % 15) -\
    \ 7};\n      p.push_back(c);\n      v.emplace_back(c.r, c.c);\n    }\n    std::vector<std::pair<char,\
    \ int>> f;\n    std::vector<std::size_t> n;\n    for (int i = g() % 8; i--;) {\n\
    \      char d = g() % 2 ? 'x' : 'y';\n      int k = int(g() % 11) - 5;\n     \
    \ f.emplace_back(d, k);\n      for (auto &[r, c] : v) {\n        auto &x = d ==\
    \ 'x' ? c : r;\n        if (x > k) {\n          x = k - (x - k);\n        }\n\
    \      }\n      std::set<L> u(v.begin(), v.end());\n      n.push_back(u.size());\n\
    \    }\n    auto z = transparent_dot_folds(p, f);\n    std::set<L> needed(v.begin(),\
    \ v.end());\n    test(z.counts == n && std::vector<L>(needed.begin(), needed.end())\
    \ == z.dots);\n  }\n  for (int k = 0; k < 130; ++k) {\n    std::string tbl(512,\
    \ '0');\n    for (auto &c : tbl) {\n      c = char('0' + g() % 2);\n    }\n  \
    \  bool initial = g() % 2;\n    int t = g() % 4;\n    std::vector<Cell> points;\n\
    \    for (int r = -1; r <= 1; ++r) {\n      for (int c = -1; c <= 1; ++c) {\n\
    \        if (g() % 2) {\n          points.push_back({r, c});\n        }\n    \
    \  }\n    }\n    std::map<P, bool> cells;\n    bool bg = initial;\n    for (auto\
    \ p : points) {\n      cells[{p.r, p.c}] = !bg;\n    }\n    for (int s = 0; s\
    \ < t; ++s) {\n      auto get = [&](int r, int c) {\n        auto it = cells.find({r,\
    \ c});\n        return it == cells.end() ? bg : it->second;\n      };\n      std::map<P,\
    \ bool> next;\n      for (int r = -6; r <= 6; ++r) {\n        for (int c = -6;\
    \ c <= 6; ++c) {\n          int idx = 0;\n          for (int y = -1; y <= 1; ++y)\
    \ {\n            for (int x = -1; x <= 1; ++x) {\n              idx = (idx <<\
    \ 1) | int(get(r + y, c + x));\n            }\n          }\n          next[{r,\
    \ c}] = tbl[idx] == '1';\n        }\n      }\n      bg = tbl[bg ? 511 : 0] ==\
    \ '1';\n      cells.swap(next);\n    }\n    std::set<L> exc;\n    for (auto &[p,\
    \ v] : cells) {\n      if (v != bg) {\n        exc.insert(p);\n      }\n    }\n\
    \    auto z = infinite_neighborhood_image(initial, points, tbl, t);\n    test(z.background\
    \ == bg && exc == z.exceptions);\n  }\n  for (int t = 0; t < 650; ++t) {\n   \
    \ int h = 1 + g() % 7, w = 1 + g() % 7;\n    Matrix a(h, std::vector<int>(w));\n\
    \    for (auto &r : a) {\n      for (auto &v : r) {\n        v = int(g() % 6)\
    \ - 3;\n      }\n    }\n    auto z = forest_edge_sight_profile(a);\n    int cnt\
    \ = 0;\n    std::uint64_t best = 0;\n    for (int r = 0; r < h; ++r) {\n     \
    \ for (int c = 0; c < w; ++c) {\n        bool any = false;\n        std::uint64_t\
    \ score = 1;\n        for (int d = 0; d < 4; ++d) {\n          int y = r, x =\
    \ c, dist = 0;\n          bool ray = true;\n          for (;;) {\n           \
    \ y += detail::dr[d];\n            x += detail::dc[d];\n            if (y < 0\
    \ || x < 0 || y >= h || x >= w) {\n              break;\n            }\n     \
    \       ++dist;\n            if (a[y][x] >= a[r][c]) {\n              ray = false;\n\
    \              break;\n            }\n          }\n          any |= ray;\n   \
    \       score *= dist;\n        }\n        cnt += any;\n        best = std::max(best,\
    \ score);\n        test(z.score[r][c] == score);\n      }\n    }\n    test(z.visible\
    \ == cnt && z.max_score == best);\n  }\n  for (int q = 0; q < 350; ++q) {\n  \
    \  int n = 1 + g() % 8;\n    std::vector<Cell> rope(n, Cell{0, 0});\n    std::set<P>\
    \ tail{{0, 0}};\n    std::vector<std::pair<char, int>> cmd;\n    for (int j =\
    \ g() % 10; j--;) {\n      int d = g() % 4, m = g() % 9;\n      cmd.emplace_back(\"\
    URDL\"[d], m);\n      for (int t = 0; t < m; ++t) {\n        rope[0].r += detail::dr[d];\n\
    \        rope[0].c += detail::dc[d];\n        for (int i = 1; i < n; ++i) {\n\
    \          auto v = rope[i], p = rope[i - 1];\n          if (std::max(std::abs(v.r\
    \ - p.r), std::abs(v.c - p.c)) <= 1) {\n            continue;\n          }\n \
    \         int best = 100;\n          for (int r = v.r - 1; r <= v.r + 1; ++r)\
    \ {\n            for (int c = v.c - 1; c <= v.c + 1; ++c) {\n              int\
    \ s = (r - p.r) * (r - p.r) + (c - p.c) * (c - p.c);\n              if (s < best)\
    \ {\n                best = s;\n                rope[i] = {r, c};\n          \
    \    }\n            }\n          }\n        }\n        tail.emplace(rope.back().r,\
    \ rope.back().c);\n      }\n    }\n    auto z = lattice_rope_trace(n, cmd);\n\
    \    test(z.knots == rope && z.tail == tail);\n  }\n  for (int bits = 0; bits\
    \ < 512; ++bits) {\n    for (int floor = 0; floor < 2; ++floor) {\n      std::set<P>\
    \ rocks, blocked;\n      std::vector<std::vector<Cell>> lines;\n      int low\
    \ = 0;\n      for (int i = 0; i < 9; ++i) {\n        if (bits >> i & 1) {\n  \
    \        Cell p{1 + i / 3, i % 3 - 1};\n          lines.push_back({p});\n    \
    \      rocks.emplace(p.r, p.c);\n          low = std::max(low, p.r);\n       \
    \ }\n      }\n      blocked = rocks;\n      std::set<L> sand;\n      bool escaped\
    \ = false;\n      while (!blocked.count({0, 0}) && !escaped) {\n        int r\
    \ = 0, c = 0;\n        for (;;) {\n          int nr = r + 1;\n          if (!floor\
    \ && nr > low) {\n            escaped = true;\n            break;\n          }\n\
    \          bool go = false;\n          for (int nc : {c, c - 1, c + 1}) {\n  \
    \          if ((!floor || nr != low + 2) && !blocked.count({nr, nc})) {\n    \
    \          r = nr;\n              c = nc;\n              go = true;\n        \
    \      break;\n            }\n          }\n          if (!go) {\n            blocked.emplace(r,\
    \ c);\n            sand.emplace(r, c);\n            break;\n          }\n    \
    \    }\n      }\n      auto z = rock_shelf_sand_fill(lines, {0, 0}, floor);\n\
    \      test(z.escaped == escaped && z.sand == sand);\n    }\n  }\n  for (int bits\
    \ = 0; bits < 512; ++bits) {\n    std::vector<Cell> p;\n    std::set<P> a;\n \
    \   for (int i = 0; i < 9; ++i) {\n      if (bits >> i & 1) {\n        p.push_back({i\
    \ / 3, i % 3});\n        a.emplace(i / 3, i % 3);\n      }\n    }\n    int T =\
    \ bits % 7;\n    std::optional<int> first;\n    for (int t = 0; t < T; ++t) {\n\
    \      std::vector<P> src(a.begin(), a.end()), dest = src;\n      for (int i =\
    \ 0; i < int(src.size()); ++i) {\n        auto [r, c] = src[i];\n        if (std::none_of(src.begin(),\
    \ src.end(), [&](P q) {\n              return q != src[i] && std::max(std::abs(q.first\
    \ - r), std::abs(q.second - c)) <= 1;\n            })) {\n          continue;\n\
    \        }\n        for (int j = 0; j < 4; ++j) {\n          int d = (t + j) %\
    \ 4;\n          bool clear = true;\n          for (auto [y, x] : src) {\n    \
    \        if ((d == 0 && y == r - 1 && std::abs(x - c) <= 1) ||\n             \
    \   (d == 1 && y == r + 1 && std::abs(x - c) <= 1) ||\n                (d == 2\
    \ && x == c - 1 && std::abs(y - r) <= 1) ||\n                (d == 3 && x == c\
    \ + 1 && std::abs(y - r) <= 1)) {\n              clear = false;\n            }\n\
    \          }\n          if (clear) {\n            dest[i] = {r + (d == 1) - (d\
    \ == 0), c + (d == 3) - (d == 2)};\n            break;\n          }\n        }\n\
    \      }\n      std::set<P> b;\n      for (int i = 0; i < int(src.size()); ++i)\
    \ {\n        b.insert(std::count(dest.begin(), dest.end(), dest[i]) == 1 ? dest[i]\
    \ : src[i]);\n      }\n      if (b == a && !first) {\n        first = t + 1;\n\
    \      }\n      a.swap(b);\n    }\n    auto z = rotating_preference_crowd(p, T);\n\
    \    std::set<L> b(a.begin(), a.end());\n    test(z.points == b && first == z.first_rest);\n\
    \  }\n  for (int q = 0; q < 320; ++q) {\n    int h = 1 + g() % 3, w = 1 + g()\
    \ % 3, u = g() % w, b = g() % w, start = g() % 8;\n    bool rev = g() % 2;\n \
    \   std::vector<std::string> a(h + 2, std::string(w + 2, '#'));\n    a[0][u +\
    \ 1] = a[h + 1][b + 1] = '.';\n    struct Wind {\n      int r, c, d;\n    };\n\
    \    std::vector<Wind> wind;\n    for (int r = 0; r < h; ++r) {\n      for (int\
    \ c = 0; c < w; ++c) {\n        int d = g() % 8;\n        a[r + 1][c + 1] = d\
    \ < 4 ? \"^>v<\"[d] : '.';\n        if (d < 4) {\n          wind.push_back({r,\
    \ c, d});\n        }\n      }\n    }\n    int per = std::lcm(h, w);\n    std::vector<std::set<P>>\
    \ weather(per);\n    for (int i = 0; i < per; ++i) {\n      for (auto &v : wind)\
    \ {\n        weather[i].emplace(v.r, v.c);\n        v.r = (v.r + h + detail::dr[v.d])\
    \ % h;\n        v.c = (v.c + w + detail::dc[v.d]) % w;\n      }\n    }\n    P\
    \ p{-1, u}, end{h, b};\n    if (rev) {\n      std::swap(p, end);\n    }\n    std::set<P>\
    \ current{p};\n    std::optional<std::uint64_t> expected;\n    for (int step =\
    \ 1; step <= per * (h * w + 2); ++step) {\n      int time = start + step;\n  \
    \    std::set<P> next;\n      for (auto [r, c] : current) {\n        for (int\
    \ j = 0; j < 5; ++j) {\n          P y{r + (j < 4 ? detail::dr[j] : 0), c + (j\
    \ < 4 ? detail::dc[j] : 0)};\n          if (y == p || y == end ||\n          \
    \    (0 <= y.first && y.first < h && 0 <= y.second && y.second < w &&\n      \
    \         !weather[time % per].count(y))) {\n            next.insert(y);\n   \
    \       }\n        }\n      }\n      if (next.count(end)) {\n        expected\
    \ = time;\n        break;\n      }\n      current.swap(next);\n    }\n    test(periodic_blizzard_crossing(a,\
    \ start, rev) == expected);\n  }\n  for (int q = 0; q < 500; ++q) {\n    int h\
    \ = 1 + g() % 5, w = 1 + g() % 7;\n    std::vector<std::string> a(h, std::string(w,\
    \ '.'));\n    for (auto &r : a) {\n      for (char &c : r) {\n        c = \"..@*$012345\"\
    [g() % 11];\n      }\n    }\n    auto z = schematic_number_contacts(a);\n    std::map<P,\
    \ std::vector<int>> exp;\n    std::uint64_t sum = 0;\n    int id = 0;\n    for\
    \ (int r = 0; r < h; ++r) {\n      for (int l = 0; l < w;) {\n        auto isd\
    \ = [](char c) { return c >= '0' && c <= '9'; };\n        if (!isd(a[r][l])) {\n\
    \          ++l;\n          continue;\n        }\n        int j = l;\n        while\
    \ (j < w && isd(a[r][j])) {\n          ++j;\n        }\n        auto val = std::stoull(a[r].substr(l,\
    \ j - l));\n        auto n = z.numbers[id];\n        test(n.row == r && n.begin\
    \ == l && n.end == j && n.value == val);\n        std::set<P> adj;\n        for\
    \ (int c = l; c < j; ++c) {\n          for (int y = 0; y < h; ++y) {\n       \
    \     for (int x = 0; x < w; ++x) {\n              if (!isd(a[y][x]) && a[y][x]\
    \ != '.' && std::abs(y - r) <= 1 && std::abs(x - c) <= 1) {\n                adj.emplace(y,\
    \ x);\n              }\n            }\n          }\n        }\n        if (!adj.empty())\
    \ {\n          sum += val;\n        }\n        for (auto p : adj) {\n        \
    \  exp[p].push_back(id);\n        }\n        ++id;\n        l = j;\n      }\n\
    \    }\n    test(z.sum == sum && z.symbols == exp && int(z.numbers.size()) ==\
    \ id);\n    Bits bits(h, std::string(w, '0'));\n    for (auto &r : bits) {\n \
    \     for (auto &c : r) {\n        c = char('0' + g() % 2);\n      }\n    }\n\
    \    int f = 1 + g() % 6;\n    std::vector<P> v;\n    int y = 0;\n    for (int\
    \ r = 0; r < h; ++r) {\n      int x = 0;\n      for (int c = 0; c < w; ++c) {\n\
    \        bool nonempty = false;\n        for (int i = 0; i < h; ++i) {\n     \
    \     nonempty |= bits[i][c] == '1';\n        }\n        if (bits[r][c] == '1')\
    \ {\n          v.emplace_back(y, x);\n        }\n        x += nonempty ? 1 : f;\n\
    \      }\n      y += bits[r].find('1') == std::string::npos ? f : 1;\n    }\n\
    \    std::uint64_t tot = 0;\n    for (auto i = v.begin(); i != v.end(); ++i) {\n\
    \      for (auto j = v.begin(); j != i; ++j) {\n        tot += std::abs(i->first\
    \ - j->first) + std::abs(i->second - j->second);\n      }\n    }\n    test(empty_band_galaxy_distances(bits,\
    \ f) == tot);\n  }\n  std::cout << ck << \" independent grid comparisons\\n\"\
    ;\n}\n"
  dependsOn:
  - daily/algorithm/AxisStrokeOverlapCount.hpp
  - daily/algorithm/TransparentDotFolds.hpp
  - daily/algorithm/InfiniteNeighborhoodImage.hpp
  - daily/algorithm/ForestEdgeSightProfile.hpp
  - daily/algorithm/LatticeRopeTrace.hpp
  - daily/algorithm/RockShelfSandFill.hpp
  - daily/algorithm/RotatingPreferenceCrowd.hpp
  - daily/algorithm/PeriodicBlizzardCrossing.hpp
  - daily/algorithm/SchematicNumberContacts.hpp
  - daily/algorithm/EmptyBandGalaxyDistances.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_36.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_36.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_36.cpp
- /library/tests/sequence_grid2_36.cpp.html
title: tests/sequence_grid2_36.cpp
---
