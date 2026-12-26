---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AdjacentSquareUnitEdits.hpp
    title: "\u96A3\u63A52\xD72\u306B\u540C\u3058\u6574\u6570\u3092\u52A0\u3048\u3066\
      \u76EE\u6A19\u884C\u5217\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/AirPurifierDustSteps.hpp
    title: "\u5FAE\u5875\u3092\u540C\u6642\u62E1\u6563\u3057\u4E0A\u4E0B\u4E8C\u3064\
      \u306E\u5FAA\u74B0\u8DEF\u3067\u53D6\u308A\u9664\u304F"
  - icon: ':warning:'
    path: daily/algorithm/BlockedRoomLampSight.hpp
    title: "\u969C\u5BB3\u7269\u3067\u906E\u3089\u308C\u308B\u56DB\u65B9\u5411\u706F\
      \u306E\u7167\u660E\u57DF\u3068\u8FFD\u52A0\u706F\u306E\u6700\u9069\u4F4D\u7F6E"
  - icon: ':warning:'
    path: daily/algorithm/FenceClearRectangle.hpp
    title: "\u5185\u90E8\u306B\u969C\u5BB3\u7269\u3092\u8A31\u3059\u9577\u65B9\u5F62\
      \u306E\u67F5\u3092\u6700\u5927\u9762\u7A4D\u3067\u7F6E\u304F"
  - icon: ':warning:'
    path: daily/algorithm/LadderIdentityRepairs.hpp
    title: "\u3042\u307F\u3060\u304F\u3058\u306B\u6A2A\u68D2\u3092\u9AD8\u30053\u672C\
      \u8DB3\u3057\u3066\u6052\u7B49\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MonochromeGridCycle.hpp
    title: "\u540C\u3058\u8272\u306E\u5347\u76EE\u3060\u3051\u3092\u9806\u306B\u6B69\
      \u3044\u3066\u4E00\u5468\u3067\u304D\u308B\u304B"
  - icon: ':warning:'
    path: daily/algorithm/RotatingDiscErasure.hpp
    title: "\u5186\u76E4\u3092\u56DE\u3057\u3066\u96A3\u63A5\u7B49\u5024\u3092\u6D88\
      \u3057\u3001\u6D88\u3048\u306A\u3044\u3068\u304D\u5E73\u5747\u3078\u8FD1\u4ED8\
      \u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ScoredMarginCells.hpp
    title: "\u6307\u5B9A\u3057\u305F\u884C\u30FB\u5217\u306E\u500B\u6570\u3060\u3051\
      \u30BB\u30EB\u3092\u9078\u3073\u5F97\u70B9\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThawingSwanMeeting.hpp
    title: "\u6C37\u304C\u6BCE\u65E5\u5CB8\u304B\u3089\u878D\u3051\u308B\u6E56\u3067\
      \u4E8C\u7FBD\u306E\u767D\u9CE5\u304C\u51FA\u4F1A\u3046\u6700\u521D\u306E\u65E5"
  - icon: ':warning:'
    path: daily/algorithm/VacantRectangleSizeInventory.hpp
    title: "\u5168\u30B5\u30A4\u30BA\u306E\u9577\u65B9\u5F62\u30B9\u30BF\u30F3\u30D7\
      \u3092\u7A7A\u304D\u30DE\u30B9\u306B\u7F6E\u304F\u65B9\u6CD5\u6570"
  - icon: ':warning:'
    path: daily/graph/MinCostFlow.hpp
    title: "\u6700\u5C0F\u8CBB\u7528\u6D41\u30FB\u8CBB\u7528\u306E\u6298\u308C\u7DDA"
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
    \ daily/algorithm/VacantRectangleSizeInventory.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "#include \"../daily/algorithm/VacantRectangleSizeInventory.hpp\"\n#include\
    \ \"../daily/algorithm/FenceClearRectangle.hpp\"\n#include \"../daily/algorithm/BlockedRoomLampSight.hpp\"\
    \n#include \"../daily/algorithm/MonochromeGridCycle.hpp\"\n#include \"../daily/algorithm/AdjacentSquareUnitEdits.hpp\"\
    \n#include \"../daily/algorithm/ScoredMarginCells.hpp\"\n#include \"../daily/algorithm/ThawingSwanMeeting.hpp\"\
    \n#include \"../daily/algorithm/AirPurifierDustSteps.hpp\"\n#include \"../daily/algorithm/LadderIdentityRepairs.hpp\"\
    \n#include \"../daily/algorithm/RotatingDiscErasure.hpp\"\n#include <iostream>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily::board;\nnamespace\
    \ {\nint checks = 0;\nvoid ck(bool ok) {\n  ++checks;\n  if (!ok) {\n    std::cerr\
    \ << \"failed check \" << checks << '\\n';\n    std::abort();\n  }\n}\nbool adjacent(int\
    \ a, int b, int w) { return abs(a / w - b / w) + abs(a % w - b % w) == 1; }\n\
    void rects() {\n  int h = 3, w = 4;\n  for (int mask = 0; mask < (1 << (h * w));\
    \ ++mask) {\n    Bits g(h, std::string(w, '0'));\n    for (int i = 0; i < h *\
    \ w; ++i) {\n      if (mask >> i & 1) {\n        g[i / w][i % w] = '1';\n    \
    \  }\n    }\n    auto sizes = vacant_rectangle_size_inventory(g);\n    auto f\
    \ = fence_clear_rectangle(g);\n    std::vector<std::vector<std::int64_t>> brute(h,\
    \ std::vector<std::int64_t>(w));\n    int best = 0;\n    bool chosen = false;\n\
    \    for (int a = 0; a < h; ++a) {\n      for (int b = a; b < h; ++b) {\n    \
    \    for (int c = 0; c < w; ++c) {\n          for (int d = c; d < w; ++d) {\n\
    \            bool all = true, rim = true;\n            for (int i = a; i <= b;\
    \ ++i) {\n              for (int j = c; j <= d; ++j) {\n                if (g[i][j]\
    \ == '1') {\n                  all = false;\n                  if (i == a || i\
    \ == b || j == c || j == d) {\n                    rim = false;\n            \
    \      }\n                }\n              }\n            }\n            if (all)\
    \ {\n              ++brute[b - a][d - c];\n            }\n            if (rim)\
    \ {\n              int area = (b - a + 1) * (d - c + 1);\n              best =\
    \ std::max(best, area);\n              if (f && f->upper_left == Cell{a, c} &&\
    \ f->lower_right == Cell{b, d} &&\n                  f->area == area) {\n    \
    \            chosen = true;\n              }\n            }\n          }\n   \
    \     }\n      }\n    }\n    ck(brute == sizes);\n    ck(best == 0 ? !f : (f &&\
    \ chosen && f->area == best));\n  }\n}\nvoid ladders() {\n  int h = 3, w = 3;\n\
    \  auto okrow = [&](int mask) {\n    for (int y = 0; y < h; ++y) {\n      int\
    \ row = (mask >> (y * w)) & 7;\n      if ((row << 1) & row) {\n        return\
    \ false;\n      }\n    }\n    return true;\n  };\n  auto id = [&](int mask) {\n\
    \    for (int c = 0; c <= w; ++c) {\n      int pos = c;\n      for (int r = 0;\
    \ r < h; ++r) {\n        int row = (mask >> (r * w)) & 7;\n        if (pos > 0\
    \ && (row >> (pos - 1) & 1)) {\n          --pos;\n        } else if (pos < w &&\
    \ (row >> pos & 1)) {\n          ++pos;\n        }\n      }\n      if (c != pos)\
    \ {\n        return false;\n      }\n    }\n    return true;\n  };\n  for (int\
    \ m = 0; m < 512; ++m) {\n    if (okrow(m)) {\n      int best = 4;\n      for\
    \ (int full = m; full < 512; ++full) {\n        if ((full & m) == m && okrow(full)\
    \ && id(full)) {\n          best = std::min(best, std::popcount(unsigned(full\
    \ ^ m)));\n        }\n      }\n      Bits g(h, std::string(w, '0'));\n      for\
    \ (int j = 0; j < h * w; ++j) {\n        if (m >> j & 1) {\n          g[j / w][j\
    \ % w] = '1';\n        }\n      }\n      for (int cap = 0; cap <= 3; ++cap) {\n\
    \        auto ans = ladder_identity_repairs(g, cap);\n        ck(bool(ans) ==\
    \ (best <= cap));\n        if (ans) {\n          int dest = m;\n          for\
    \ (auto [r, c] : *ans) {\n            ck(!(dest >> (r * w + c) & 1));\n      \
    \      dest |= 1 << (r * w + c);\n          }\n          ck(int(ans->size()) ==\
    \ best && okrow(dest) && id(dest));\n        }\n      }\n    }\n  }\n}\nBits shine(Bits\
    \ a) {\n  int h = int(a.size()), w = int(a[0].size());\n  Bits on(h, std::string(w,\
    \ '0'));\n  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n\
    \      if (a[i][j] == 'L') {\n        on[i][j] = '1';\n        for (auto [dy,\
    \ dx] :\n             std::array<std::pair<int, int>, 4>{{{-1, 0}, {0, 1}, {1,\
    \ 0}, {0, -1}}}) {\n          for (int r = i + dy, c = j + dx; r >= 0 && r < h\
    \ && c >= 0 && c < w && a[r][c] != '#';\n               r += dy, c += dx) {\n\
    \            on[r][c] = '1';\n          }\n        }\n      }\n    }\n  }\n  return\
    \ on;\n}\nvoid test() {\n  rects();\n  ladders();\n  std::mt19937 rng(20313);\n\
    \  auto ri = [&](int k) { return static_cast<int>(rng() % k); };\n  for (int rep\
    \ = 0; rep < 850; ++rep) {\n    int h = 1 + ri(3), w = 1 + ri(3), n = h * w;\n\
    \    Bits a(h, std::string(w, '0')), room = a, tone = a;\n    Matrix scores(h,\
    \ std::vector<std::int32_t>(w)), delta = scores;\n    for (int p = 0; p < n; ++p)\
    \ {\n      a[p / w][p % w] = \"01\"[ri(2)];\n      room[p / w][p % w] = \".#L\"\
    [ri(3)];\n      tone[p / w][p % w] = \"abc\"[ri(3)];\n      scores[p / w][p %\
    \ w] = ri(15) - 7;\n      delta[p / w][p % w] = scores[p / w][p % w] + ri(5) -\
    \ 2;\n    }\n    auto light = blocked_room_lamp_sight(room);\n    auto base =\
    \ shine(room);\n    int best = -1;\n    std::vector<Cell> cand;\n    for (int\
    \ i = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n        if (room[i][j]\
    \ == '.') {\n          room[i][j] = 'L';\n          auto v = shine(room);\n  \
    \        room[i][j] = '.';\n          int gain = 0;\n          for (int k = 0;\
    \ k < n; ++k) {\n            gain += v[k / w][k % w] == '1' && base[k / w][k %\
    \ w] == '0';\n          }\n          if (gain > best) {\n            cand.clear();\n\
    \            best = gain;\n          }\n          if (gain == best) {\n      \
    \      cand.push_back({i, j});\n          }\n        }\n      }\n    }\n    ck(light.lit\
    \ == base && light.gain == std::max(0, best) &&\n       (best == -1 ? !light.position\n\
    \                   : (light.position &&\n                      std::find(cand.begin(),\
    \ cand.end(), *light.position) != cand.end())));\n    auto loop = monochrome_grid_cycle(tone);\n\
    \    bool has = false;\n    auto path = [&](auto &&self, int first, int now, int\
    \ visited, int len) -> void {\n      if (has) {\n        return;\n      }\n  \
    \    for (int i = 0; i < n; ++i) {\n        if (adjacent(i, now, w) && tone[i\
    \ / w][i % w] == tone[first / w][first % w]) {\n          if (i == first && len\
    \ >= 4) {\n            has = true;\n            return;\n          }\n       \
    \   if (!(visited >> i & 1)) {\n            self(self, first, i, visited | (1\
    \ << i), len + 1);\n          }\n        }\n      }\n    };\n    for (int i =\
    \ 0; i < n; ++i) {\n      path(path, i, i, 1 << i, 1);\n    }\n    ck(bool(loop)\
    \ == has);\n    if (loop) {\n      ck(loop->size() >= 5 && loop->front() == loop->back());\n\
    \      std::set<std::pair<int, int>> seen;\n      for (std::size_t j = 1; j <\
    \ loop->size(); ++j) {\n        auto p = (*loop)[j - 1], q = (*loop)[j];\n   \
    \     ck(abs(p.r - q.r) + abs(p.c - q.c) == 1 && tone[p.r][p.c] == tone[q.r][q.c]\
    \ &&\n           seen.insert({p.r, p.c}).second);\n      }\n    }\n    std::vector<int>\
    \ rows(h), cols(w);\n    for (int v = 0; v < n; ++v) {\n      if (ri(3) == 0)\
    \ {\n        ++rows[v / w];\n        ++cols[v % w];\n      }\n    }\n    if (ri(3)\
    \ == 0) {\n      ++rows[ri(h)];\n    }\n    auto opt = scored_margin_cells(scores,\
    \ a, rows, cols);\n    std::optional<int> optimum;\n    for (int m = 0; m < (1\
    \ << n); ++m) {\n      std::vector<int> rr(h), cc(w);\n      int sum = 0;\n  \
    \    bool allowed = true;\n      for (int v = 0; v < n; ++v) {\n        if (m\
    \ >> v & 1) {\n          ++rr[v / w];\n          ++cc[v % w];\n          sum +=\
    \ scores[v / w][v % w];\n          allowed &= a[v / w][v % w] == '1';\n      \
    \  }\n      }\n      if (allowed && rr == rows && cc == cols && (!optimum || sum\
    \ > *optimum)) {\n        optimum = sum;\n      }\n    }\n    ck(bool(opt) ==\
    \ bool(optimum));\n    if (opt) {\n      std::vector<int> rr(h), cc(w);\n    \
    \  int sum = 0;\n      for (int v = 0; v < n; ++v) {\n        if (opt->chosen[v\
    \ / w][v % w] == '1') {\n          ck(a[v / w][v % w] == '1');\n          ++rr[v\
    \ / w];\n          ++cc[v % w];\n          sum += scores[v / w][v % w];\n    \
    \    }\n      }\n      ck(rr == rows && cc == cols && sum == *optimum && opt->score\
    \ == sum);\n    }\n    bool good = ri(2);\n    Matrix input = scores;\n    if\
    \ (good) {\n      delta = input;\n      for (int z = 0; z < 4 && h >= 2 && w >=\
    \ 2; ++z) {\n        int i = ri(h - 1), j = ri(w - 1), val = ri(5) - 2;\n    \
    \    for (int y = 0; y <= 1; ++y) {\n          for (int x = 0; x <= 1; ++x) {\n\
    \            delta[i + y][j + x] += val;\n          }\n        }\n      }\n  \
    \  }\n    auto edit = adjacent_square_unit_edits(input, delta);\n    auto brute\
    \ = input;\n    std::uint64_t cost = 0;\n    for (int i = 0; i + 1 < h; ++i) {\n\
    \      for (int j = 0; j + 1 < w; ++j) {\n        int x = delta[i][j] - brute[i][j];\n\
    \        cost += static_cast<unsigned>(std::abs(x));\n        for (int r = i;\
    \ r < i + 2; ++r) {\n          for (int c = j; c < j + 2; ++c) {\n           \
    \ brute[r][c] += x;\n          }\n        }\n      }\n    }\n    ck(bool(edit)\
    \ == (brute == delta));\n    if (edit) {\n      ck(edit->steps == cost);\n   \
    \   for (int i = 0; i + 1 < h; ++i) {\n        for (int j = 0; j + 1 < w; ++j)\
    \ {\n          for (int y = i; y <= i + 1; ++y) {\n            for (int x = j;\
    \ x <= j + 1; ++x) {\n              input[y][x] += int(edit->coeff[i][j]);\n \
    \           }\n          }\n        }\n      }\n      ck(input == delta);\n  \
    \  }\n    int s = ri(n), t = ri(n);\n    a[s / w][s % w] = a[t / w][t % w] = '0';\n\
    \    int days = 0;\n    auto swan = thawing_swan_meeting(a, {s / w, s % w}, {t\
    \ / w, t % w});\n    for (;; ++days) {\n      std::vector<bool> seen(n);\n   \
    \   seen[s] = true;\n      for (int it = 0; it < n; ++it) {\n        for (int\
    \ i = 0; i < n; ++i) {\n          if (seen[i]) {\n            for (int j = 0;\
    \ j < n; ++j) {\n              if (a[j / w][j % w] == '0' && adjacent(i, j, w))\
    \ {\n                seen[j] = true;\n              }\n            }\n       \
    \   }\n        }\n      }\n      if (seen[t]) {\n        break;\n      }\n   \
    \   auto old = a;\n      for (int i = 0; i < n; ++i) {\n        if (old[i / w][i\
    \ % w] == '0') {\n          for (int j = 0; j < n; ++j) {\n            if (adjacent(i,\
    \ j, w)) {\n              a[j / w][j % w] = '0';\n            }\n          }\n\
    \        }\n      }\n    }\n    ck(days == swan);\n    // Restore independent\
    \ initial water via a second generated trial.\n    for (int i = 0; i < n; ++i)\
    \ {\n      a[i / w][i % w] = ri(4) ? '1' : '0';\n    }\n    a[s / w][s % w] =\
    \ a[t / w][t % w] = '0';\n    auto actual = thawing_swan_meeting(a, {s / w, s\
    \ % w}, {t / w, t % w});\n    std::vector<int> melt(n, 999);\n    for (int i =\
    \ 0; i < n; ++i) {\n      for (int j = 0; j < n; ++j) {\n        if (a[j / w][j\
    \ % w] == '0') {\n          melt[i] = std::min(melt[i], abs(i / w - j / w) + abs(i\
    \ % w - j % w));\n        }\n      }\n    }\n    int earliest = -1;\n    for (int\
    \ d = 0; d < h + w; ++d) {\n      std::vector<bool> seen(n);\n      seen[s] =\
    \ true;\n      for (int iter = 0; iter < n; ++iter) {\n        for (int i = 0;\
    \ i < n; ++i) {\n          if (seen[i]) {\n            for (int j = 0; j < n;\
    \ ++j) {\n              if (adjacent(i, j, w) && melt[j] <= d) {\n           \
    \     seen[j] = true;\n              }\n            }\n          }\n        }\n\
    \      }\n      if (seen[t]) {\n        earliest = d;\n        break;\n      }\n\
    \    }\n    ck(actual == earliest);\n    (void)days;\n  }\n}\nvoid simulations()\
    \ {\n  std::mt19937 rng(568123);\n  auto ri = [&](int k) { return static_cast<int>(rng()\
    \ % k); };\n  for (int rep = 0; rep < 800; ++rep) {\n    int h = 4 + ri(3), w\
    \ = 2 + ri(4), n = h * w, f = 1 + ri(h - 3), ticks = ri(5);\n    Matrix a(h, std::vector<int32_t>(w));\n\
    \    for (auto &row : a) {\n      for (auto &x : row) {\n        x = ri(24);\n\
    \      }\n    }\n    a[f][0] = a[f + 1][0] = 0;\n    auto actual = air_purifier_dust_steps(a,\
    \ f, ticks);\n    auto cur = a;\n    for (int turn = 0; turn < ticks; ++turn)\
    \ {\n      Matrix spread(h, std::vector<std::int32_t>(w));\n      for (int i =\
    \ 0; i < n; ++i) {\n        if (cur[i / w][i % w]) {\n          int share = cur[i\
    \ / w][i % w] / 5, rest = cur[i / w][i % w];\n          for (int j = 0; j < n;\
    \ ++j) {\n            if (adjacent(i, j, w) && j != f * w && j != (f + 1) * w)\
    \ {\n              spread[j / w][j % w] += share;\n              rest -= share;\n\
    \            }\n          }\n          spread[i / w][i % w] += rest;\n       \
    \ }\n      }\n      auto blown = spread;\n      for (int half = 0; half < 2; ++half)\
    \ {\n        int hi = half ? h - 1 : 0, s = half ? f + 1 : f;\n        for (int\
    \ i = std::min(hi, s); i <= std::max(hi, s); ++i) {\n          for (int j = 0;\
    \ j < w; ++j) {\n            if (i != s && i != hi && j != 0 && j != w - 1) {\n\
    \              continue;\n            }\n            if (i == s && j == 0) {\n\
    \              blown[i][j] = 0;\n              continue;\n            }\n    \
    \        int y = i, x = j;\n            if (i == s) {\n              --x;\n  \
    \          } else if (j == w - 1) {\n              y += half ? -1 : 1;\n     \
    \       } else if (i == hi) {\n              ++x;\n            } else {\n    \
    \          y += half ? 1 : -1;\n            }\n            blown[i][j] = spread[y][x];\n\
    \          }\n        }\n      }\n      cur = std::move(blown);\n    }\n    for\
    \ (int i = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n        ck(cur[i][j]\
    \ == actual[i][j]);\n      }\n    }\n    h = 1 + ri(4);\n    w = 1 + ri(5);\n\
    \    n = h * w;\n    Matrix board(h, std::vector<std::int32_t>(w));\n    for (auto\
    \ &row : board) {\n      for (auto &x : row) {\n        x = 1 + ri(6);\n     \
    \ }\n    }\n    std::vector<std::pair<int, std::int64_t>> ops;\n    for (int i\
    \ = ri(6); i > 0; --i) {\n      ops.push_back({1 + ri(h + 1), ri(21) - 10});\n\
    \    }\n    auto ans = rotating_disc_erasure(board, ops);\n    for (auto [period,\
    \ spin] : ops) {\n      auto moved = board;\n      for (int i = 0; i < h; ++i)\
    \ {\n        if ((i + 1) % period == 0) {\n          for (int j = 0; j < w; ++j)\
    \ {\n            moved[i][(j + spin + 11 * w) % w] = board[i][j];\n          }\n\
    \        }\n      }\n      auto fixed = moved;\n      bool erased = false;\n \
    \     for (int i = 0; i < n; ++i) {\n        for (int j = 0; j < i; ++j) {\n \
    \         bool beside =\n              (i / w == j / w && (abs(i % w - j % w)\
    \ == 1 || abs(i % w - j % w) == w - 1)) ||\n              (i % w == j % w && abs(i\
    \ / w - j / w) == 1);\n          if (beside && moved[i / w][i % w] && moved[i\
    \ / w][i % w] == moved[j / w][j % w]) {\n            fixed[i / w][i % w] = 0;\n\
    \            fixed[j / w][j % w] = 0;\n            erased = true;\n          }\n\
    \        }\n      }\n      if (!erased) {\n        int cnt = 0, sum = 0;\n   \
    \     for (auto &row : moved) {\n          for (int x : row) {\n            if\
    \ (x) {\n              ++cnt;\n              sum += x;\n            }\n      \
    \    }\n        }\n        if (cnt) {\n          double avg = double(sum) / cnt;\n\
    \          for (auto &row : fixed) {\n            for (auto &x : row) {\n    \
    \          if (x) {\n                x += (x < avg) - (x > avg);\n           \
    \   }\n            }\n          }\n        }\n      }\n      board = std::move(fixed);\n\
    \    }\n    ck(ans == board);\n  }\n}\n} // namespace\nint main() {\n  test();\n\
    \  simulations();\n  std::cout << checks << \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/VacantRectangleSizeInventory.hpp
  - daily/algorithm/FenceClearRectangle.hpp
  - daily/algorithm/BlockedRoomLampSight.hpp
  - daily/algorithm/MonochromeGridCycle.hpp
  - daily/algorithm/AdjacentSquareUnitEdits.hpp
  - daily/algorithm/ScoredMarginCells.hpp
  - daily/graph/MinCostFlow.hpp
  - daily/algorithm/ThawingSwanMeeting.hpp
  - daily/algorithm/AirPurifierDustSteps.hpp
  - daily/algorithm/LadderIdentityRepairs.hpp
  - daily/algorithm/RotatingDiscErasure.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_07.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_07.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_07.cpp
- /library/tests/sequence_grid2_07.cpp.html
title: tests/sequence_grid2_07.cpp
---
