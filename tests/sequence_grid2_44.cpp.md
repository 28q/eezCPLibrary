---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BaselineCirclePacking.hpp
    title: "\u5168\u5186\u3092\u5E95\u8FBA\u306B\u63A5\u3057\u3066\u7BB1\u306B\u7D0D\
      \u3081\u308B\u6700\u5C0F\u5E45\u3068\u914D\u7F6E\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ChosenClusterGravity.hpp
    title: "\u9078\u3093\u3060\u540C\u5024\u6210\u5206\u3092\u6D88\u3057\u3066\u4E0B\
      \u8A70\u3081\u30FB\u5DE6\u8A70\u3081\u3059\u308B\u6307\u793A\u5217\u3092\u518D\
      \u751F\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DiceSilhouettePips.hpp
    title: "\u753B\u50CF\u306E\u30B5\u30A4\u30B3\u30ED\u3054\u3068\u306B\u72EC\u7ACB\
      \u3057\u305F\u76EE\u306E\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EvenNeighborhoodCompletion.hpp
    title: "\u5404\u30BB\u30EB\u306E\u4E0A\u4E0B\u5DE6\u53F3\u306E1\u306E\u500B\u6570\
      \u3092\u5076\u6570\u306B\u3059\u308B\u6700\u5C11\u8FFD\u52A0\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/FleetDamageRegister.hpp
    title: "\u65E2\u77E5\u306E\u8239\u4F53\u3078\u306E\u640D\u50B7\u66F4\u65B0\u5F8C\
      \u306B\u751F\u5B58\u3059\u308B\u8239\u306E\u6570\u3092\u8FD4\u3059"
  - icon: ':warning:'
    path: daily/algorithm/KnightThreatKingRoute.hpp
    title: "\u56FA\u5B9A\u30CA\u30A4\u30C8\u306E\u5229\u304D\u3092\u907F\u3051\u308B\
      \u30AD\u30F3\u30B0\u306E\u6700\u77ED\u7D4C\u8DEF\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MatchstickSquareRemoval.hpp
    title: "\u5168\u3066\u306E\u8EF8\u5E73\u884C\u6B63\u65B9\u5F62\u3092\u58CA\u3059\
      \u6700\u5C11\u306E\u30DE\u30C3\u30C1\u68D2\u9664\u53BB\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RegularPolygonAxisBox.hpp
    title: "\u6B63\u591A\u89D2\u5F62\u306E3\u9802\u70B9\u304B\u3089\u6700\u5C0F\u306E\
      \u8EF8\u5E73\u884C\u5916\u67A0\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RotatedBoardWrap.hpp
    title: "\u56DE\u8EE2\u3057\u305F\u975E\u91CD\u8907\u9577\u65B9\u5F62\u7FA4\u3092\
      \u5305\u3080\u51F8\u5916\u67A0\u306E\u9762\u7A4D\u3068\u5145\u586B\u7387\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeLineRotationPuzzle.hpp
    title: "\u5404\u884C\u306E\u53F3\u5FAA\u74B0\u3068\u5404\u5217\u306E\u4E0A\u5FAA\
      \u74B0\u30673\xD73\u76E4\u3092\u6574\u5217\u3059\u308B\u6700\u77ED\u624B\u9806\
      \u3092\u6C42\u3081\u308B"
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
    \ daily/algorithm/EvenNeighborhoodCompletion.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "#include \"../daily/algorithm/EvenNeighborhoodCompletion.hpp\"\n#include\
    \ \"../daily/algorithm/KnightThreatKingRoute.hpp\"\n#include \"../daily/algorithm/ThreeLineRotationPuzzle.hpp\"\
    \n#include \"../daily/algorithm/RotatedBoardWrap.hpp\"\n#include \"../daily/algorithm/BaselineCirclePacking.hpp\"\
    \n#include \"../daily/algorithm/RegularPolygonAxisBox.hpp\"\n#include \"../daily/algorithm/ChosenClusterGravity.hpp\"\
    \n#include \"../daily/algorithm/DiceSilhouettePips.hpp\"\n#include \"../daily/algorithm/FleetDamageRegister.hpp\"\
    \n#include \"../daily/algorithm/MatchstickSquareRemoval.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\n#include <set>\nusing namespace eez::daily::board;\n\
    int checks;\nvoid ck(bool x) {\n  assert(x);\n  ++checks;\n}\nint main() {\n \
    \ std::mt19937 rng(8987);\n  auto R = [&](int n) { return int(rng() % n); };\n\
    \  for (int h = 1; h <= 3; ++h) {\n    for (int w = 1; w <= 4; ++w) {\n      int\
    \ n = h * w;\n      std::vector<unsigned> good;\n      for (unsigned m = 0; m\
    \ < (1U << n); ++m) {\n        bool ok = true;\n        for (int p = 0; p < n;\
    \ ++p) {\n          int count = 0;\n          for (int q = 0; q < n; ++q) {\n\
    \            if (std::abs(p / w - q / w) + std::abs(p % w - q % w) == 1) {\n \
    \             count += m >> q & 1U;\n            }\n          }\n          ok\
    \ &= count % 2 == 0;\n        }\n        if (ok) {\n          good.push_back(m);\n\
    \        }\n      }\n      for (unsigned m = 0; m < (1U << n); ++m) {\n      \
    \  Bits a(h, std::string(w, '0'));\n        for (int p = 0; p < n; ++p) {\n  \
    \        a[p / w][p % w] += m >> p & 1U;\n        }\n        int best = n + 1;\n\
    \        for (auto g : good) {\n          if ((g & m) == m) {\n            best\
    \ = std::min(best, std::popcount(g ^ m));\n          }\n        }\n        auto\
    \ z = even_neighborhood_completion(a);\n        if (z) {\n          unsigned val\
    \ = 0;\n          for (int p = 0; p < n; ++p) {\n            val |= unsigned(z->board[p\
    \ / w][p % w] - '0') << p;\n          }\n          ck(std::find(good.begin(),\
    \ good.end(), val) != good.end() && (val & m) == m &&\n             z->added ==\
    \ best);\n        } else {\n          ck(best > n);\n        }\n      }\n    }\n\
    \  }\n  for (int t = 0; t < 1100; ++t) {\n    int h = 1 + R(4), w = 2 + R(4),\
    \ n = h * w, s = R(n), e = R(n - 1);\n    if (e >= s) {\n      ++e;\n    }\n \
    \   Bits a(h, std::string(w, '.'));\n    for (auto &r : a) {\n      for (auto\
    \ &x : r) {\n        if (R(5) == 0) {\n          x = 'Z';\n        }\n      }\n\
    \    }\n    a[s / w][s % w] = 'A';\n    a[e / w][e % w] = 'B';\n    auto free\
    \ = [&](int p) {\n      if (p == s || p == e) {\n        return true;\n      }\n\
    \      if (a[p / w][p % w] == 'Z') {\n        return false;\n      }\n      for\
    \ (int q = 0; q < n; ++q) {\n        if (a[q / w][q % w] == 'Z' && std::abs(q\
    \ / w - p / w) * std::abs(q % w - p % w) == 2) {\n          return false;\n  \
    \      }\n      }\n      return true;\n    };\n    std::vector<int> d(n, 9999);\n\
    \    d[s] = 0;\n    for (int rep = 0; rep < n; ++rep) {\n      for (int p = 0;\
    \ p < n; ++p) {\n        if (free(p)) {\n          for (int q = 0; q < n; ++q)\
    \ {\n            if (free(q) && std::abs(p / w - q / w) <= 1 && std::abs(p % w\
    \ - q % w) <= 1) {\n              d[q] = std::min(d[q], 1 + d[p]);\n         \
    \   }\n          }\n        }\n      }\n    }\n    auto z = knight_threat_king_route(a);\n\
    \    if (!z) {\n      ck(d[e] == 9999);\n      continue;\n    }\n    bool valid\
    \ = z->front() == (Cell{s / w, s % w}) && z->back() == (Cell{e / w, e % w});\n\
    \    for (std::size_t i = 1; i < z->size(); ++i) {\n      auto p = (*z)[i - 1],\
    \ q = (*z)[i];\n      valid &= std::max(std::abs(q.r - p.r), std::abs(q.c - p.c))\
    \ == 1 && free(q.r * w + q.c);\n    }\n    ck(valid && int(z->size()) == d[e]\
    \ + 1);\n  }\n  using A = std::array<int, 9>;\n  A goal{1, 2, 3, 4, 5, 6, 7, 8,\
    \ 9};\n  auto shift = [](A a, int v, bool rev) {\n    auto b = a;\n    for (int\
    \ i = 0; i < 3; ++i) {\n      if (v < 3) {\n        b[3 * v + (i + (rev ? 2 :\
    \ 1)) % 3] = a[3 * v + i];\n      } else {\n        b[3 * ((i + (rev ? 1 : 2))\
    \ % 3) + v - 3] = a[3 * i + v - 3];\n      }\n    }\n    return b;\n  };\n  std::map<A,\
    \ int> dist{{goal, 0}};\n  std::vector<A> front{goal};\n  for (std::size_t i =\
    \ 0; i < front.size(); ++i) {\n    auto a = front[i];\n    if (dist[a] == 5) {\n\
    \      continue;\n    }\n    for (int t = 0; t < 6; ++t) {\n      auto b = shift(a,\
    \ t, true);\n      if (dist.emplace(b, dist[a] + 1).second) {\n        front.push_back(b);\n\
    \      }\n    }\n  }\n  for (auto a : front) {\n    auto v = three_line_rotation_puzzle(a);\n\
    \    ck(v && int(v->size()) == dist[a]);\n    for (int t : *v) {\n      a = shift(a,\
    \ t, false);\n    }\n    ck(a == goal);\n  }\n  std::swap(goal[0], goal[1]);\n\
    \  ck(!three_line_rotation_puzzle(goal));\n  auto eq = [](long double a, long\
    \ double b) {\n    return std::abs(a - b) < 1e-8L * (1 + std::abs(a) + std::abs(b));\n\
    \  };\n  for (int t = 0; t < 600; ++t) {\n    int n = 1 + R(10), gap = R(5), w\
    \ = 1 + R(9), h = 1 + R(9), deg = R(360);\n    long double angle = -deg * std::acos(-1.L)\
    \ / 180;\n    std::vector<WrappedBoard> b;\n    for (int i = 0; i < n; ++i) {\n\
    \      b.push_back({i * (w + gap) * std::cos(angle), i * (w + gap) * std::sin(angle),\n\
    \                   static_cast<long double>(w), static_cast<long double>(h),\n\
    \                   static_cast<long double>(deg)});\n    }\n    auto z = rotated_board_wrap(b);\n\
    \    ck(eq(z.area, n * w * h) && eq(z.frame, h * (n * w + (n - 1) * gap)) &&\n\
    \       eq(z.utilization, z.area / z.frame));\n  }\n  for (int t = 0; t < 500;\
    \ ++t) {\n    int n = 1 + R(7);\n    std::vector<long double> r(n);\n    for (auto\
    \ &v : r) {\n      v = 1 + R(8);\n    }\n    auto z = baseline_circle_packing(r);\n\
    \    std::vector<int> perm(n);\n    for (int i = 0; i < n; ++i) {\n      perm[i]\
    \ = i;\n    }\n    long double best = 1e30L;\n    do {\n      std::vector<std::vector<long\
    \ double>> d(n + 2, std::vector<long double>(n + 2, -1e30L));\n      for (int\
    \ i = 0; i < n; ++i) {\n        d[0][i + 1] = d[i + 1][n + 1] = r[perm[i]];\n\
    \        for (int j = i + 1; j < n; ++j) {\n          d[i + 1][j + 1] = std::sqrt((r[perm[i]]\
    \ + r[perm[j]]) * (r[perm[i]] + r[perm[j]]) -\n                              \
    \        (r[perm[i]] - r[perm[j]]) * (r[perm[i]] - r[perm[j]]));\n        }\n\
    \      }\n      for (int k = 1; k <= n; ++k) {\n        for (int i = 0; i < k;\
    \ ++i) {\n          for (int j = k + 1; j <= n + 1; ++j) {\n            d[i][j]\
    \ = std::max(d[i][j], d[i][k] + d[k][j]);\n          }\n        }\n      }\n \
    \     best = std::min(best, d[0][n + 1]);\n    } while (std::next_permutation(perm.begin(),\
    \ perm.end()));\n    ck(eq(z.width, best));\n    for (int i = 0; i < n; ++i) {\n\
    \      ck(z.x[i] + 1e-9L >= r[i] && z.x[i] + r[i] <= z.width + 1e-9L);\n     \
    \ for (int j = 0; j < i; ++j) {\n        auto dx = z.x[i] - z.x[j], dy = r[i]\
    \ - r[j];\n        ck(dx * dx + dy * dy + 1e-8L >= (r[i] + r[j]) * (r[i] + r[j]));\n\
    \      }\n    }\n  }\n  for (int t = 0; t < 1500; ++t) {\n    int n = 3 + R(38),\
    \ x = R(80) - 40, y = R(80) - 40, r = 1 + R(20);\n    long double phi = R(1000)\
    \ * 0.003L;\n    std::vector<RegularBoxPoint> a;\n    for (int i = 0; i < n; ++i)\
    \ {\n      auto theta = phi + i * 2 * std::acos(-1.L) / n;\n      a.push_back({x\
    \ + r * std::cos(theta), y + r * std::sin(theta)});\n    }\n    std::shuffle(a.begin(),\
    \ a.end(), rng);\n    auto b = regular_polygon_axis_box(n, a[0], a[1], a[2]);\n\
    \    long double xmin = a[0].x, xmax = xmin, ymin = a[0].y, ymax = ymin;\n   \
    \ for (auto p : a) {\n      xmin = std::min(xmin, p.x);\n      xmax = std::max(xmax,\
    \ p.x);\n      ymin = std::min(ymin, p.y);\n      ymax = std::max(ymax, p.y);\n\
    \    }\n    ck(eq(b.xmin, xmin) && eq(b.xmax, xmax) && eq(b.ymin, ymin) && eq(b.ymax,\
    \ ymax));\n  }\n  auto region = [](const Bits &a, int p, auto eligible) {\n  \
    \  int h = a.size(), w = a.front().size();\n    std::set<int> s{p};\n    for (int\
    \ rep = 0; rep < h * w; ++rep) {\n      for (int q = 0; q < h * w; ++q) {\n  \
    \      if (eligible(a[q / w][q % w])) {\n          for (int v : s) {\n       \
    \     if (std::abs(v / w - q / w) + std::abs(v % w - q % w) == 1) {\n        \
    \      s.insert(q);\n              break;\n            }\n          }\n      \
    \  }\n      }\n    }\n    return s;\n  };\n  for (int t = 0; t < 900; ++t) {\n\
    \    int h = 1 + R(4), w = 1 + R(5);\n    Bits b(h, std::string(w, 'a'));\n  \
    \  for (auto &r : b) {\n      for (auto &v : r) {\n        v = char('a' + R(4));\n\
    \      }\n    }\n    auto ref = b;\n    std::vector<Cell> moves;\n    std::vector<int>\
    \ gone;\n    for (int i = 0; i < 10; ++i) {\n      Cell p{R(h), R(w)};\n     \
    \ moves.push_back(p);\n      gone.push_back(0);\n      char x = ref[p.r][p.c];\n\
    \      if (x == '.') {\n        continue;\n      }\n      auto s = region(ref,\
    \ p.r * w + p.c, [&](char v) { return v == x; });\n      if (s.size() < 2) {\n\
    \        continue;\n      }\n      gone.back() = s.size();\n      for (int q :\
    \ s) {\n        ref[q / w][q % w] = '.';\n      }\n      for (int k = 0; k < h;\
    \ ++k) {\n        for (int r = 1; r < h; ++r) {\n          for (int c = 0; c <\
    \ w; ++c) {\n            if (ref[r][c] == '.') {\n              std::swap(ref[r][c],\
    \ ref[r - 1][c]);\n            }\n          }\n        }\n      }\n      for (int\
    \ k = 0; k < w; ++k) {\n        for (int c = 0; c + 1 < w; ++c) {\n          if\
    \ (ref[h - 1][c] == '.') {\n            for (int r = 0; r < h; ++r) {\n      \
    \        std::swap(ref[r][c], ref[r][c + 1]);\n            }\n          }\n  \
    \      }\n      }\n    }\n    auto z = chosen_cluster_gravity(b, moves);\n   \
    \ ck(z.board == ref && z.removed == gone);\n  }\n  for (int t = 0; t < 1700; ++t)\
    \ {\n    int h = 1 + R(5), w = 1 + R(5);\n    Bits a(h, std::string(w, '.'));\n\
    \    for (auto &r : a) {\n      for (auto &v : r) {\n        v = \".*X\"[R(3)];\n\
    \      }\n    }\n    auto z = dice_silhouette_pips(a);\n    std::set<int> seen;\n\
    \    int n = 0;\n    for (int p = 0; p < h * w; ++p) {\n      if (a[p / w][p %\
    \ w] != '.' && !seen.contains(p)) {\n        auto body = region(a, p, [](char\
    \ x) { return x != '.'; });\n        std::set<int> dots;\n        int k = 0;\n\
    \        for (int q : body) {\n          if (a[q / w][q % w] == 'X' && !dots.contains(q))\
    \ {\n            auto d = region(a, q, [](char x) { return x == 'X'; });\n   \
    \         dots.insert(d.begin(), d.end());\n            ++k;\n          }\n  \
    \      }\n        ck(z[n].cells == int(body.size()) && z[n].pips == k);\n    \
    \    ++n;\n        seen.insert(body.begin(), body.end());\n      }\n    }\n  \
    \  ck(n == int(z.size()));\n  }\n  for (int t = 0; t < 950; ++t) {\n    int h\
    \ = 1 + R(4), w = 1 + R(4);\n    Bits a(h, std::string(w, '.'));\n    for (auto\
    \ &r : a) {\n      for (auto &v : r) {\n        v = \".@x\"[R(3)];\n      }\n\
    \    }\n    FleetDamageRegister z(a);\n    auto count = [&]() {\n      std::set<int>\
    \ seen;\n      int k = 0;\n      for (int p = 0; p < h * w; ++p) {\n        if\
    \ (a[p / w][p % w] == 'x' && !seen.contains(p)) {\n          auto v = region(a,\
    \ p, [](char c) { return c != '.'; });\n          seen.insert(v.begin(), v.end());\n\
    \          ++k;\n        }\n      }\n      return k;\n    };\n    for (int it\
    \ = 0; it < 10; ++it) {\n      int r = R(h), c = R(w), before = count();\n   \
    \   if (a[r][c] == 'x') {\n        a[r][c] = '@';\n      }\n      int after =\
    \ count();\n      ck(z.afloat() == before && z.hit({r, c}) == (after < before)\
    \ && z.afloat() == after);\n    }\n  }\n  for (int n = 1; n <= 2; ++n) {\n   \
    \ int s = 2 * n + 1, e = 2 * n * (n + 1);\n    std::vector<unsigned> squares;\n\
    \    for (int k = 1; k <= n; ++k) {\n      for (int y = 0; y + k <= n; ++y) {\n\
    \        for (int x = 0; x + k <= n; ++x) {\n          unsigned m = 0;\n     \
    \     for (int j = 0; j < e; ++j) {\n            int yy = j / s, xx = j % s;\n\
    \            if (xx < n) {\n              if ((yy == y || yy == y + k) && x <=\
    \ xx && xx < x + k) {\n                m |= 1U << j;\n              }\n      \
    \      } else if ((xx - n == x || xx - n == x + k) && y <= yy && yy < y + k) {\n\
    \              m |= 1U << j;\n            }\n          }\n          squares.push_back(m);\n\
    \        }\n      }\n    }\n    unsigned lim = 1U << e;\n    std::vector<int>\
    \ d(lim, 100);\n    for (unsigned u = 0; u < lim; ++u) {\n      bool ok =\n  \
    \        std::none_of(squares.begin(), squares.end(), [&](unsigned k) { return\
    \ (k & u) == k; });\n      if (ok) {\n        d[u] = 0;\n      } else {\n    \
    \    for (int j = 0; j < e; ++j) {\n          if (u >> j & 1U) {\n           \
    \ d[u] = std::min(d[u], 1 + d[u ^ (1U << j)]);\n          }\n        }\n     \
    \ }\n      std::vector<int> miss;\n      for (int j = 0; j < e; ++j) {\n     \
    \   if (!(u >> j & 1U)) {\n          miss.push_back(j);\n        }\n      }\n\
    \      auto v = matchstick_square_removal(n, miss);\n      unsigned z = u;\n \
    \     for (int edge : v) {\n        z &= ~(1U << edge);\n      }\n      ck(int(v.size())\
    \ == d[u] && d[z] == 0);\n    }\n  }\n  std::cout << checks << \" independent\
    \ grid checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/EvenNeighborhoodCompletion.hpp
  - daily/algorithm/KnightThreatKingRoute.hpp
  - daily/algorithm/ThreeLineRotationPuzzle.hpp
  - daily/algorithm/RotatedBoardWrap.hpp
  - daily/algorithm/BaselineCirclePacking.hpp
  - daily/algorithm/RegularPolygonAxisBox.hpp
  - daily/algorithm/ChosenClusterGravity.hpp
  - daily/algorithm/DiceSilhouettePips.hpp
  - daily/algorithm/FleetDamageRegister.hpp
  - daily/algorithm/MatchstickSquareRemoval.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_44.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_44.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_44.cpp
- /library/tests/sequence_grid2_44.cpp.html
title: tests/sequence_grid2_44.cpp
---
