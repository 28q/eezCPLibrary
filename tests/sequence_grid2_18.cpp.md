---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ColorClusterGravityChains.hpp
    title: "\u540C\u5024\u56DB\u9023\u7D50\u6210\u5206\u306E\u30B5\u30A4\u30BA\u95BE\
      \u5024\u4ED8\u304D\u540C\u6642\u524A\u9664\u30FB\u5217\u5727\u7E2E"
  - icon: ':warning:'
    path: daily/algorithm/DescendingTokenCollectors.hpp
    title: "\u4E09\u5217\u306E\u6307\u5B9A\u6E90\u306B\u3088\u308B\u8DDD\u96E2\u5236\
      \u7D04\u4ED8\u304D\u540C\u6642\u524A\u9664\u306E\u6700\u5927\u524A\u9664\u6570"
  - icon: ':warning:'
    path: daily/algorithm/DisjointCrossProduct.hpp
    title: "\u91CD\u306A\u3089\u306A\u3044\u5341\u5B57\u5F62\u4E8C\u679A\u306E\u9762\
      \u7A4D\u7A4D\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DistinctAlphabetWalk.hpp
    title: "\u4E00\u5EA6\u8AAD\u3093\u3060\u82F1\u5B57\u3092\u518D\u3073\u8AAD\u307E\
      \u305A\u306B\u6B69\u3051\u308B\u6700\u5927\u9577"
  - icon: ':warning:'
    path: daily/algorithm/FallingMazeShelter.hpp
    title: "\u6642\u523B\u3054\u3068\u306B\u4E00\u884C\u4E0B\u964D\u3059\u308B\u969C\
      \u5BB3\u7269\u3092\u907F\u3051\u308B\u683C\u5B50\u5230\u9054\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/OneWayPipeTilts.hpp
    title: "\u4E8C\u30BB\u30EB\u5E45\u306E\u5411\u304D\u4ED8\u304D\u5358\u8ABF\u79FB\
      \u52D5\u306B\u3088\u308B\u683C\u5B50\u7D4C\u8DEF\u6570"
  - icon: ':warning:'
    path: daily/algorithm/OrthogonalPegSolitaire.hpp
    title: "\u96A3\u306E\u30D4\u30F3\u3092\u98DB\u3073\u8D8A\u3048\u3066\u6D88\u3059\
      \u6700\u5C11\u6B8B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PriorityScentWalkers.hpp
    title: "\u6709\u52B9\u671F\u9650\u4ED8\u304D\u30BB\u30EB\u5370\u3068\u65B9\u5411\
      \u512A\u5148\u9806\u3092\u7528\u3044\u305F\u8907\u6570\u70B9\u306E\u5408\u6D41\
      \u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeRectangleSumProduct.hpp
    title: "\u6570\u5B57\u76E4\u3092\u4E09\u9577\u65B9\u5F62\u306B\u5207\u3063\u3066\
      \u4E09\u3064\u306E\u548C\u306E\u7A4D\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WeightedElbowPacking.hpp
    title: "\u4E2D\u5FC3\u3092\u4E8C\u91CD\u306B\u8A55\u4FA1\u3059\u308BL\u5B57\u90E8\
      \u54C1\u3092\u8A70\u3081\u308B"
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
    \ daily/algorithm/OneWayPipeTilts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/OneWayPipeTilts.hpp\"\n#include \"../daily/algorithm/FallingMazeShelter.hpp\"\
    \n#include \"../daily/algorithm/OrthogonalPegSolitaire.hpp\"\n#include \"../daily/algorithm/DisjointCrossProduct.hpp\"\
    \n#include \"../daily/algorithm/DescendingTokenCollectors.hpp\"\n#include \"../daily/algorithm/ThreeRectangleSumProduct.hpp\"\
    \n#include \"../daily/algorithm/ColorClusterGravityChains.hpp\"\n#include \"../daily/algorithm/WeightedElbowPacking.hpp\"\
    \n#include \"../daily/algorithm/DistinctAlphabetWalk.hpp\"\n#include \"../daily/algorithm/PriorityScentWalkers.hpp\"\
    \n#include <iostream>\n#include <random>\n#include <numeric>\n#include <set>\n\
    using namespace eez::daily::board;\nnamespace {\nint checks = 0;\nvoid ck(bool\
    \ b) {\n  ++checks;\n  if (!b) {\n    throw std::logic_error(\"case \" + std::to_string(checks));\n\
    \  }\n}\nstd::mt19937 gen(188835);\nint rnd(int n) { return gen() % n; }\nBits\
    \ bin(int h, int w, unsigned mask) {\n  Bits a(h, std::string(w, '0'));\n  for\
    \ (int i = 0; i < h * w; ++i) {\n    a[i / w][i % w] += mask >> i & 1u;\n  }\n\
    \  return a;\n}\nint pipe(const Bits &a) {\n  int h = a.size(), w = a[0].size();\n\
    \  if (w < 2 || a[0].substr(0, 2) != \"00\") {\n    return 0;\n  }\n  auto f =\
    \ [&](auto &&self, int r, int c, int pr, int pc) -> int {\n    if (r == h - 1\
    \ && c == w - 1) {\n      return 1;\n    }\n    int cnt = 0;\n    for (auto [u,\
    \ v] : {std::pair{0, 1}, std::pair{1, 0}, std::pair{1, 1}}) {\n      if ((u ==\
    \ 0 && pc == c) || (v == 0 && pr == r)) {\n        continue;\n      }\n      int\
    \ y = r + u, x = c + v;\n      if (y < h && x < w && a[y][x] == '0' && (!u ||\
    \ !v || (a[y][c] == '0' && a[r][x] == '0'))) {\n        cnt += self(self, y, x,\
    \ r, c);\n      }\n    }\n    return cnt;\n  };\n  return f(f, 0, 1, 0, 0);\n\
    }\nbool fall(Bits a, Cell s, Cell t) {\n  int h = a.size(), w = a[0].size();\n\
    \  if (a[s.r][s.c] == '1') {\n    return false;\n  }\n  std::set<std::pair<int,\
    \ int>> cur{{s.r, s.c}};\n  for (int tick = 0; tick < h; ++tick) {\n    if (cur.contains({t.r,\
    \ t.c})) {\n      return true;\n    }\n    std::set<std::pair<int, int>> next;\n\
    \    for (auto [r, c] : cur) {\n      for (int i = 0; i < h; ++i) {\n        for\
    \ (int j = 0; j < w; ++j) {\n          if (std::max(std::abs(i - r), std::abs(j\
    \ - c)) <= 1 && a[i][j] == '0') {\n            next.insert({i, j});\n        \
    \  }\n        }\n      }\n    }\n    a.pop_back();\n    a.insert(a.begin(), std::string(w,\
    \ '0'));\n    cur.clear();\n    for (auto [r, c] : next) {\n      if (a[r][c]\
    \ == '0') {\n        cur.insert({r, c});\n      }\n    }\n  }\n  return !cur.empty();\n\
    }\nint peg(const Bits &init) {\n  int h = init.size(), w = init[0].size();\n \
    \ std::set<Bits> front{init};\n  int answer = 999;\n  while (!front.empty()) {\n\
    \    std::set<Bits> next;\n    for (auto a : front) {\n      int cnt = 0;\n  \
    \    for (auto &row : a) {\n        cnt += std::count(row.begin(), row.end(),\
    \ 'o');\n      }\n      answer = std::min(answer, cnt);\n      for (int i = 0;\
    \ i < h * w; ++i) {\n        if (a[i / w][i % w] == 'o') {\n          for (int\
    \ j = 0; j < h * w; ++j) {\n            if (a[j / w][j % w] == '.' && ((std::abs(i\
    \ / w - j / w) == 2 && i % w == j % w) ||\n                                  \
    \         (std::abs(i % w - j % w) == 2 && i / w == j / w))) {\n             \
    \ int m = (i + j) / 2;\n              if (a[m / w][m % w] == 'o') {\n        \
    \        auto b = a;\n                b[i / w][i % w] = b[m / w][m % w] = '.';\n\
    \                b[j / w][j % w] = 'o';\n                next.insert(b);\n   \
    \           }\n            }\n          }\n        }\n      }\n    }\n    front.swap(next);\n\
    \  }\n  return answer;\n}\nint crosses(const Bits &a) {\n  int h = a.size(), w\
    \ = a[0].size(), s = h * w, best = 0;\n  std::vector<int> xs;\n  for (int i =\
    \ 0; i < s; ++i) {\n    for (int k = 0; k <= 3; ++k) {\n      int mask = 0;\n\
    \      for (int j = 0; j < s; ++j) {\n        if ((i / w == j / w || i % w ==\
    \ j % w) &&\n            std::abs(i / w - j / w) + std::abs(i % w - j % w) <=\
    \ k && a[j / w][j % w] == '1') {\n          mask |= 1 << j;\n        }\n     \
    \ }\n      if (std::popcount(unsigned(mask)) == 4 * k + 1) {\n        xs.push_back(mask);\n\
    \      }\n    }\n  }\n  for (int x : xs) {\n    for (int y : xs) {\n      if (!(x\
    \ & y)) {\n        best = std::max(best, std::popcount(unsigned(x)) * std::popcount(unsigned(y)));\n\
    \      }\n    }\n  }\n  return best;\n}\nint collect(Bits a, std::array<int, 3>\
    \ cs, int lim) {\n  int h = a.size(), w = a[0].size(), ans = 0;\n  for (int t\
    \ = 0; t < h; ++t) {\n    std::set<std::pair<int, int>> take;\n    for (int b\
    \ : cs) {\n      std::vector<std::tuple<int, int, int>> choices;\n      for (int\
    \ r = 0; r < h; ++r) {\n        for (int c = 0; c < w; ++c) {\n          if (a[r][c]\
    \ == '1' && h - r + std::abs(c - b) <= lim) {\n            choices.emplace_back(h\
    \ - r + std::abs(c - b), c, r);\n          }\n        }\n      }\n      if (!choices.empty())\
    \ {\n        auto [d, c, r] = *std::min_element(choices.begin(), choices.end());\n\
    \        (void)d;\n        take.emplace(r, c);\n      }\n    }\n    for (auto\
    \ [r, c] : take) {\n      a[r][c] = '0';\n    }\n    ans += take.size();\n   \
    \ a.pop_back();\n    a.insert(a.begin(), std::string(w, '0'));\n  }\n  return\
    \ ans;\n}\nint thirds(const Bits &a) {\n  int h = a.size(), w = a[0].size(), n\
    \ = h * w, ans = -1;\n  std::vector<std::pair<int, int>> rects;\n  for (int i\
    \ = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      for (int k = i;\
    \ k < h; ++k) {\n        for (int l = j; l < w; ++l) {\n          int mask = 0,\
    \ sum = 0;\n          for (int r = i; r <= k; ++r) {\n            for (int c =\
    \ j; c <= l; ++c) {\n              mask |= 1 << (r * w + c);\n              sum\
    \ += a[r][c] - '0';\n            }\n          }\n          rects.emplace_back(mask,\
    \ sum);\n        }\n      }\n    }\n  }\n  for (auto [x, a1] : rects) {\n    for\
    \ (auto [y, a2] : rects) {\n      if (!(x & y)) {\n        for (auto [z, a3] :\
    \ rects) {\n          if ((x | y | z) == (1 << n) - 1 && !((x | y) & z)) {\n \
    \           ans = std::max(ans, a1 * a2 * a3);\n          }\n        }\n     \
    \ }\n    }\n  }\n  return ans;\n}\nstd::pair<int, Bits> pop(Bits b, int k) {\n\
    \  int h = b.size(), w = b[0].size(), n = h * w, rounds = 0;\n  for (;;) {\n \
    \   std::set<int> gone;\n    for (int i = 0; i < n; ++i) {\n      if (b[i / w][i\
    \ % w] != '.') {\n        std::set<int> reach{i};\n        for (int t = 0; t <\
    \ n; ++t) {\n          auto old = reach;\n          for (int j : old) {\n    \
    \        for (int u = 0; u < n; ++u) {\n              if (std::abs(u / w - j /\
    \ w) + std::abs(u % w - j % w) == 1 &&\n                  b[u / w][u % w] == b[i\
    \ / w][i % w]) {\n                reach.insert(u);\n              }\n        \
    \    }\n          }\n          if (old == reach) {\n            break;\n     \
    \     }\n        }\n        if (int(reach.size()) >= k) {\n          gone.insert(reach.begin(),\
    \ reach.end());\n        }\n      }\n    }\n    if (gone.empty()) {\n      return\
    \ {rounds, b};\n    }\n    ++rounds;\n    for (int v : gone) {\n      b[v / w][v\
    \ % w] = '.';\n    }\n    for (int t = 0; t < h; ++t) {\n      for (int r = h\
    \ - 1; r > 0; --r) {\n        for (int c = 0; c < w; ++c) {\n          if (b[r][c]\
    \ == '.') {\n            std::swap(b[r][c], b[r - 1][c]);\n          }\n     \
    \   }\n      }\n    }\n  }\n}\nint elbow(const Matrix &a) {\n  int h = a.size(),\
    \ w = a[0].size(), n = h * w;\n  std::vector<std::pair<int, int>> pieces;\n  for\
    \ (int r = 0; r + 1 < h; ++r) {\n    for (int c = 0; c + 1 < w; ++c) {\n     \
    \ std::array<int, 4> v{r * w + c, r * w + c + 1, (r + 1) * w + c, (r + 1) * w\
    \ + c + 1};\n      for (int leave = 0; leave < 4; ++leave) {\n        int score\
    \ = 0, mask = 0;\n        for (int x = 0; x < 4; ++x) {\n          if (x != leave)\
    \ {\n            score += (x == (leave ^ 3) ? 2 : 1) * a[v[x] / w][v[x] % w];\n\
    \            mask |= 1 << v[x];\n          }\n        }\n        pieces.emplace_back(mask,\
    \ score);\n      }\n    }\n  }\n  std::vector<int> dp(1 << n, -99999);\n  dp[0]\
    \ = 0;\n  for (int m = 0; m < 1 << n; ++m) {\n    if (dp[m] != -99999) {\n   \
    \   for (auto [p, v] : pieces) {\n        if (!(m & p)) {\n          dp[m | p]\
    \ = std::max(dp[m | p], dp[m] + v);\n        }\n      }\n    }\n  }\n  return\
    \ *std::max_element(dp.begin(), dp.end());\n}\nint alpha(const Bits &b, Cell s)\
    \ {\n  int h = b.size(), w = b[0].size(), best = 0;\n  auto f = [&](auto &&self,\
    \ int i, std::string path) -> void {\n    char x = b[i / w][i % w];\n    if (path.find(x)\
    \ != std::string::npos) {\n      return;\n    }\n    path += x;\n    best = std::max(best,\
    \ int(path.size()));\n    for (int j = 0; j < h * w; ++j) {\n      if (std::abs(i\
    \ / w - j / w) + std::abs(i % w - j % w) == 1) {\n        self(self, j, path);\n\
    \      }\n    }\n  };\n  f(f, s.r * w + s.c, \"\");\n  return best;\n}\nint walkers(int\
    \ h, int w, const std::vector<ScentWalker> &spec, int k, int cap) {\n  int m =\
    \ spec.size();\n  std::vector<std::tuple<int, int, int, int>> live;\n  using Mark\
    \ = std::pair<int, int>;\n  std::map<std::pair<int, int>, Mark> scent;\n  for\
    \ (int j = 0; j < m; ++j) {\n    auto [p, d, o] = spec[j];\n    (void)o;\n   \
    \ live.emplace_back(j, p.r, p.c, d);\n    scent[{p.r, p.c}] = {j, k};\n  }\n \
    \ for (int t = 0;; ++t) {\n    if (live.size() == 1) {\n      return t;\n    }\n\
    \    if (t == cap) {\n      return -1;\n    }\n    std::map<std::pair<int, int>,\
    \ std::pair<int, int>> dest;\n    for (auto [id, r, c, d] : live) {\n      using\
    \ T = std::tuple<int, int, int, int, int>;\n      std::vector<T> options;\n  \
    \    for (int a = 0; a < h; ++a) {\n        for (int b = 0; b < w; ++b) {\n  \
    \        if (std::abs(a - r) + std::abs(b - c) == 1) {\n            auto key =\
    \ std::pair{a, b};\n            auto it = scent.find(key);\n            if (it\
    \ != scent.end() && it->second.first != id) {\n              continue;\n     \
    \       }\n            int dir = a < r ? 0 : b > c ? 1 : a > r ? 2 : 3;\n    \
    \        auto &p = spec[id].order[d];\n            int ord = std::find(p.begin(),\
    \ p.end(), dir) - p.begin();\n            options.emplace_back(it != scent.end(),\
    \ ord, a, b, dir);\n          }\n        }\n      }\n      if (!options.empty())\
    \ {\n        auto [f, o, a, b, dir] = *std::min_element(options.begin(), options.end());\n\
    \        (void)f;\n        (void)o;\n        r = a;\n        c = b;\n        d\
    \ = dir;\n      }\n      auto key = std::pair{r, c};\n      auto val = std::pair{id,\
    \ d};\n      if (!dest.contains(key) || val < dest[key]) {\n        dest[key]\
    \ = val;\n      }\n    }\n    std::map<std::pair<int, int>, Mark> newmarks;\n\
    \    for (auto [cell, v] : scent) {\n      if (v.second > 1) {\n        newmarks[cell]\
    \ = {v.first, v.second - 1};\n      }\n    }\n    scent.swap(newmarks);\n    live.clear();\n\
    \    for (auto [cell, z] : dest) {\n      auto [id, d] = z;\n      auto [r, c]\
    \ = cell;\n      scent[cell] = {id, k};\n      live.emplace_back(id, r, c, d);\n\
    \    }\n  }\n}\n} // namespace\nint main() {\n  for (int t = 0; t < 800; ++t)\
    \ {\n    int h = 1 + rnd(5), w = 1 + rnd(5);\n    auto a = bin(h, w, gen());\n\
    \    ck(one_way_pipe_tilts(a) == unsigned(pipe(a)));\n    Cell s{rnd(h), rnd(w)},\
    \ g{rnd(h), rnd(w)};\n    ck(falling_maze_shelter(a, s, g) == fall(a, s, g));\n\
    \  }\n  for (int m = 0; m < 512; ++m) {\n    auto b = bin(3, 3, m);\n    for (auto\
    \ &row : b) {\n      for (auto &c : row) {\n        c = c == '0' ? '.' : 'o';\n\
    \      }\n    }\n    ck(orthogonal_peg_solitaire(b).first == peg(b));\n  }\n \
    \ for (int m = 0; m < 4096; ++m) {\n    auto g = bin(3, 4, m);\n    ck(disjoint_cross_product(g)\
    \ == crosses(g));\n  }\n  for (int j = 0; j < 250; ++j) {\n    int h = 1 + rnd(4),\
    \ w = 3 + rnd(3), d = rnd(7);\n    auto a = bin(h, w, gen());\n    auto choose\
    \ = descending_token_collectors(a, d);\n    int best = -1;\n    for (int mask\
    \ = 0; mask < 1 << w; ++mask) {\n      if (std::popcount(unsigned(mask)) == 3)\
    \ {\n        std::array<int, 3> c{};\n        int k = 0;\n        for (int i =\
    \ 0; i < w; ++i) {\n          if (mask >> i & 1) {\n            c[k++] = i;\n\
    \          }\n        }\n        best = std::max(best, collect(a, c, d));\n  \
    \    }\n    }\n    ck(choose.count == best && collect(a, choose.columns, d) ==\
    \ best);\n  }\n  for (int i = 0; i < 300; ++i) {\n    int h = 1 + rnd(3), w =\
    \ 1 + rnd(4);\n    Bits a(h, std::string(w, '0'));\n    for (auto &row : a) {\n\
    \      for (char &x : row) {\n        x += rnd(10);\n      }\n    }\n    auto\
    \ z = three_rectangle_sum_product(a);\n    ck(z.value_or(-1) == thirds(a));\n\
    \  }\n  for (int i = 0; i < 420; ++i) {\n    int h = 1 + rnd(5), w = 1 + rnd(4),\
    \ k = 1 + rnd(5);\n    Bits a(h, std::string(w, '.'));\n    for (auto &row : a)\
    \ {\n      for (char &x : row) {\n        x = \".ABC\"[rnd(4)];\n      }\n   \
    \ }\n    ck(color_cluster_gravity_chains(a, k) == pop(a, k));\n  }\n  for (int\
    \ i = 0; i < 480; ++i) {\n    int h = 1 + rnd(3), w = 1 + rnd(4);\n    Matrix\
    \ a(h, std::vector<std::int32_t>(w));\n    for (auto &row : a) {\n      for (auto\
    \ &x : row) {\n        x = rnd(19) - 9;\n      }\n    }\n    ck(weighted_elbow_packing(a)\
    \ == elbow(a));\n    Bits b(h, std::string(w, 'A'));\n    for (auto &row : b)\
    \ {\n      for (char &x : row) {\n        x += rnd(8);\n      }\n    }\n    Cell\
    \ s{rnd(h), rnd(w)};\n    ck(distinct_alphabet_walk(b, s) == alpha(b, s));\n \
    \ }\n  for (int i = 0; i < 750; ++i) {\n    int h = 2 + rnd(3), w = 2 + rnd(3),\
    \ n = h * w, m = 1 + rnd(n), k = 1 + rnd(4), t = rnd(20);\n    std::vector<int>\
    \ cells(n);\n    std::iota(cells.begin(), cells.end(), 0);\n    std::shuffle(cells.begin(),\
    \ cells.end(), gen);\n    std::vector<ScentWalker> a(m);\n    for (int j = 0;\
    \ j < m; ++j) {\n      a[j].cell = {cells[j] / w, cells[j] % w};\n      a[j].facing\
    \ = rnd(4);\n      for (auto &row : a[j].order) {\n        row = {0, 1, 2, 3};\n\
    \        std::shuffle(row.begin(), row.end(), gen);\n      }\n    }\n    ck(priority_scent_walkers(h,\
    \ w, a, k, t) == walkers(h, w, a, k, t));\n  }\n  std::cout << checks << \" independent\
    \ checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/OneWayPipeTilts.hpp
  - daily/algorithm/FallingMazeShelter.hpp
  - daily/algorithm/OrthogonalPegSolitaire.hpp
  - daily/algorithm/DisjointCrossProduct.hpp
  - daily/algorithm/DescendingTokenCollectors.hpp
  - daily/algorithm/ThreeRectangleSumProduct.hpp
  - daily/algorithm/ColorClusterGravityChains.hpp
  - daily/algorithm/WeightedElbowPacking.hpp
  - daily/algorithm/DistinctAlphabetWalk.hpp
  - daily/algorithm/PriorityScentWalkers.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_18.cpp
  requiredBy: []
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_18.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_18.cpp
- /library/tests/sequence_grid2_18.cpp.html
title: tests/sequence_grid2_18.cpp
---
