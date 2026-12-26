---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ColoredStackBoard.hpp
    title: "\u8272\u5E8A\u4E0A\u3067\u99D2\u306E\u4E0A\u306E\u5C71\u3092\u904B\u3073\
      \u521D\u3081\u30664\u6BB5\u306B\u306A\u308B\u624B\u756A\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ComponentScoreDie.hpp
    title: "\u30C0\u30A4\u30B9\u306E\u5E95\u9762\u3068\u7740\u5730\u70B9\u3092\u6BD4\
      \u8F03\u3057\u3066\u5411\u304D\u3092\u6C7A\u3081\u540C\u5024\u9818\u57DF\u306E\
      \u5F97\u70B9\u3092\u7A4D\u3080"
  - icon: ':warning:'
    path: daily/algorithm/FaceTurnCube.hpp
    title: "\u8272\u4ED8\u304D\u7ACB\u65B9\u4F53\u306E\u6307\u793A\u3055\u308C\u305F\
      \u9762\u3060\u3051\u3092\u9806\u306B\u56DE\u8EE2\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LampFacingCoverage.hpp
    title: "\u6700\u59278\u706F\u306E\u76F4\u7DDA\u7167\u660E\u306E\u5411\u304D\u3092\
      \u9078\u3073\u6697\u3044\u30BB\u30EB\u3092\u6700\u5C0F\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LargestMagicPatch.hpp
    title: "\u7E26\u30FB\u6A2A\u30FB\u5BFE\u89D2\u306E\u548C\u304C\u5168\u3066\u7B49\
      \u3057\u3044\u6700\u5927\u306E\u6B63\u65B9\u5F62\u3092\u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/MoatLayoutTable.hpp
    title: "4\xD74\u306E\u6307\u5B9A\u30BB\u30EB\u3092\u3059\u3079\u3066\u56F2\u3080\
      \u5358\u7D14\u306A\u683C\u5B50\u591A\u89D2\u5F62\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonopoleMagnetComponents.hpp
    title: "\u78C1\u77F3\u3092\u901A\u305B\u308B\u884C\u5217\u306E\u9ED2\u533A\u9593\
      \u6761\u4EF6\u3092\u5224\u5B9A\u3057\u3066\u5FC5\u8981\u500B\u6570\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ParitySplitFireballs.hpp
    title: "\u30C8\u30FC\u30E9\u30B9\u4E0A\u3067\u540C\u7740\u3057\u305F\u7C92\u3092\
      \u65B9\u5411\u306E\u5076\u5947\u306B\u5FDC\u3058\u30664\u5206\u88C2\u3055\u305B\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/SpiralMarbleCascades.hpp
    title: "\u6E26\u5DFB\u304D\u72B6\u306E\u7389\u5217\u3092\u4E00\u65B9\u5411\u306B\
      \u629C\u304D\u9023\u9396\u6D88\u53BB\u30FB\u7FA4\u5909\u63DB\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeBarrierFlood.hpp
    title: "3\u500B\u306E\u58C1\u3067\u683C\u5B50\u306E\u6C34\u306E\u5E83\u304C\u308A\
      \u3092\u906E\u308A\u6B8B\u308B\u7A7A\u5730\u3092\u6700\u5927\u5316\u3059\u308B"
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
    \ daily/algorithm/FaceTurnCube.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/FaceTurnCube.hpp\"\n#include \"../daily/algorithm/ColoredStackBoard.hpp\"\
    \n#include \"../daily/algorithm/ParitySplitFireballs.hpp\"\n#include \"../daily/algorithm/LampFacingCoverage.hpp\"\
    \n#include \"../daily/algorithm/SpiralMarbleCascades.hpp\"\n#include \"../daily/algorithm/ComponentScoreDie.hpp\"\
    \n#include \"../daily/algorithm/MoatLayoutTable.hpp\"\n#include \"../daily/algorithm/LargestMagicPatch.hpp\"\
    \n#include \"../daily/algorithm/MonopoleMagnetComponents.hpp\"\n#include \"../daily/algorithm/ThreeBarrierFlood.hpp\"\
    \n#include <iostream>\n#include <numeric>\n#include <random>\n#include <set>\n\
    using namespace eez::daily::board;\nnamespace {\nint checks = 0;\nvoid eq(bool\
    \ ok) {\n  ++checks;\n  if (!ok) {\n    throw std::runtime_error(\"failed check\
    \ \" + std::to_string(checks));\n  }\n}\nstd::mt19937 rng(908114);\nint rnd(int\
    \ n) { return static_cast<int>(rng() % n); }\nconstexpr int DY[] = {-1, 0, 1,\
    \ 0}, DX[] = {0, 1, 0, -1};\nint magic(const Matrix &a) {\n  int h = a.size(),\
    \ w = a[0].size(), mx = 0;\n  for (int r = 0; r < h; ++r) {\n    for (int c =\
    \ 0; c < w; ++c) {\n      for (int k = 1; r + k <= h && c + k <= w; ++k) {\n \
    \       std::set<long long> s;\n        long long p = 0, q = 0;\n        for (int\
    \ i = 0; i < k; ++i) {\n          long long x = 0, y = 0;\n          for (int\
    \ j = 0; j < k; ++j) {\n            x += a[r + i][c + j];\n            y += a[r\
    \ + j][c + i];\n          }\n          s.insert(x);\n          s.insert(y);\n\
    \          p += a[r + i][c + i];\n          q += a[r + i][c + k - 1 - i];\n  \
    \      }\n        s.insert(p);\n        s.insert(q);\n        if (s.size() ==\
    \ 1) {\n          mx = std::max(mx, k);\n        }\n      }\n    }\n  }\n  return\
    \ mx;\n}\nint flood(Matrix a) {\n  int h = a.size(), w = a[0].size();\n  for (;;)\
    \ {\n    auto b = a;\n    for (int y = 0; y < h; ++y) {\n      for (int x = 0;\
    \ x < w; ++x) {\n        if (a[y][x] == 0) {\n          for (int d = 0; d < 4;\
    \ ++d) {\n            int r = y + DY[d], c = x + DX[d];\n            if (r >=\
    \ 0 && c >= 0 && r < h && c < w && a[r][c] == 2) {\n              b[y][x] = 2;\n\
    \            }\n          }\n        }\n      }\n    }\n    if (a == b) {\n  \
    \    break;\n    }\n    a = b;\n  }\n  int ret = 0;\n  for (auto const &row :\
    \ a) {\n    ret += std::count(row.begin(), row.end(), 0);\n  }\n  return ret;\n\
    }\nint lab(const Matrix &a) {\n  int h = a.size(), w = a[0].size(), best = -1;\n\
    \  for (int i = 0; i < h * w; ++i) {\n    for (int j = 0; j < i; ++j) {\n    \
    \  for (int k = 0; k < j; ++k) {\n        auto b = a;\n        bool ok = true;\n\
    \        for (int v : {i, j, k}) {\n          if (b[v / w][v % w]) {\n       \
    \     ok = false;\n          }\n          b[v / w][v % w] = 1;\n        }\n  \
    \      if (ok) {\n          best = std::max(best, flood(b));\n        }\n    \
    \  }\n    }\n  }\n  return best;\n}\nstd::optional<int> magnet(const Bits &g)\
    \ {\n  int h = g.size(), w = g[0].size();\n  auto seg = [](auto v) {\n    auto\
    \ a = std::find(v.begin(), v.end(), '1');\n    if (a == v.end()) {\n      return\
    \ 0;\n    }\n    auto z = std::find(a, v.end(), '0');\n    return std::find(z,\
    \ v.end(), '1') == v.end() ? 1 : 2;\n  };\n  bool x = false, y = false;\n  for\
    \ (auto row : g) {\n    auto s = seg(row);\n    if (s == 2) {\n      return std::nullopt;\n\
    \    }\n    x |= !s;\n  }\n  for (int c = 0; c < w; ++c) {\n    std::string col;\n\
    \    for (auto row : g) {\n      col += row[c];\n    }\n    auto s = seg(col);\n\
    \    if (s == 2) {\n      return std::nullopt;\n    }\n    y |= !s;\n  }\n  if\
    \ (x != y) {\n    return std::nullopt;\n  }\n  std::vector<int> label(h * w);\n\
    \  for (int i = 0; i < h * w; ++i) {\n    label[i] = i;\n  }\n  for (int v = 0;\
    \ v < h * w; ++v) {\n    if (g[v / w][v % w] == '0') {\n      continue;\n    }\n\
    \    for (int u = v + 1; u < h * w; ++u) {\n      if (g[u / w][u % w] == '1' &&\
    \ std::abs(v / w - u / w) + std::abs(v % w - u % w) == 1) {\n        auto a =\
    \ label[v], b = label[u];\n        std::replace(label.begin(), label.end(), b,\
    \ a);\n      }\n    }\n  }\n  std::set<int> seen;\n  for (int i = 0; i < h * w;\
    \ ++i) {\n    if (g[i / w][i % w] == '1') {\n      seen.insert(label[i]);\n  \
    \  }\n  }\n  return static_cast<int>(seen.size());\n}\n// Count boundary cycles\
    \ on lattice vertices, not primal/complement cell flood filling.\nbool moat_ok(unsigned\
    \ m) {\n  std::array<unsigned, 25> nbr{};\n  auto edge = [&](int a, int b) {\n\
    \    nbr[a] ^= 1u << b;\n    nbr[b] ^= 1u << a;\n  };\n  for (int i = 0; i < 16;\
    \ ++i) {\n    if (m >> i & 1) {\n      int p = i / 4 * 5 + i % 4;\n      edge(p,\
    \ p + 1);\n      edge(p, p + 5);\n      edge(p + 1, p + 6);\n      edge(p + 5,\
    \ p + 6);\n    }\n  }\n  unsigned alive = 0;\n  for (int i = 0; i < 25; ++i) {\n\
    \    if (nbr[i]) {\n      if (std::popcount(nbr[i]) != 2) {\n        return false;\n\
    \      }\n      alive |= 1u << i;\n    }\n  }\n  if (!alive) {\n    return false;\n\
    \  }\n  int start = std::countr_zero(alive), v = start, old = -1;\n  unsigned\
    \ visited = 0;\n  do {\n    visited |= 1u << v;\n    unsigned next = nbr[v];\n\
    \    if (old >= 0) {\n      next &= ~(1u << old);\n    }\n    old = v;\n    v\
    \ = std::countr_zero(next);\n  } while (v != start);\n  return alive == visited;\n\
    }\nint lamps(const Matrix &a, const std::vector<int> &turns) {\n  int h = a.size(),\
    \ w = a[0].size(), ans = 0, which = 0;\n  Matrix index = a;\n  for (int r = 0;\
    \ r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if (a[r][c] >= 1 &&\
    \ a[r][c] <= 5) {\n        index[r][c] = which++;\n      }\n    }\n  }\n  std::array<std::set<int>,\
    \ 6> rays{{{}, {0}, {0, 2}, {0, 1}, {0, 1, 2}, {0, 1, 2, 3}}};\n  for (int r =\
    \ 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if (a[r][c]) {\n\
    \        continue;\n      }\n      bool lit = false;\n      for (int d = 0; d\
    \ < 4; ++d) {\n        for (int y = r + DY[d], x = c + DX[d]; y >= 0 && x >= 0\
    \ && y < h && x < w && a[y][x] != 6;\n             y += DY[d], x += DX[d]) {\n\
    \          int t = a[y][x];\n          if (t && rays[t].contains((d + 6 - turns[index[y][x]])\
    \ % 4)) {\n            lit = true;\n          }\n        }\n      }\n      ans\
    \ += !lit;\n    }\n  }\n  return ans;\n}\nstd::vector<ToroidBall> particles(int\
    \ n, std::vector<ToroidBall> b, int k) {\n  constexpr int ry[] = {-1, -1, 0, 1,\
    \ 1, 1, 0, -1}, cx[] = {0, 1, 1, 1, 0, -1, -1, -1};\n  while (k--) {\n    for\
    \ (auto &f : b) {\n      for (int t = 0; t < f.speed; ++t) {\n        f.at.r =\
    \ (f.at.r + n + ry[f.direction]) % n;\n        f.at.c = (f.at.c + n + cx[f.direction])\
    \ % n;\n      }\n    }\n    std::vector<ToroidBall> z;\n    for (int r = 0; r\
    \ < n; ++r) {\n      for (int c = 0; c < n; ++c) {\n        std::vector<ToroidBall>\
    \ g;\n        for (auto f : b) {\n          if (f.at == Cell{r, c}) {\n      \
    \      g.push_back(f);\n          }\n        }\n        if (g.size() == 1) {\n\
    \          z.push_back(g[0]);\n        } else if (!g.empty()) {\n          int\
    \ mass = 0, s = 0;\n          std::set<int> par;\n          for (auto f : g) {\n\
    \            mass += f.mass;\n            s += f.speed;\n            par.insert(f.direction\
    \ % 2);\n          }\n          if (mass / 5) {\n            for (int d = par.size()\
    \ - 1; d < 8; d += 2) {\n              z.push_back({{r, c}, mass / 5, s / static_cast<int>(g.size()),\
    \ d});\n            }\n          }\n        }\n      }\n    }\n    b.swap(z);\n\
    \  }\n  return b;\n}\nstd::optional<std::pair<int, int>> tower(const Matrix &a,\
    \ std::vector<StackPawn> p, int R) {\n  int h = a.size(), w = a[0].size(), n =\
    \ p.size();\n  std::vector<int> z(n, 0);\n  for (int turn = 1; turn <= R; ++turn)\
    \ {\n    for (int k = 0; k < n; ++k) {\n      auto at = p[k].at;\n      Cell to;\n\
    \      int d = p[k].direction;\n      auto pos = [&](int t) { return Cell{at.r\
    \ + DY[t], at.c + DX[t]}; };\n      auto bad = [&](Cell x) {\n        return x.r\
    \ < 0 || x.c < 0 || x.r >= h || x.c >= w || a[x.r][x.c] == 2;\n      };\n    \
    \  to = pos(d);\n      if (bad(to)) {\n        d = (d + 2) % 4;\n        p[k].direction\
    \ = d;\n        to = pos(d);\n      }\n      if (bad(to)) {\n        continue;\n\
    \      }\n      int top = 0, hi = z[k];\n      for (int j = 0; j < n; ++j) {\n\
    \        if (p[j].at == to) {\n          top = std::max(top, z[j] + 1);\n    \
    \    }\n        if (p[j].at == at) {\n          hi = std::max(hi, z[j]);\n   \
    \     }\n      }\n      int base = z[k];\n      for (int j = 0; j < n; ++j) {\n\
    \        if (p[j].at == at && z[j] >= base) {\n          p[j].at = to;\n     \
    \     z[j] = top + (a[to.r][to.c] == 1 ? hi - z[j] : z[j] - base);\n        }\n\
    \      }\n      if (top + hi - base + 1 >= 4) {\n        return std::pair{turn,\
    \ k};\n      }\n    }\n  }\n  return std::nullopt;\n}\nDieComponentTour literal_die(const\
    \ Matrix &a, int steps) {\n  int h = a.size(), w = a[0].size();\n  int t = 1,\
    \ b = 6, e = 3, l = 4, f = 5, n = 2, r = 0, c = 0, d = 1;\n  long long score =\
    \ 0;\n  while (steps--) {\n    int y = r + DY[d], x = c + DX[d];\n    if (y <\
    \ 0 || y >= h || x < 0 || x >= w) {\n      d = (d + 2) % 4;\n    }\n    r += DY[d];\n\
    \    c += DX[d];\n    auto A = t, B = b, E = e, L = l, F = f, N = n;\n    if (d\
    \ == 0) {\n      t = F;\n      b = N;\n      n = A;\n      f = B;\n    }\n   \
    \ if (d == 1) {\n      t = L;\n      b = E;\n      e = A;\n      l = B;\n    }\n\
    \    if (d == 2) {\n      t = N;\n      b = F;\n      n = B;\n      f = A;\n \
    \   }\n    if (d == 3) {\n      t = E;\n      b = L;\n      e = B;\n      l =\
    \ A;\n    }\n    std::set<std::pair<int, int>> vis{{r, c}};\n    for (;;) {\n\
    \      auto old = vis;\n      for (auto [i, j] : old) {\n        for (int dd =\
    \ 0; dd < 4; ++dd) {\n          int u = i + DY[dd], v = j + DX[dd];\n        \
    \  if (u >= 0 && u < h && v >= 0 && v < w && a[u][v] == a[r][c]) {\n         \
    \   vis.insert({u, v});\n          }\n        }\n      }\n      if (vis == old)\
    \ {\n        break;\n      }\n    }\n    score += static_cast<long long>(vis.size())\
    \ * a[r][c];\n    if (b > a[r][c]) {\n      d = (d + 1) % 4;\n    }\n    if (b\
    \ < a[r][c]) {\n      d = (d + 3) % 4;\n    }\n  }\n  return {score, {r, c}, d};\n\
    }\n} // namespace\nnamespace {\nMarbleCascade marble_ref(Matrix a, const std::vector<std::pair<int,\
    \ int>> &spells) {\n  int n = a.size(), m = n / 2;\n  MarbleCascade out;\n  std::vector<Cell>\
    \ path;\n  for (int radius = 1; radius <= m; ++radius) {\n    int r = m - radius\
    \ + 1, c = m - radius;\n    for (; r < m + radius; ++r) {\n      path.push_back({r,\
    \ c});\n    }\n    for (; c < m + radius; ++c) {\n      path.push_back({r, c});\n\
    \    }\n    for (; r > m - radius; --r) {\n      path.push_back({r, c});\n   \
    \ }\n    for (; c >= m - radius; --c) {\n      path.push_back({r, c});\n    }\n\
    \  }\n  for (auto [d, dist] : spells) {\n    for (int t = 1; t <= dist; ++t) {\n\
    \      a[m + t * DY[d]][m + t * DX[d]] = 0;\n    }\n    std::vector<int> line;\n\
    \    for (auto [r, c] : path) {\n      if (a[r][c]) {\n        line.push_back(a[r][c]);\n\
    \      }\n    }\n    for (;;) {\n      std::vector<bool> remove(line.size());\n\
    \      for (std::size_t i = 0; i + 3 < line.size(); ++i) {\n        if (line[i]\
    \ == line[i + 1] && line[i] == line[i + 2] && line[i] == line[i + 3]) {\n    \
    \      std::fill(remove.begin() + i, remove.begin() + i + 4, true);\n        }\n\
    \      }\n      if (std::count(remove.begin(), remove.end(), true) == 0) {\n \
    \       break;\n      }\n      for (int i = static_cast<int>(line.size()) - 1;\
    \ i >= 0; --i) {\n        if (remove[i]) {\n          ++out.exploded[line[i]];\n\
    \          line.erase(line.begin() + i);\n        }\n      }\n    }\n    std::vector<std::pair<int,\
    \ int>> runs;\n    for (int x : line) {\n      if (runs.empty() || runs.back().second\
    \ != x) {\n        runs.emplace_back(0, x);\n      }\n      ++runs.back().first;\n\
    \    }\n    for (std::size_t i = 0; i < path.size(); ++i) {\n      auto [r, c]\
    \ = path[i];\n      a[r][c] = (i / 2 < runs.size() ? (i % 2 ? runs[i / 2].second\
    \ : runs[i / 2].first) : 0);\n    }\n  }\n  out.board = std::move(a);\n  return\
    \ out;\n}\n} // namespace\nint main() {\n  MoatLayoutTable mt;\n  std::vector<int>\
    \ counts(65536);\n  for (unsigned m = 1; m < 65536; ++m) {\n    if (moat_ok(m))\
    \ {\n      for (unsigned s = m;; s = (s - 1) & m) {\n        ++counts[s];\n  \
    \      if (s == 0) {\n          break;\n        }\n      }\n    }\n  }\n  for\
    \ (unsigned m = 0; m < 65536; ++m) {\n    eq(mt.count(m) == counts[m]);\n  }\n\
    \  for (int h = 1; h <= 3; ++h) {\n    for (int w = 1; w <= 4; ++w) {\n      for\
    \ (int m = 0; m < 1 << (h * w); ++m) {\n        Bits g(h, std::string(w, '0'));\n\
    \        for (int i = 0; i < h * w; ++i) {\n          g[i / w][i % w] += ((m >>\
    \ i) & 1);\n        }\n        eq(magnet(g) == monopole_magnet_components(g));\n\
    \      }\n    }\n  }\n  for (int it = 0; it < 1400; ++it) {\n    int h = 1 + rnd(5),\
    \ w = 1 + rnd(5);\n    Matrix a(h, std::vector<std::int32_t>(w));\n    for (auto\
    \ &row : a) {\n      for (auto &x : row) {\n        x = rnd(7) - 3;\n      }\n\
    \    }\n    auto t = largest_magic_patch(a);\n    eq(t.side == magic(a));\n  \
    \  Matrix pick(t.side, std::vector<std::int32_t>(t.side));\n    for (int r = 0;\
    \ r < t.side; ++r) {\n      for (int c = 0; c < t.side; ++c) {\n        pick[r][c]\
    \ = a[t.upper_left.r + r][t.upper_left.c + c];\n      }\n    }\n    eq(t.side\
    \ == magic(pick) &&\n       std::accumulate(pick.front().begin(), pick.front().end(),\
    \ std::int64_t(0)) == t.sum);\n  }\n  for (int it = 0; it < 380; ++it) {\n   \
    \ int h = 1 + rnd(3), w = 1 + rnd(4);\n    Matrix a(h, std::vector<std::int32_t>(w));\n\
    \    for (auto &row : a) {\n      for (auto &x : row) {\n        int q = rnd(6);\n\
    \        x = q < 4 ? 0 : q - 3;\n      }\n    }\n    auto s = three_barrier_flood(a);\n\
    \    eq((s ? s->dry : -1) == lab(a));\n    if (s) {\n      for (auto p : s->walls)\
    \ {\n        eq(a[p.r][p.c] == 0);\n        a[p.r][p.c] = 1;\n      }\n      eq(flood(a)\
    \ == s->dry);\n    }\n  }\n  for (int it = 0; it < 420; ++it) {\n    int h = 1\
    \ + rnd(4), w = 1 + rnd(4), count = 0;\n    Matrix a(h, std::vector<std::int32_t>(w));\n\
    \    for (auto &row : a) {\n      for (auto &x : row) {\n        int t = rnd(10);\n\
    \        if (t < 3 && count < 4) {\n          x = 1 + rnd(5);\n          ++count;\n\
    \        } else {\n          x = t < 6 ? 6 : 0;\n        }\n      }\n    }\n \
    \   auto v = lamp_facing_coverage(a);\n    int best = h * w;\n    for (int mask\
    \ = 0; mask < 1 << (2 * count); ++mask) {\n      std::vector<int> ds(count);\n\
    \      for (int j = 0; j < count; ++j) {\n        ds[j] = mask >> (2 * j) & 3;\n\
    \      }\n      best = std::min(best, lamps(a, ds));\n    }\n    eq(v.unlit ==\
    \ best);\n    eq(v.unlit == lamps(a, v.rotations));\n  }\n  for (int t = 0; t\
    \ < 530; ++t) {\n    int n = 1 + rnd(5), p = rnd(10), k = rnd(5);\n    std::vector<ToroidBall>\
    \ b;\n    while (p--) {\n      b.push_back({{rnd(n), rnd(n)}, 1 + rnd(20), rnd(12),\
    \ rnd(8)});\n    }\n    eq(parity_split_fireballs(n, b, k) == particles(n, b,\
    \ k));\n  }\n  for (int t = 0; t < 750; ++t) {\n    int n = 2 + rnd(3), p = 1\
    \ + rnd(n * n), R = rnd(14);\n    Matrix a(n, std::vector<std::int32_t>(n));\n\
    \    for (auto &row : a) {\n      for (auto &x : row) {\n        x = rnd(3);\n\
    \      }\n    }\n    std::vector<int> idx(n * n);\n    std::iota(idx.begin(),\
    \ idx.end(), 0);\n    std::shuffle(idx.begin(), idx.end(), rng);\n    std::vector<StackPawn>\
    \ ps;\n    for (int i = 0; i < p; ++i) {\n      ps.push_back({{idx[i] / n, idx[i]\
    \ % n}, rnd(4)});\n    }\n    eq(colored_stack_board(a, ps, R) == tower(a, ps,\
    \ R));\n  }\n  for (int t = 0; t < 650; ++t) {\n    int h = 2 + rnd(4), w = 2\
    \ + rnd(4), k = rnd(20);\n    Matrix a(h, std::vector<std::int32_t>(w));\n   \
    \ for (auto &row : a) {\n      for (auto &x : row) {\n        x = 1 + rnd(6);\n\
    \      }\n    }\n    auto x = component_score_die(a, k), y = literal_die(a, k);\n\
    \    eq(x.at == y.at && x.score == y.score && x.direction == y.direction);\n \
    \ }\n  for (int t = 0; t < 650; ++t) {\n    int n = 1 + 2 * rnd(4);\n    Matrix\
    \ a(n, std::vector<std::int32_t>(n));\n    for (auto &row : a) {\n      for (auto\
    \ &x : row) {\n        x = rnd(4);\n      }\n    }\n    a[n / 2][n / 2] = 0;\n\
    \    std::vector<std::pair<int, int>> q;\n    for (int i = rnd(7); i; --i) {\n\
    \      q.push_back({rnd(4), rnd(n / 2 + 1)});\n    }\n    auto x = spiral_marble_cascades(a,\
    \ q), y = marble_ref(a, q);\n    eq(x.board == y.board && x.exploded == y.exploded);\n\
    \  }\n  std::string faces = \"UDFBLR\";\n  auto plain = face_turn_cube({});\n\
    \  for (int t = 0; t < 460; ++t) {\n    std::vector<std::string> moves;\n    for\
    \ (int i = rnd(20); i; --i) {\n      moves.push_back(std::string{faces[rnd(6)],\
    \ rnd(2) ? '+' : '-'});\n    }\n    auto g = face_turn_cube(moves);\n    for (int\
    \ i = 0; i < 6; ++i) {\n      eq(g[faces[i]][1][1] == plain[faces[i]][1][1]);\n\
    \    }\n    auto c = faces[rnd(6)];\n    std::string single{c, '+'};\n    auto\
    \ turn = moves;\n    for (int i = 0; i < 4; ++i) {\n      turn.push_back(single);\n\
    \    }\n    eq(face_turn_cube(turn) == g);\n    for (int i = static_cast<int>(moves.size())\
    \ - 1; i >= 0; --i) {\n      moves.push_back(std::string{moves[i][0], moves[i][1]\
    \ == '+' ? '-' : '+'});\n    }\n    eq(face_turn_cube(moves) == plain);\n  }\n\
    \  std::cout << checks << \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/FaceTurnCube.hpp
  - daily/algorithm/ColoredStackBoard.hpp
  - daily/algorithm/ParitySplitFireballs.hpp
  - daily/algorithm/LampFacingCoverage.hpp
  - daily/algorithm/SpiralMarbleCascades.hpp
  - daily/algorithm/ComponentScoreDie.hpp
  - daily/algorithm/MoatLayoutTable.hpp
  - daily/algorithm/LargestMagicPatch.hpp
  - daily/algorithm/MonopoleMagnetComponents.hpp
  - daily/algorithm/ThreeBarrierFlood.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_10.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_10.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_10.cpp
- /library/tests/sequence_grid2_10.cpp.html
title: tests/sequence_grid2_10.cpp
---
