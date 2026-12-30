---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BudgetedLossWaiverPath.hpp
    title: "\u8CA0\u91CD\u307F\u3092\u9AD8\u3005 K \u500B\u3060\u3051 0 \u3068\u307F\
      \u306A\u3059\u5358\u8ABF\u8DEF\u6700\u5927\u548C"
  - icon: ':warning:'
    path: daily/algorithm/CoveredRowColumnSelection.hpp
    title: "\u3061\u3087\u3046\u3069 K \u5217\u3067 1 \u3092\u3059\u3079\u3066\u8986\
      \u3048\u308B\u884C\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DownhillSinkLabels.hpp
    title: "\u53B3\u5BC6\u306A\u6A19\u9AD8\u964D\u4E0B\u306E\u6709\u5411\u30B0\u30E9\
      \u30D5\u3067\u5230\u9054\u3059\u308B\u7D42\u70B9\u306E\u4E00\u610F\u6027\u5206\
      \u985E"
  - icon: ':warning:'
    path: daily/algorithm/KnightPassGridRoute.hpp
    title: "\u30CA\u30A4\u30C8\u79FB\u52D5\u56DE\u6570\u306B\u4E0A\u9650\u306E\u3042\
      \u308B\u683C\u5B50\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/LexicographicLitterRoute.hpp
    title: "\u6307\u5B9A\u30BB\u30EB\u306E\u901A\u904E\u6570\u3068\u305D\u306E\u96A3\
      \u63A5\u30BB\u30EB\u306E\u901A\u904E\u6570\u306E\u8F9E\u66F8\u9806\u6700\u77ED\
      \u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/MaskingTapeRegions.hpp
    title: "\u9577\u65B9\u5F62\u96C6\u5408\u3067\u8986\u308F\u308C\u3066\u3044\u306A\
      \u3044\u683C\u5B50\u306E\u56DB\u9023\u7D50\u6210\u5206\u9762\u7A4D"
  - icon: ':warning:'
    path: daily/algorithm/OrderedSkewerPacking.hpp
    title: "\u4E09\u8272\u306E\u6307\u5B9A\u30D1\u30BF\u30FC\u30F3\u3092\u306A\u3059\
      \u6C34\u5E73\u30FB\u5782\u76F4\u4E09\u9023\u7D9A\u30BB\u30EB\u306E\u6700\u5927\
      \u975E\u91CD\u8907\u9078\u629E"
  - icon: ':warning:'
    path: daily/algorithm/OrderedStripeRepainting.hpp
    title: "\u6307\u5B9A\u3057\u305F\u9806\u306E\u6C34\u5E73\u8272\u5E2F\u306B\u5857\
      \u308A\u76F4\u3059\u6700\u5C11\u30DE\u30B9\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RainbowRotationGroups.hpp
    title: "\u5171\u901A\u30E9\u30D9\u30EB\u3092\u8A31\u3059\u6700\u5927\u540C\u5024\
      \u6210\u5206\u306E\u524A\u9664\u30FB\u5217\u5727\u7E2E\u30FB\u5168\u4F53\u56DE\
      \u8EE2"
  - icon: ':warning:'
    path: daily/algorithm/VerticalCorridorDistance.hpp
    title: "\u5217\u3054\u3068\u306E\u901A\u884C\u53EF\u80FD\u306A\u9AD8\u3055\u533A\
      \u9593\u304B\u3089\u4E8C\u70B9\u9593\u8DDD\u96E2\u3092\u5F15\u304F"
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
    \ daily/algorithm/VerticalCorridorDistance.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/VerticalCorridorDistance.hpp\"\n#include \"\
    ../daily/algorithm/DownhillSinkLabels.hpp\"\n#include \"../daily/algorithm/OrderedStripeRepainting.hpp\"\
    \n#include \"../daily/algorithm/LexicographicLitterRoute.hpp\"\n#include \"../daily/algorithm/KnightPassGridRoute.hpp\"\
    \n#include \"../daily/algorithm/CoveredRowColumnSelection.hpp\"\n#include \"../daily/algorithm/BudgetedLossWaiverPath.hpp\"\
    \n#include \"../daily/algorithm/OrderedSkewerPacking.hpp\"\n#include \"../daily/algorithm/MaskingTapeRegions.hpp\"\
    \n#include \"../daily/algorithm/RainbowRotationGroups.hpp\"\n#include <iostream>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily::board;\nnamespace\
    \ {\nint checks = 0;\nvoid ck(bool b) {\n  if (!b) {\n    throw std::logic_error(\"\
    case \" + std::to_string(checks));\n  }\n  ++checks;\n}\nstd::mt19937 gen(202624);\n\
    int rd(int n) { return gen() % n; }\nint man(int i, int j, int w) { return std::abs(i\
    \ / w - j / w) + std::abs(i % w - j % w); }\nvoid corridors() {\n  for (int it\
    \ = 0; it < 220; ++it) {\n    int n = 1 + rd(7), w = 6;\n    std::vector<std::pair<int,\
    \ int>> ranges;\n    for (int i = 0; i < n; ++i) {\n      int mid =\n        \
    \  i ? ranges.back().first + rd(ranges.back().second - ranges.back().first + 1)\
    \ : rd(w);\n      int lo = rd(mid + 1), hi = mid + rd(w - mid);\n      ranges.emplace_back(lo,\
    \ hi);\n    }\n    VerticalCorridorDistance index(ranges);\n    auto ok = [&](int\
    \ i) { return ranges[i / w].first <= i % w && i % w <= ranges[i / w].second; };\n\
    \    for (int s = 0; s < n * w; ++s) {\n      if (ok(s)) {\n        std::vector<int>\
    \ dist(n * w, -1), q{s};\n        dist[s] = 0;\n        for (std::size_t z = 0;\
    \ z < q.size(); ++z) {\n          int i = q[z];\n          for (int j = 0; j <\
    \ n * w; ++j) {\n            if (ok(j) && man(i, j, w) == 1 && dist[j] < 0) {\n\
    \              dist[j] = dist[i] + 1;\n              q.push_back(j);\n       \
    \     }\n          }\n        }\n        for (int t = 0; t < n * w; ++t) {\n \
    \         if (ok(t)) {\n            ck(index.distance(s / w, s % w, t / w, t %\
    \ w) == dist[t]);\n          }\n        }\n      }\n    }\n  }\n  VerticalCorridorDistance\
    \ extreme({{INT32_MIN, INT32_MAX}});\n  ck(extreme.distance(0, INT32_MIN, 0, INT32_MAX)\
    \ == 4294967295LL);\n}\nvoid ridges() {\n  for (int it = 0; it < 550; ++it) {\n\
    \    int h = 1 + rd(5), w = 1 + rd(5), n = h * w;\n    Matrix a(h, std::vector<std::int32_t>(w));\n\
    \    for (auto &row : a) {\n      for (auto &x : row) {\n        x = rd(9);\n\
    \      }\n    }\n    auto v = downhill_sink_labels(a);\n    for (int s = 0; s\
    \ < n; ++s) {\n      std::set<int> reachable{s}, sinks;\n      std::vector<int>\
    \ q{s};\n      for (std::size_t z = 0; z < q.size(); ++z) {\n        int i = q[z],\
    \ next = 0;\n        for (int j = 0; j < n; ++j) {\n          if (man(i, j, w)\
    \ == 1 && a[j / w][j % w] < a[i / w][i % w]) {\n            ++next;\n        \
    \    if (reachable.insert(j).second) {\n              q.push_back(j);\n      \
    \      }\n          }\n        }\n        if (!next) {\n          sinks.insert(i);\n\
    \        }\n      }\n      ck(v[s / w][s % w] == (sinks.size() == 1 ? *sinks.begin()\
    \ : -1));\n    }\n  }\n}\nvoid bands() {\n  for (int it = 0; it < 800; ++it) {\n\
    \    int h = 1 + rd(7), w = rd(6), k = rd(h + 2);\n    std::string p;\n    while\
    \ (int(p.size()) < k) {\n      p += char('A' + rd(3));\n    }\n    Bits a(h, std::string(w,\
    \ 'A'));\n    for (auto &row : a) {\n      for (auto &x : row) {\n        x +=\
    \ rd(4);\n      }\n    }\n    auto x = ordered_stripe_repainting(a, p);\n    int\
    \ want = 1000000;\n    for (int mask = 0; mask < 1 << (h - 1); ++mask) {\n   \
    \   if (1 + std::popcount(unsigned(mask)) == k) {\n        int j = 0, v = 0;\n\
    \        for (int r = 0; r < h; ++r) {\n          if (r && ((mask >> (r - 1))\
    \ & 1)) {\n            ++j;\n          }\n          for (char c : a[r]) {\n  \
    \          v += c != p[j];\n          }\n        }\n        want = std::min(want,\
    \ v);\n      }\n    }\n    ck(bool(x) == (want < 1000000));\n    if (x) {\n  \
    \    ck(x->first == want && int(x->second.size()) == k && x->second[0] == 0);\n\
    \      int score = 0;\n      for (int j = 0; j < k; ++j) {\n        int e = j\
    \ + 1 < k ? x->second[j + 1] : h;\n        ck(0 <= x->second[j] && x->second[j]\
    \ < e && e <= h);\n        for (int r = x->second[j]; r < e; ++r) {\n        \
    \  for (char c : a[r]) {\n            score += c != p[j];\n          }\n     \
    \   }\n      }\n      ck(score == want);\n    }\n  }\n}\nvoid roads() {\n  for\
    \ (int it = 0; it < 450; ++it) {\n    int h = 1 + rd(4), w = 1 + rd(4), n = h\
    \ * w, s = rd(n), t = rd(n), k = rd(4);\n    Bits a(h, std::string(w, '.')), b(h,\
    \ std::string(w, '0'));\n    for (int i = 0; i < n; ++i) {\n      a[i / w][i %\
    \ w] = \".g#\"[rd(3)];\n      if (i == s || i == t) {\n        a[i / w][i % w]\
    \ = '.';\n      }\n      b[i / w][i % w] = a[i / w][i % w] == '#' ? '1' : '0';\n\
    \    }\n    Cell S{s / w, s % w}, T{t / w, t % w};\n    constexpr int inf = 999999;\n\
    \    std::vector<int> shortest(n, inf);\n    shortest[s] = 0;\n    for (int step\
    \ = 0; step < n - 1; ++step) {\n      auto next = shortest;\n      for (int i\
    \ = 0; i < n; ++i) {\n        for (int j = 0; j < n; ++j) {\n          if (man(i,\
    \ j, w) == 1 && a[j / w][j % w] != '#') {\n            int v = 0;\n          \
    \  if (j != s && j != t) {\n              if (a[j / w][j % w] == 'g') {\n    \
    \            v = n + 1;\n              } else {\n                for (int x =\
    \ 0; x < n; ++x) {\n                  if (man(j, x, w) == 1 && a[x / w][x % w]\
    \ == 'g') {\n                    v = 1;\n                  }\n               \
    \ }\n              }\n            }\n            next[j] = std::min(next[j], shortest[i]\
    \ + v);\n          }\n        }\n      }\n      shortest.swap(next);\n    }\n\
    \    auto z = lexicographic_litter_route(a, S, T);\n    ck(bool(z) == (shortest[t]\
    \ != inf));\n    if (z) {\n      ck(z->first * (n + 1) + z->second == shortest[t]);\n\
    \    }\n    std::vector<int> dist(n * (k + 1), inf);\n    dist[s] = 0;\n    for\
    \ (int step = 0; step < n - 1; ++step) {\n      auto next = dist;\n      for (int\
    \ h0 = 0; h0 <= k; ++h0) {\n        for (int i = 0; i < n; ++i) {\n          for\
    \ (int j = 0; j < n; ++j) {\n            if (b[j / w][j % w] == '0') {\n     \
    \         int dy = std::abs(i / w - j / w), dx = std::abs(i % w - j % w), leap\
    \ = dx * dy == 2;\n              if (dx + dy == 1 || (leap && h0 < k)) {\n   \
    \             int nd = (h0 + leap) * n + j;\n                next[nd] = std::min(next[nd],\
    \ dist[h0 * n + i] + 1);\n              }\n            }\n          }\n      \
    \  }\n      }\n      dist.swap(next);\n    }\n    int ans = inf;\n    for (int\
    \ j = 0; j <= k; ++j) {\n      ans = std::min(ans, dist[j * n + t]);\n    }\n\
    \    ck(knight_pass_grid_route(b, S, T, k) == (ans == inf ? -1 : ans));\n  }\n\
    }\nvoid selections() {\n  for (int i = 0; i < 700; ++i) {\n    int h = 1 + rd(7),\
    \ w = rd(7), k = rd(w + 1);\n    Bits a(h, std::string(w, '0'));\n    for (auto\
    \ &row : a) {\n      for (auto &x : row) {\n        x += rd(2);\n      }\n   \
    \ }\n    auto score = [&](const std::vector<int> &sel) {\n      int cnt = 0;\n\
    \      for (const auto &row : a) {\n        bool ok = true;\n        for (int\
    \ c = 0; c < w; ++c) {\n          if (row[c] == '1' && std::find(sel.begin(),\
    \ sel.end(), c) == sel.end()) {\n            ok = false;\n          }\n      \
    \  }\n        cnt += ok;\n      }\n      return cnt;\n    };\n    int want = -1;\n\
    \    for (int m = 0; m < 1 << w; ++m) {\n      std::vector<int> s;\n      for\
    \ (int j = 0; j < w; ++j) {\n        if (m >> j & 1) {\n          s.push_back(j);\n\
    \        }\n      }\n      if (int(s.size()) == k) {\n        want = std::max(want,\
    \ score(s));\n      }\n    }\n    auto [v, c] = covered_row_column_selection(a,\
    \ k);\n    ck(v == want && int(c.size()) == k && v == score(c));\n  }\n}\nvoid\
    \ waiver() {\n  for (int it = 0; it < 800; ++it) {\n    int h = 1 + rd(5), w =\
    \ 1 + rd(5), k = rd(7);\n    Matrix b(h, std::vector<std::int32_t>(w));\n    for\
    \ (auto &row : b) {\n      for (auto &x : row) {\n        x = rd(19) - 11;\n \
    \     }\n    }\n    std::int64_t best = std::numeric_limits<std::int64_t>::min();\n\
    \    for (int m = 0; m < 1 << (h + w - 2); ++m) {\n      if (std::popcount(unsigned(m))\
    \ == h - 1) {\n        std::vector<int> neg;\n        int r = 0, c = 0;\n    \
    \    std::int64_t val = 0;\n        for (int e = 0; e < h + w - 1; ++e) {\n  \
    \        val += b[r][c];\n          if (b[r][c] < 0) {\n            neg.push_back(b[r][c]);\n\
    \          }\n          if (m >> e & 1) {\n            ++r;\n          } else\
    \ {\n            ++c;\n          }\n        }\n        std::sort(neg.begin(),\
    \ neg.end());\n        for (int j = 0; j < std::min(k, int(neg.size())); ++j)\
    \ {\n          val -= neg[j];\n        }\n        best = std::max(best, val);\n\
    \      }\n    }\n    ck(budgeted_loss_waiver_path(b, k) == best);\n  }\n}\nvoid\
    \ skewers() {\n  for (int it = 0; it < 1600; ++it) {\n    int h = 1 + rd(5), w\
    \ = 1 + rd(6);\n    Bits a(h, std::string(w, 'R'));\n    for (int r = 0; r < h;\
    \ ++r) {\n      for (int c = 0; c < w; ++c) {\n        a[r][c] = std::string(\"\
    RGW\")[(it % 3 ? (r + c + rd(2)) : rd(3)) % 3];\n      }\n    }\n    std::vector<unsigned>\
    \ cand;\n    for (int i = 0; i < h * w; ++i) {\n      for (int d : {1, w}) {\n\
    \        if (d == 1 && i % w + 2 >= w) {\n          continue;\n        }\n   \
    \     if (i + 2 * d >= h * w) {\n          continue;\n        }\n        if (a[i\
    \ / w][i % w] == 'R' && a[(i + d) / w][(i + d) % w] == 'G' &&\n            a[(i\
    \ + 2 * d) / w][(i + 2 * d) % w] == 'W') {\n          cand.push_back((1U << i)\
    \ | (1U << (i + d)) | (1U << (i + 2 * d)));\n        }\n      }\n    }\n    if\
    \ (w == 1) {\n      cand.clear();\n      for (int i = 0; i + 2 < h; ++i) {\n \
    \       if (a[i][0] == 'R' && a[i + 1][0] == 'G' && a[i + 2][0] == 'W') {\n  \
    \        cand.push_back(7u << i);\n        }\n      }\n    }\n    auto best =\
    \ [&](auto &&self, int j, unsigned mask) -> int {\n      if (j == int(cand.size()))\
    \ {\n        return 0;\n      }\n      int no = self(self, j + 1, mask);\n   \
    \   if (!(mask & cand[j])) {\n        return std::max(no, 1 + self(self, j + 1,\
    \ mask | cand[j]));\n      }\n      return no;\n    };\n    ck(ordered_skewer_packing(a)\
    \ == best(best, 0, 0));\n  }\n}\nvoid tape() {\n  for (int it = 0; it < 1000;\
    \ ++it) {\n    int w = 1 + rd(8), h = 1 + rd(8);\n    std::vector<std::array<int,\
    \ 4>> rs;\n    std::vector<int> g(w * h);\n    for (int j = 0, n = rd(8); j <\
    \ n; ++j) {\n      int l = rd(w), u = rd(h), r = l + 1 + rd(w - l), b = u + 1\
    \ + rd(h - u);\n      rs.push_back({l, u, r, b});\n      for (int y = u; y < b;\
    \ ++y) {\n        for (int x = l; x < r; ++x) {\n          g[y * w + x] = 1;\n\
    \        }\n      }\n    }\n    std::vector<std::int64_t> ans;\n    for (int i\
    \ = 0; i < h * w; ++i) {\n      if (!g[i]) {\n        std::vector<int> q{i};\n\
    \        g[i] = 1;\n        for (std::size_t z = 0; z < q.size(); ++z) {\n   \
    \       for (int j = 0; j < h * w; ++j) {\n            if (!g[j] && man(j, q[z],\
    \ w) == 1) {\n              q.push_back(j);\n              g[j] = 1;\n       \
    \     }\n          }\n        }\n        ans.push_back(q.size());\n      }\n \
    \   }\n    std::sort(ans.begin(), ans.end());\n    ck(masking_tape_regions(w,\
    \ h, rs) == ans);\n  }\n}\nstd::pair<std::int64_t, Matrix> play(Matrix a) {\n\
    \  int n = a.size();\n  std::int64_t score = 0;\n  auto grav = [&]() {\n    bool\
    \ moved = true;\n    while (moved) {\n      moved = false;\n      for (int r =\
    \ 0; r + 1 < n; ++r) {\n        for (int c = 0; c < n; ++c) {\n          if (a[r][c]\
    \ >= 0 && a[r + 1][c] == -2) {\n            std::swap(a[r][c], a[r + 1][c]);\n\
    \            moved = true;\n          }\n        }\n      }\n    }\n  };\n  while\
    \ (true) {\n    std::array<int, 3> best{1, 0, -1};\n    std::set<int> choice;\n\
    \    for (int seed = 0; seed < n * n; ++seed) {\n      if (a[seed / n][seed %\
    \ n] > 0) {\n        int col = a[seed / n][seed % n];\n        std::set<int> group{seed};\n\
    \        for (int rep = 0; rep < n * n; ++rep) {\n          for (int x = 0; x\
    \ < n * n; ++x) {\n            if (!group.contains(x) && (a[x / n][x % n] == 0\
    \ || a[x / n][x % n] == col)) {\n              for (int y : group) {\n       \
    \         if (man(x, y, n) == 1) {\n                  group.insert(x);\n     \
    \             break;\n                }\n              }\n            }\n    \
    \      }\n        }\n        int sep = 0, first = n * n;\n        for (int j :\
    \ group) {\n          if (a[j / n][j % n] == 0) {\n            ++sep;\n      \
    \    } else {\n            first = std::min(first, j);\n          }\n        }\n\
    \        std::array<int, 3> key{int(group.size()), sep, first};\n        if (group.size()\
    \ >= 2 && key > best) {\n          best = key;\n          choice = group;\n  \
    \      }\n      }\n    }\n    if (choice.empty()) {\n      break;\n    }\n   \
    \ score += int(choice.size() * choice.size());\n    for (int i : choice) {\n \
    \     a[i / n][i % n] = -2;\n    }\n    grav();\n    for (int r = 0; r < n; ++r)\
    \ {\n      for (int c = 0; c < r; ++c) {\n        std::swap(a[r][c], a[c][r]);\n\
    \      }\n    }\n    std::reverse(a.begin(), a.end());\n    grav();\n  }\n  return\
    \ {score, a};\n}\nvoid games() {\n  for (int i = 0; i < 450; ++i) {\n    int n\
    \ = 1 + rd(4);\n    Matrix a(n, std::vector<std::int32_t>(n));\n    for (auto\
    \ &row : a) {\n      for (auto &x : row) {\n        x = rd(6) - 2;\n      }\n\
    \    }\n    ck(rainbow_rotation_groups(a) == play(a));\n  }\n}\n} // namespace\n\
    int main() {\n  corridors();\n  ridges();\n  bands();\n  roads();\n  selections();\n\
    \  waiver();\n  skewers();\n  tape();\n  games();\n  std::cout << checks << \"\
    \ independent checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/VerticalCorridorDistance.hpp
  - daily/algorithm/DownhillSinkLabels.hpp
  - daily/algorithm/OrderedStripeRepainting.hpp
  - daily/algorithm/LexicographicLitterRoute.hpp
  - daily/algorithm/KnightPassGridRoute.hpp
  - daily/algorithm/CoveredRowColumnSelection.hpp
  - daily/algorithm/BudgetedLossWaiverPath.hpp
  - daily/algorithm/OrderedSkewerPacking.hpp
  - daily/algorithm/MaskingTapeRegions.hpp
  - daily/algorithm/RainbowRotationGroups.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_24.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_24.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_24.cpp
- /library/tests/sequence_grid2_24.cpp.html
title: tests/sequence_grid2_24.cpp
---
