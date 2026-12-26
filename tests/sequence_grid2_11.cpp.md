---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ClosedGridWalkCosts.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u683C\u5B50\u306E\u5404\u30BB\u30EB\u3078\u3061\
      \u3087\u3046\u3069K\u6B69\u3067\u623B\u308B\u6700\u5C0F\u79FB\u52D5\u8CBB"
  - icon: ':warning:'
    path: daily/algorithm/CornerCoasterTour.hpp
    title: "\u6B63\u5F97\u70B9\u306E\u683C\u5B50\u3092\u5DE6\u4E0A\u304B\u3089\u53F3\
      \u4E0B\u3078\u91CD\u8907\u306A\u3057\u3067\u5DE1\u308B\u6700\u5927\u5F97\u70B9\
      \u7D4C\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/DigitJumpBoard.hpp
    title: "\u8868\u793A\u3055\u308C\u305F\u6841\u3060\u3051\u8DF3\u3076\u76E4\u3067\
      \u505C\u6B62\u307E\u3067\u306E\u6700\u5927\u624B\u6570\u30FB\u7121\u9650\u6027\
      \u3092\u5224\u5B9A\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DualCoastDrainage.hpp
    title: "\u4E0B\u308A\u307E\u305F\u306F\u6C34\u5E73\u79FB\u52D5\u3067\u4E8C\u3064\
      \u306E\u6D77\u5CB8\u3078\u6D41\u308C\u51FA\u305B\u308B\u30BB\u30EB\u3092\u5217\
      \u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/FirstFitNotebookStickers.hpp
    title: "\u56DE\u8EE2\u9806\u30FB\u4F4D\u7F6E\u9806\u3092\u5B88\u3063\u3066\u629C\
      \u304D\u578B\u30B7\u30FC\u30EB\u3092\u9806\u306B\u8CBC\u308B"
  - icon: ':warning:'
    path: daily/algorithm/KnightSurvivalProbability.hpp
    title: "\u5404\u624B\u30678\u65B9\u5411\u3092\u7B49\u78BA\u7387\u306B\u9078\u3076\
      \u30CA\u30A4\u30C8\u304C\u76E4\u4E0A\u306B\u7559\u307E\u308B\u78BA\u7387"
  - icon: ':warning:'
    path: daily/algorithm/NumberedChessTour.hpp
    title: "\u756A\u53F7\u9806\u306B\u5168\u30DE\u30B9\u3092\u5DE1\u308B\u30C1\u30A7\
      \u30B9\u99D2\u306E\u6700\u5C11\u624B\u6570\u30FB\u99D2\u66FF\u3048\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PostmanAltitudeBand.hpp
    title: "\u51FA\u767A\u70B9\u304B\u3089\u5168\u5BB6\u3092\u8A2A\u554F\u3067\u304D\
      \u308B\u6700\u3082\u72ED\u3044\u6A19\u9AD8\u5E2F\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TracedFenceGates.hpp
    title: "\u6B69\u3044\u3066\u5F35\u3063\u305F\u683C\u5B50\u8FBA\u306E\u67F5\u304C\
      \u56F2\u3046\u90E8\u5C4B\u306E\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoBreedPasture.hpp
    title: "\u540C\u4E00\u30E9\u30D9\u30EB\u307E\u305F\u306F\u3061\u3087\u3046\u3069\
      \u4E8C\u7A2E\u306E\u30E9\u30D9\u30EB\u304B\u3089\u306A\u308B\u6700\u5927\u9023\
      \u7D50\u9818\u57DF"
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
    \ daily/algorithm/ClosedGridWalkCosts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/ClosedGridWalkCosts.hpp\"\n#include \"../daily/algorithm/CornerCoasterTour.hpp\"\
    \n#include \"../daily/algorithm/DigitJumpBoard.hpp\"\n#include \"../daily/algorithm/FirstFitNotebookStickers.hpp\"\
    \n#include \"../daily/algorithm/NumberedChessTour.hpp\"\n#include \"../daily/algorithm/PostmanAltitudeBand.hpp\"\
    \n#include \"../daily/algorithm/TracedFenceGates.hpp\"\n#include \"../daily/algorithm/TwoBreedPasture.hpp\"\
    \n#include \"../daily/algorithm/DualCoastDrainage.hpp\"\n#include \"../daily/algorithm/KnightSurvivalProbability.hpp\"\
    \n#include <array>\n#include <cmath>\n#include <iostream>\n#include <numeric>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily::board;\nnamespace\
    \ {\nint ct = 0;\nvoid ck(bool ok) {\n  ++ct;\n  if (!ok) {\n    throw std::runtime_error(\"\
    check \" + std::to_string(ct));\n  }\n}\nstd::mt19937 rg(143748);\nint pick(int\
    \ m) { return rg() % m; }\nconstexpr int dy[] = {-1, 0, 1, 0}, dx[] = {0, 1, 0,\
    \ -1};\nlong long coaster_best(const Matrix &a, int v, unsigned seen) {\n  int\
    \ h = a.size(), w = a[0].size();\n  if (v == h * w - 1) {\n    return a.back().back();\n\
    \  }\n  long long best = -1000000;\n  for (int d = 0; d < 4; ++d) {\n    int r\
    \ = v / w + dy[d], c = v % w + dx[d], u = r * w + c;\n    if (r >= 0 && r < h\
    \ && c >= 0 && c < w && !(seen >> u & 1u)) {\n      best = std::max(best, coaster_best(a,\
    \ u, seen | 1u << u));\n    }\n  }\n  return best + a[v / w][v % w];\n}\nlong\
    \ long replay(const Matrix &a, const CornerCoaster &t) {\n  int r = 0, c = 0,\
    \ h = a.size(), w = a[0].size();\n  std::set<std::pair<int, int>> seen{{0, 0}};\n\
    \  long long sum = a[0][0];\n  for (char ch : t.moves) {\n    auto d = std::string(\"\
    URDL\").find(ch);\n    ck(d < 4);\n    r += dy[d];\n    c += dx[d];\n    ck(r\
    \ >= 0 && c >= 0 && r < h && c < w && seen.emplace(r, c).second);\n    sum +=\
    \ a[r][c];\n  }\n  ck(r == h - 1 && c == w - 1);\n  if (t.skipped) {\n    ck(!seen.contains({t.skipped->r,\
    \ t.skipped->c}));\n  }\n  return sum;\n}\nstd::optional<int> digits(const Bits\
    \ &g, Cell s) {\n  int h = g.size(), w = g[0].size();\n  if (g[s.r][s.c] == 'H')\
    \ {\n    return 0;\n  }\n  std::vector<char> active(h * w);\n  bool inf = false;\n\
    \  auto f = [&](auto &&self, int v) -> int {\n    if (active[v]) {\n      inf\
    \ = true;\n      return 0;\n    }\n    if (inf) {\n      return 0;\n    }\n  \
    \  active[v] = 1;\n    int mx = 0;\n    for (int d = 0; d < 4; ++d) {\n      int\
    \ r = v / w + dy[d] * (g[v / w][v % w] - '0'), c = v % w + dx[d] * (g[v / w][v\
    \ % w] - '0');\n      if (r >= 0 && r < h && c >= 0 && c < w && g[r][c] != 'H')\
    \ {\n        mx = std::max(mx, self(self, r * w + c));\n      }\n    }\n    active[v]\
    \ = 0;\n    return mx + 1;\n  };\n  auto ans = f(f, s.r * w + s.c);\n  if (inf)\
    \ {\n    return std::nullopt;\n  }\n  return ans;\n}\nBits stickers(int h, int\
    \ w, const std::vector<Bits> &items) {\n  Bits out(h, std::string(w, '0'));\n\
    \  for (auto g : items) {\n    int a = g.size(), b = g[0].size();\n    bool used\
    \ = false;\n    for (int k = 0; k < 4 && !used; ++k) {\n      int H = k % 2 ?\
    \ b : a, W = k % 2 ? a : b;\n      for (int i = 0; i <= h - H && !used; ++i) {\n\
    \        for (int j = 0; j <= w - W && !used; ++j) {\n          Bits trial = out;\n\
    \          bool ok = true;\n          for (int y = 0; y < a; ++y) {\n        \
    \    for (int x = 0; x < b; ++x) {\n              if (g[y][x] == '1') {\n    \
    \            std::array<Cell, 4> p{\n                    {{y, x}, {x, a - 1 -\
    \ y}, {a - 1 - y, b - 1 - x}, {b - 1 - x, y}}};\n                auto t = p[k];\n\
    \                if (out[i + t.r][j + t.c] == '1') {\n                  ok = false;\n\
    \                }\n                trial[i + t.r][j + t.c] = '1';\n         \
    \     }\n            }\n          }\n          if (ok) {\n            used = true;\n\
    \            out.swap(trial);\n          }\n        }\n      }\n    }\n  }\n \
    \ return out;\n}\n// Unit-time layered BFS for lexicographic second objective,\
    \ including next needed label in every\n// state.\nstd::pair<int, int> chess(const\
    \ Matrix &a) {\n  int n = a.size(), s = n * n, start = 0;\n  for (int i = 0; i\
    \ < s; ++i) {\n    if (a[i / n][i % n] == 1) {\n      start = i;\n    }\n  }\n\
    \  if (s == 1) {\n    return {0, 0};\n  }\n  const int inf = 100000;\n  int states\
    \ = (s + 1) * s * 3;\n  std::vector<int> cur(states, inf), earliest(states, inf);\n\
    \  auto id = [&](int k, int p, int t) { return (k * s + p) * 3 + t; };\n  for\
    \ (int t = 0; t < 3; ++t) {\n    cur[id(1, start, t)] = 0;\n  }\n  for (int round\
    \ = 0; round < states; ++round) {\n    int best = inf;\n    std::vector<int> next(states,\
    \ inf);\n    for (int x = 0; x < states; ++x) {\n      if (cur[x] == inf) {\n\
    \        continue;\n      }\n      int k = x / 3 / s, p = x / 3 % s, t = x % 3;\n\
    \      if (k == s) {\n        best = std::min(best, cur[x]);\n        continue;\n\
    \      }\n      earliest[x] = round;\n      for (int u = 0; u < s; ++u) {\n  \
    \      int dr = std::abs(u / n - p / n), dc = std::abs(u % n - p % n);\n     \
    \   bool legal = (t == 0 ? (dr * dr + dc * dc == 5) : t == 1 ? dr == dc : dr *\
    \ dc == 0);\n        if (u != p && legal) {\n          int j = id(k + (a[u / n][u\
    \ % n] == k + 1), u, t);\n          if (earliest[j] > round) {\n            next[j]\
    \ = std::min(next[j], cur[x]);\n          }\n        }\n      }\n      for (int\
    \ z = 0; z < 3; ++z) {\n        int j = id(k, p, z);\n        if (z != t && earliest[j]\
    \ > round) {\n          next[j] = std::min(next[j], cur[x] + 1);\n        }\n\
    \      }\n    }\n    if (best < inf) {\n      return {round, best};\n    }\n \
    \   cur.swap(next);\n  }\n  throw std::logic_error(\"no tour\");\n}\nstd::vector<int>\
    \ floodband(const Matrix &a, int lo, int hi, int s) {\n  int h = a.size(), w =\
    \ a[0].size();\n  std::vector<int> on(h * w);\n  if (a[s / w][s % w] < lo || a[s\
    \ / w][s % w] > hi) {\n    return on;\n  }\n  on[s] = 1;\n  for (;;) {\n    auto\
    \ next = on;\n    for (int i = 0; i < h * w; ++i) {\n      if (!on[i]) {\n   \
    \     continue;\n      }\n      for (int j = 0; j < h * w; ++j) {\n        if\
    \ (std::abs(i / w - j / w) <= 1 && std::abs(i % w - j % w) <= 1 && a[j / w][j\
    \ % w] >= lo &&\n            a[j / w][j % w] <= hi) {\n          next[j] = 1;\n\
    \        }\n      }\n    }\n    if (next == on) {\n      return on;\n    }\n \
    \   on = next;\n  }\n}\nint gate_count(std::string path) {\n  int n = 4 * path.size()\
    \ + 5, r = n / 2, c = r;\n  Bits blocked(n, std::string(n, '0'));\n  blocked[r][c]\
    \ = '1';\n  for (char ch : path) {\n    int d = std::string(\"NESW\").find(ch);\n\
    \    for (int j = 0; j < 2; ++j) {\n      r += dy[d];\n      c += dx[d];\n   \
    \   blocked[r][c] = '1';\n    }\n  }\n  int components = 0;\n  for (int s = 0;\
    \ s < n * n; ++s) {\n    if (blocked[s / n][s % n] == '1') {\n      continue;\n\
    \    }\n    ++components;\n    std::vector<int> q{s};\n    blocked[s / n][s %\
    \ n] = '1';\n    for (std::size_t i = 0; i < q.size(); ++i) {\n      for (int\
    \ d = 0; d < 4; ++d) {\n        int y = q[i] / n + dy[d], x = q[i] % n + dx[d];\n\
    \        if (y >= 0 && x >= 0 && y < n && x < n && blocked[y][x] == '0') {\n \
    \         blocked[y][x] = '1';\n          q.push_back(y * n + x);\n        }\n\
    \      }\n    }\n  }\n  return components - 1;\n}\nPastureRegions past(const Matrix\
    \ &a) {\n  int h = a.size(), w = a[0].size();\n  std::set<int> labels;\n  for\
    \ (auto row : a) {\n    for (int v : row) {\n      labels.insert(v);\n    }\n\
    \  }\n  PastureRegions ans{};\n  for (int x : labels) {\n    for (int y : labels)\
    \ {\n      if (y < x) {\n        continue;\n      }\n      std::vector<bool> vis(h\
    \ * w);\n      for (int p = 0; p < h * w; ++p) {\n        if (vis[p] || (a[p /\
    \ w][p % w] != x && a[p / w][p % w] != y)) {\n          continue;\n        }\n\
    \        std::vector<int> q{p};\n        bool xs = false, ys = false;\n      \
    \  vis[p] = true;\n        for (std::size_t i = 0; i < q.size(); ++i) {\n    \
    \      int v = q[i], color = a[v / w][v % w];\n          xs |= color == x;\n \
    \         ys |= color == y;\n          for (int d = 0; d < 4; ++d) {\n       \
    \     int r = v / w + dy[d], c = v % w + dx[d];\n            if (r >= 0 && r <\
    \ h && c >= 0 && c < w && !vis[r * w + c] &&\n                (a[r][c] == x ||\
    \ a[r][c] == y)) {\n              vis[r * w + c] = true;\n              q.push_back(r\
    \ * w + c);\n            }\n          }\n        }\n        if (xs && ys) {\n\
    \          auto &z = x == y ? ans.one : ans.two;\n          z = std::max(z, (int)q.size());\n\
    \        }\n      }\n    }\n  }\n  return ans;\n}\n} // namespace\nint main()\
    \ {\n  for (int z = 0; z < 800; ++z) {\n    int h = 1 + pick(4), w = 1 + pick(4),\
    \ k = pick(9);\n    Matrix right(h, std::vector<std::int32_t>(w - 1)), down(h\
    \ - 1, std::vector<std::int32_t>(w));\n    for (auto g : {&right, &down}) {\n\
    \      for (auto &row : *g) {\n        for (auto &v : row) {\n          v = pick(10);\n\
    \        }\n      }\n    }\n    auto got = closed_grid_walk_costs(h, w, right,\
    \ down, k);\n    int inf = 100000;\n    for (int s = 0; s < h * w; ++s) {\n  \
    \    std::vector<int> dist(h * w, inf);\n      dist[s] = 0;\n      for (int t\
    \ = 0; t < k; ++t) {\n        std::vector<int> next(h * w, inf);\n        for\
    \ (int v = 0; v < h * w; ++v) {\n          for (int d = 0; d < 4; ++d) {\n   \
    \         int r = v / w + dy[d], c = v % w + dx[d];\n            if (r >= 0 &&\
    \ r < h && c >= 0 && c < w) {\n              int cost = d % 2 ? right[r][std::min(c,\
    \ v % w)] : down[std::min(r, v / w)][c];\n              next[r * w + c] = std::min(next[r\
    \ * w + c], dist[v] + cost);\n            }\n          }\n        }\n        dist.swap(next);\n\
    \      }\n      ck(got[s / w][s % w] == (dist[s] == inf ? -1 : dist[s]));\n  \
    \  }\n  }\n  for (int t = 0; t < 480; ++t) {\n    int h = 1 + pick(5), w = 1 +\
    \ pick(5);\n    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto &row\
    \ : a) {\n      for (auto &v : row) {\n        v = 1 + pick(10);\n      }\n  \
    \  }\n    auto v = corner_coaster_tour(a);\n    ck(replay(a, v) == v.score);\n\
    \    if (h * w <= 16) {\n      ck(v.score == coaster_best(a, 0, 1));\n    }\n\
    \  }\n  for (int s = 0; s < 729; ++s) {\n    Bits g(2, std::string(3, 'H'));\n\
    \    int code = s;\n    for (auto &row : g) {\n      for (auto &ch : row) {\n\
    \        ch = std::string(\"H12\")[code % 3];\n        code /= 3;\n      }\n \
    \   }\n    for (int i = 0; i < 6; ++i) {\n      ck(digit_jump_board(g, {i / 3,\
    \ i % 3}) == digits(g, {i / 3, i % 3}));\n    }\n  }\n  for (int it = 0; it <\
    \ 570; ++it) {\n    int h = 1 + pick(5), w = 1 + pick(5);\n    std::vector<Bits>\
    \ arr;\n    for (int k = pick(7); k; --k) {\n      int r = 1 + pick(3), c = 1\
    \ + pick(4);\n      Bits b(r, std::string(c, '0'));\n      for (auto &row : b)\
    \ {\n        for (auto &ch : row) {\n          ch += pick(2);\n        }\n   \
    \   }\n      b[pick(r)][pick(c)] = '1';\n      arr.push_back(b);\n    }\n    ck(stickers(h,\
    \ w, arr) == first_fit_notebook_stickers(h, w, arr).board);\n  }\n  for (int i\
    \ = 0; i < 100; ++i) {\n    int n = 1 + pick(3);\n    std::vector<int> line(n\
    \ * n);\n    std::iota(line.begin(), line.end(), 1);\n    std::shuffle(line.begin(),\
    \ line.end(), rg);\n    Matrix a(n, std::vector<std::int32_t>(n));\n    for (int\
    \ v = 0; v < n * n; ++v) {\n      a[v / n][v % n] = line[v];\n    }\n    ck(chess(a)\
    \ == numbered_chess_tour(a));\n  }\n  for (int i = 0; i < 380; ++i) {\n    int\
    \ h = 1 + pick(4), w = 1 + pick(4), s = pick(h * w);\n    Cell st{s / w, s % w};\n\
    \    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto &row : a) {\n \
    \     for (auto &v : row) {\n        v = pick(7) - 3;\n      }\n    }\n    std::vector<Cell>\
    \ homes;\n    for (int j = pick(6); j; --j) {\n      homes.push_back({pick(h),\
    \ pick(w)});\n    }\n    auto got = postman_altitude_band(a, st, homes);\n   \
    \ int best = 7;\n    for (int l = -3; l <= a[st.r][st.c]; ++l) {\n      for (int\
    \ u = a[st.r][st.c]; u <= 3; ++u) {\n        auto reach = floodband(a, l, u, s);\n\
    \        bool ok = true;\n        for (auto p : homes) {\n          ok &= reach[p.r\
    \ * w + p.c] != 0;\n        }\n        if (ok) {\n          best = std::min(best,\
    \ u - l);\n        }\n      }\n    }\n    ck(best == got.width);\n    auto reach\
    \ = floodband(a, got.low, got.high, s);\n    ck(reach[s]);\n    for (auto p :\
    \ homes) {\n      ck(reach[p.r * w + p.c]);\n    }\n    auto one = past(a), two\
    \ = two_breed_pasture(a);\n    ck(one.one == two.one && one.two == two.two);\n\
    \    auto co = dual_coast_drainage(a);\n    std::vector<Cell> direct;\n    for\
    \ (int id = 0; id < h * w; ++id) {\n      std::vector<int> q{id};\n      std::set<int>\
    \ vis{id};\n      bool X = false, Y = false;\n      for (std::size_t t = 0; t\
    \ < q.size(); ++t) {\n        int r = q[t] / w, c = q[t] % w;\n        X |= !r\
    \ || !c;\n        Y |= r == h - 1 || c == w - 1;\n        for (int d = 0; d <\
    \ 4; ++d) {\n          int y = r + dy[d], x = c + dx[d];\n          if (y >= 0\
    \ && x >= 0 && y < h && x < w && a[y][x] <= a[r][c] &&\n              vis.insert(y\
    \ * w + x).second) {\n            q.push_back(y * w + x);\n          }\n     \
    \   }\n      }\n      if (X && Y) {\n        direct.push_back({id / w, id % w});\n\
    \      }\n    }\n    ck(direct == co);\n  }\n  for (int i = 0; i < 320; ++i) {\n\
    \    std::string p;\n    for (int k = pick(15); k; --k) {\n      p += std::string(\"\
    NESW\")[pick(4)];\n    }\n    ck(traced_fence_gates(p) == static_cast<std::size_t>(gate_count(p)));\n\
    \  }\n  for (int h = 1; h <= 4; ++h) {\n    for (int w = 1; w <= 5; ++w) {\n \
    \     for (int i = 0; i < h * w; ++i) {\n        for (int k = 0; k <= 4; ++k)\
    \ {\n          auto count = [&](auto &&self, int r, int c, int n) -> int {\n \
    \           if (r < 0 || r >= h || c < 0 || c >= w) {\n              return 0;\n\
    \            }\n            if (!n) {\n              return 1;\n            }\n\
    \            int res = 0;\n            for (int y = -2; y <= 2; ++y) {\n     \
    \         for (int x = -2; x <= 2; ++x) {\n                if (std::abs(y) * std::abs(x)\
    \ == 2) {\n                  res += self(self, r + y, c + x, n - 1);\n       \
    \         }\n              }\n            }\n            return res;\n       \
    \   };\n          ck(knight_survival_probability(h, w, {i / w, i % w}, k) ==\n\
    \             std::ldexp(static_cast<long double>(count(count, i / w, i % w, k)),\
    \ -3 * k));\n        }\n      }\n    }\n  }\n  std::cout << ct << \" checks\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/ClosedGridWalkCosts.hpp
  - daily/algorithm/CornerCoasterTour.hpp
  - daily/algorithm/DigitJumpBoard.hpp
  - daily/algorithm/FirstFitNotebookStickers.hpp
  - daily/algorithm/NumberedChessTour.hpp
  - daily/algorithm/PostmanAltitudeBand.hpp
  - daily/algorithm/TracedFenceGates.hpp
  - daily/algorithm/TwoBreedPasture.hpp
  - daily/algorithm/DualCoastDrainage.hpp
  - daily/algorithm/KnightSurvivalProbability.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_11.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_11.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_11.cpp
- /library/tests/sequence_grid2_11.cpp.html
title: tests/sequence_grid2_11.cpp
---
