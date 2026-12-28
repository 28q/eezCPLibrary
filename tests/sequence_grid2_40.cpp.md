---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CenteredUniformSquareIndex.hpp
    title: "\u5404\u30BB\u30EB\u3092\u4E2D\u5FC3\u3068\u3059\u308B\u6700\u5927\u306E\
      \u5358\u8272\u6B63\u65B9\u5F62\u3092\u524D\u8A08\u7B97\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ColorWheelMonocycle.hpp
    title: "\u524D\u9032\u3054\u3068\u306B\u63A5\u5730\u8272\u304C\u5909\u308F\u308B\
      \u4E00\u8F2A\u8ECA\u3092\u6307\u5B9A\u8272\u3067\u30B4\u30FC\u30EB\u3055\u305B\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/CyclicDominanceRounds.hpp
    title: "\u5FAA\u74B0\u3059\u308B\u512A\u5148\u9806\u4F4D\u3067\u96A3\u306E\u30BB\
      \u30EB\u3092\u540C\u6642\u306B\u53D6\u308A\u8FBC\u3080\u76E4\u9762\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EdgeWarningExplorers.hpp
    title: "\u8EE2\u843D\u4F4D\u7F6E\u306B\u5370\u3092\u6B8B\u3059\u63A2\u67FB\u99D2\
      \u306E\u547D\u4EE4\u5217\u3092\u9806\u306B\u5B9F\u884C\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualConnectedDistricts.hpp
    title: "\u7B49\u9762\u7A4D\u5206\u5272\u306E\u8272\u3054\u3068\u306E\u9762\u7A4D\
      \u3068\u9023\u7D50\u6210\u5206\u6570\u3092\u691C\u7B97\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/GoAreaTerritoryScore.hpp
    title: "\u56F2\u7881\u306E\u7D42\u5C40\u76E4\u3067\u77F3\u3068\u4E00\u8272\u306E\
      \u307F\u304C\u56F2\u3080\u7A7A\u70B9\u3092\u96C6\u8A08\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PalaceGeneralEscapes.hpp
    title: "\u8C61\u68CB\u306E\u738B\u624B\u5C40\u9762\u3067\u9ED2\u5C06\u304C\u9003\
      \u3052\u3089\u308C\u308B\u5408\u6CD5\u624B\u3092\u5217\u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RightWallVisitProfile.hpp
    title: "\u53F3\u624B\u3067\u58C1\u3092\u305F\u3069\u3063\u3066\u51FA\u767A\u30BB\
      \u30EB\u306B\u623B\u308B\u307E\u3067\u306E\u8A2A\u554F\u56DE\u6570\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TriangularFieldCenters.hpp
    title: "\u4E09\u89D2\u5F62\u30BF\u30A4\u30EB\u306E\u884C\u512A\u5148\u901A\u756A\
      \u304B\u3089\u91CD\u5FC3\u3068\u91CD\u5FC3\u9593\u8DDD\u96E2\u3092\u6C42\u3081\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoColorKnightHole.hpp
    title: "\u4E8C\u8272\u306E\u30CA\u30A4\u30C8\u3068\u7A7A\u304D\u4E00\u30DE\u30B9\
      \u306E5\xD75\u76E4\u3092\u5341\u624B\u4EE5\u5185\u306B\u79FB\u3059"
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
    \ daily/algorithm/TwoColorKnightHole.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/TwoColorKnightHole.hpp\"\n#include \"../daily/algorithm/ColorWheelMonocycle.hpp\"\
    \n#include \"../daily/algorithm/EqualConnectedDistricts.hpp\"\n#include \"../daily/algorithm/GoAreaTerritoryScore.hpp\"\
    \n#include \"../daily/algorithm/CyclicDominanceRounds.hpp\"\n#include \"../daily/algorithm/RightWallVisitProfile.hpp\"\
    \n#include \"../daily/algorithm/EdgeWarningExplorers.hpp\"\n#include \"../daily/algorithm/TriangularFieldCenters.hpp\"\
    \n#include \"../daily/algorithm/CenteredUniformSquareIndex.hpp\"\n#include \"\
    ../daily/algorithm/PalaceGeneralEscapes.hpp\"\n#include <iostream>\n#include <array>\n\
    #include <numeric>\n#include <cassert>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily::board;\nint checks;\nvoid test(bool x) {\n  assert(x);\n\
    \  ++checks;\n}\nint main() {\n  std::mt19937 g(408451);\n  Bits goal;\n  for\
    \ (auto s : {\"11111\", \"01111\", \"00 11\", \"00001\", \"00000\"}) {\n    goal.emplace_back(s);\n\
    \  }\n  std::map<Bits, int> dist{{goal, 0}};\n  std::vector<Bits> q{goal};\n \
    \ for (std::size_t i = 0; i < q.size(); ++i) {\n    Bits a = q[i];\n    int dep\
    \ = dist[a];\n    if (dep >= 4) {\n      continue;\n    }\n    Cell v{-1, -1};\n\
    \    for (int r = 0; r < 5; ++r) {\n      for (int c = 0; c < 5; ++c) {\n    \
    \    if (a[r][c] == ' ') {\n          v = {r, c};\n        }\n      }\n    }\n\
    \    for (auto dr : {-2, -1, 1, 2}) {\n      for (auto dc : {-2, -1, 1, 2}) {\n\
    \        if (std::abs(dr) + std::abs(dc) == 3) {\n          Cell t{v.r + dr, v.c\
    \ + dc};\n          if (t.r >= 0 && t.r < 5 && t.c >= 0 && t.c < 5) {\n      \
    \      std::swap(a[v.r][v.c], a[t.r][t.c]);\n            if (dist.emplace(a, dep\
    \ + 1).second) {\n              q.push_back(a);\n            }\n            std::swap(a[v.r][v.c],\
    \ a[t.r][t.c]);\n          }\n        }\n      }\n    }\n  }\n  for (auto &[a,\
    \ d] : dist) {\n    test(two_color_knight_hole(a, goal, 4) == d);\n    if (d)\
    \ {\n      test(!two_color_knight_hole(a, goal, d - 1));\n    }\n  }\n  using\
    \ S = std::array<int, 3>;\n  for (int t = 0; t < 250; ++t) {\n    int h = 1 +\
    \ g() % 4, w = 1 + g() % 4, n = h * w, C = 1 + g() % 3;\n    Bits b(h, std::string(w,\
    \ '.'));\n    for (auto &r : b) {\n      for (char &x : r) {\n        if (g()\
    \ % 4 == 0) {\n          x = '#';\n        }\n      }\n    }\n    int src = g()\
    \ % n, dst = g() % n, dir = g() % 4, initial = g() % C, target = g() % C;\n  \
    \  b[src / w][src % w] = b[dst / w][dst % w] = '.';\n    std::set<S> seen{{src,\
    \ dir, initial}}, cur = seen;\n    int ref = -1;\n    for (int time = 0; !cur.empty();\
    \ ++time) {\n      std::set<S> next;\n      for (auto a : cur) {\n        int\
    \ p = a[0], d = a[1], c = a[2];\n        if (p == dst && c == target) {\n    \
    \      ref = time;\n          break;\n        }\n        for (int turn : {-1,\
    \ 0, 1}) {\n          S v = a;\n          if (turn) {\n            v[1] = (d +\
    \ turn + 4) % 4;\n          } else {\n            int i = p / w + detail::dr[d],\
    \ j = p % w + detail::dc[d];\n            if (i < 0 || i >= h || j < 0 || j >=\
    \ w || b[i][j] == '#') {\n              continue;\n            }\n           \
    \ v[0] = i * w + j;\n            v[2] = (c + 1) % C;\n          }\n          if\
    \ (seen.insert(v).second) {\n            next.insert(v);\n          }\n      \
    \  }\n      }\n      if (ref >= 0) {\n        break;\n      }\n      cur.swap(next);\n\
    \    }\n    test(color_wheel_monocycle(b, {src / w, src % w}, {dst / w, dst %\
    \ w}, C, dir, initial, target)\n             .value_or(-1) == ref);\n  }\n  for\
    \ (int t = 0; t < 350; ++t) {\n    int h = 1 + g() % 6, w = 1 + g() % 7, n = h\
    \ * w, k = 1 + g() % 5;\n    Matrix a(h, std::vector<int>(w));\n    Bits bg(h,\
    \ std::string(w, '.'));\n    for (int i = 0; i < n; ++i) {\n      a[i / w][i %\
    \ w] = g() % k;\n      bg[i / w][i % w] = \"XO.\"[g() % 3];\n    }\n    std::vector<int>\
    \ parent(n);\n    std::iota(parent.begin(), parent.end(), 0);\n    auto root =\
    \ [&](int v) {\n      while (v != parent[v]) {\n        v = parent[v];\n     \
    \ }\n      return v;\n    };\n    for (int i = 0; i < n; ++i) {\n      for (int\
    \ j = 0; j < i; ++j) {\n        if (a[i / w][i % w] == a[j / w][j % w] &&\n  \
    \          std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1) {\n       \
    \   parent[root(i)] = root(j);\n        }\n      }\n    }\n    auto au = equal_connected_districts(a,\
    \ k);\n    bool good = true;\n    for (int c = 0; c < k; ++c) {\n      int num\
    \ = 0;\n      std::set<int> components;\n      for (int i = 0; i < n; ++i) {\n\
    \        if (a[i / w][i % w] == c) {\n          ++num;\n          components.insert(root(i));\n\
    \        }\n      }\n      test(au.area[c] == num && au.components[c] == int(components.size()));\n\
    \      good &= num * k == n && components.size() == 1;\n    }\n    test(good ==\
    \ au.equal_connected);\n    auto z = go_area_territory_score(bg);\n    int B =\
    \ 0, W = 0;\n    for (int p = 0; p < n; ++p) {\n      char own = bg[p / w][p %\
    \ w];\n      if (own == '.') {\n        std::set<int> space{p};\n        std::set<char>\
    \ border;\n        bool more = true;\n        while (more) {\n          more =\
    \ false;\n          for (int i = 0; i < n; ++i) {\n            if (space.contains(i))\
    \ {\n              for (int j = 0; j < n; ++j) {\n                if (std::abs(i\
    \ / w - j / w) + std::abs(i % w - j % w) == 1) {\n                  if (bg[j /\
    \ w][j % w] == '.') {\n                    more |= space.insert(j).second;\n \
    \                 } else {\n                    border.insert(bg[j / w][j % w]);\n\
    \                  }\n                }\n              }\n            }\n    \
    \      }\n        }\n        if (border.size() == 1) {\n          own = *border.begin();\n\
    \        }\n      }\n      test(own == z.owners[p / w][p % w]);\n      B += own\
    \ == 'X';\n      W += own == 'O';\n    }\n    test(z.black == B && z.white ==\
    \ W && z.neutral == n - B - W);\n    int steps = g() % 6;\n    auto c = cyclic_dominance_rounds(a,\
    \ k, steps);\n    Matrix slow = a;\n    int changed = 0;\n    for (int ti = 0;\
    \ ti < steps; ++ti) {\n      Matrix next = slow;\n      for (int i = 0; i < n;\
    \ ++i) {\n        for (int j = 0; j < n; ++j) {\n          if (std::abs(i / w\
    \ - j / w) + std::abs(i % w - j % w) == 1 &&\n              (slow[i / w][i % w]\
    \ + 1) % k == slow[j / w][j % w]) {\n            next[j / w][j % w] = slow[i /\
    \ w][i % w];\n          }\n        }\n      }\n      if (next == slow) {\n   \
    \     break;\n      }\n      ++changed;\n      slow = next;\n    }\n    test(c.board\
    \ == slow && c.changing_rounds == changed);\n    auto idx = centered_uniform_square_index(bg);\n\
    \    for (int p = 0; p < n; ++p) {\n      int rad = 0, r = p / w, c2 = p % w;\n\
    \      while (r - rad >= 0 && r + rad < h && c2 - rad >= 0 && c2 + rad < w) {\n\
    \        bool ok = true;\n        for (int i = r - rad; i <= r + rad; ++i) {\n\
    \          for (int j = c2 - rad; j <= c2 + rad; ++j) {\n            ok &= bg[i][j]\
    \ == bg[r][c2];\n          }\n        }\n        if (!ok) {\n          break;\n\
    \        }\n        ++rad;\n      }\n      test(idx[r][c2] == 2 * rad - 1);\n\
    \    }\n  }\n  for (int m = 0; m < 512; ++m) {\n    for (int init = 0; init <\
    \ 4; ++init) {\n      Bits b(3, std::string(3, '0'));\n      int s = 4;\n    \
    \  for (int i = 0; i < 9; ++i) {\n        if (i != s && (m >> i & 1)) {\n    \
    \      b[i / 3][i % 3] = '1';\n        }\n      }\n      Matrix e(3, std::vector<int>(3));\n\
    \      int p = s, d = init;\n      std::set<std::pair<int, int>> seen;\n     \
    \ WallWalkEnd end = WallWalkEnd::cycle;\n      while (seen.emplace(p, d).second)\
    \ {\n        int best = -1, nxt = -1;\n        for (int v = 0; v < 9; ++v) {\n\
    \          if (b[v / 3][v % 3] == '0' && std::abs(p / 3 - v / 3) + std::abs(p\
    \ % 3 - v % 3) == 1) {\n            int dir2 = v / 3 < p / 3   ? 0\n         \
    \              : v % 3 > p % 3 ? 1\n                       : v / 3 > p / 3 ? 2\n\
    \                                       : 3,\n                rel = (dir2 - d\
    \ + 4) % 4;\n            int rank = rel == 1 ? 4 : rel == 0 ? 3 : rel == 3 ? 2\
    \ : 1;\n            if (rank > best) {\n              best = rank;\n         \
    \     nxt = v;\n            }\n          }\n        }\n        if (nxt < 0) {\n\
    \          end = WallWalkEnd::isolated;\n          break;\n        }\n       \
    \ d = nxt / 3 < p / 3 ? 0 : nxt % 3 > p % 3 ? 1 : nxt / 3 > p / 3 ? 2 : 3;\n \
    \       p = nxt;\n        ++e[p / 3][p % 3];\n        if (p == s) {\n        \
    \  end = WallWalkEnd::returned;\n          break;\n        }\n      }\n      auto\
    \ z = right_wall_visit_profile(b, {1, 1}, init);\n      test(z.end == end && z.entries\
    \ == e);\n    }\n  }\n  for (int t = 0; t < 200; ++t) {\n    int h = 1 + g() %\
    \ 4, w = 1 + g() % 5;\n    std::vector<EdgeExplorer> v;\n    std::vector<EdgeExplorerEnd>\
    \ ref;\n    std::vector<bool> edge(h * w);\n    for (int j = 0; j < 10; ++j) {\n\
    \      int i = g() % h, c = g() % w, d = g() % 4;\n      std::string s(1 + g()\
    \ % 18, 'F');\n      for (char &x : s) {\n        x = \"FLR\"[g() % 3];\n    \
    \  }\n      v.push_back({{i, c}, d, s});\n      bool lost = false;\n      for\
    \ (char x : s) {\n        if (x == 'L') {\n          d = (d + 3) % 4;\n      \
    \  } else if (x == 'R') {\n          d = (d + 1) % 4;\n        } else {\n    \
    \      int nr = i - (d == 0) + (d == 2), nc = c - (d == 3) + (d == 1);\n     \
    \     if (nr < 0 || nc < 0 || nr >= h || nc >= w) {\n            if (!edge[i *\
    \ w + c]) {\n              edge[i * w + c] = true;\n              lost = true;\n\
    \              break;\n            }\n          } else {\n            i = nr;\n\
    \            c = nc;\n          }\n        }\n      }\n      ref.push_back({{i,\
    \ c}, d, lost});\n    }\n    auto a = edge_warning_explorers(h, w, v);\n    for\
    \ (int j = 0; j < 10; ++j) {\n      test(a[j].lost == ref[j].lost && a[j].dir\
    \ == ref[j].dir && a[j].position == ref[j].position);\n    }\n  }\n  long double\
    \ ht = std::sqrt(3.L) / 2;\n  int id = 0;\n  for (int r = 0; r < 45; ++r) {\n\
    \    for (int j = 0; j <= 2 * r; ++j, ++id) {\n      long double x = .5L * (j\
    \ - r), a = r * ht, b = (r + 1) * ht,\n                  expect = ((j % 2 == 0)\
    \ ? (a + 2 * b) : (2 * a + b)) / 3;\n      auto p = triangular_field_center(id);\n\
    \      test(std::abs(p.x - x) + std::abs(p.y - expect) < 1e-12L);\n      if (j)\
    \ {\n        test(std::abs(triangular_field_distance(id, id - 1) - 1 / std::sqrt(3.L))\
    \ < 1e-12L);\n      }\n    }\n  }\n  for (int t = 0; t < 500; ++t) {\n    Cell\
    \ s{int(g() % 3), 3 + int(g() % 3)}, king{7 + int(g() % 3), 3 + int(g() % 3)};\n\
    \    std::vector<PalacePiece> red{{'G', king}};\n    std::set<int> occupied{s.r\
    \ * 9 + s.c, king.r * 9 + king.c};\n    int cap = g() % 8;\n    while (int(red.size())\
    \ <= cap) {\n      int i = g() % 90;\n      if (occupied.insert(i).second) {\n\
    \        red.push_back({\"HRC\" [g() % 3], { i / 9, i % 9 }});\n      }\n    }\n\
    \    std::set<int> expected;\n    auto marked = [&](Cell q) {\n      bool occ[10][9]{};\n\
    \      for (auto z : red) {\n        if (z.at != q) {\n          occ[z.at.r][z.at.c]\
    \ = true;\n        }\n      }\n      for (auto z : red) {\n        Cell a = z.at;\n\
    \        if (a == q) {\n          continue;\n        }\n        if (z.type ==\
    \ 'H') {\n          for (int r = -2; r <= 2; ++r) {\n            for (int c =\
    \ -2; c <= 2; ++c) {\n              if (std::abs(r) * std::abs(c) == 2 && a.r\
    \ + r == q.r && a.c + c == q.c) {\n                int lr = a.r + (std::abs(r)\
    \ == 2 ? (r > 0 ? 1 : -1) : 0),\n                    lc = a.c + (std::abs(c) ==\
    \ 2 ? (c > 0 ? 1 : -1) : 0);\n                if (!occ[lr][lc]) {\n          \
    \        return true;\n                }\n              }\n            }\n   \
    \       }\n        } else {\n          for (int dir = 0; dir < 4; ++dir) {\n \
    \           if (z.type == 'G' && (dir & 1)) {\n              continue;\n     \
    \       }\n            int nr = a.r, nc = a.c, stops = 0;\n            for (;;)\
    \ {\n              nr += detail::dr[dir];\n              nc += detail::dc[dir];\n\
    \              if (nr < 0 || nr >= 10 || nc < 0 || nc >= 9) {\n              \
    \  break;\n              }\n              if (Cell{nr, nc} == q && stops == (z.type\
    \ == 'C')) {\n                return true;\n              }\n              stops\
    \ += occ[nr][nc];\n            }\n          }\n        }\n      }\n      return\
    \ false;\n    };\n    for (int i = 0; i < 3; ++i) {\n      for (int j = 3; j <=\
    \ 5; ++j) {\n        if (std::abs(i - s.r) + std::abs(j - s.c) == 1 && !marked({i,\
    \ j})) {\n          expected.insert(i * 9 + j);\n        }\n      }\n    }\n \
    \   if (s.c == king.c) {\n      bool clear = true;\n      for (auto z : red) {\n\
    \        if (z.type != 'G' && z.at.c == s.c && z.at.r > s.r && z.at.r < king.r)\
    \ {\n          clear = false;\n        }\n      }\n      if (clear) {\n      \
    \  expected.insert(king.r * 9 + king.c);\n      }\n    }\n    auto ans = palace_general_escapes(s,\
    \ red);\n    std::set<int> got;\n    for (auto x : ans) {\n      got.insert(x.r\
    \ * 9 + x.c);\n    }\n    test(got == expected && got.size() == ans.size());\n\
    \  }\n  std::cout << checks << \" independent grid comparisons\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/TwoColorKnightHole.hpp
  - daily/algorithm/ColorWheelMonocycle.hpp
  - daily/algorithm/EqualConnectedDistricts.hpp
  - daily/algorithm/GoAreaTerritoryScore.hpp
  - daily/algorithm/CyclicDominanceRounds.hpp
  - daily/algorithm/RightWallVisitProfile.hpp
  - daily/algorithm/EdgeWarningExplorers.hpp
  - daily/algorithm/TriangularFieldCenters.hpp
  - daily/algorithm/CenteredUniformSquareIndex.hpp
  - daily/algorithm/PalaceGeneralEscapes.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_40.cpp
  requiredBy: []
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_40.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_40.cpp
- /library/tests/sequence_grid2_40.cpp.html
title: tests/sequence_grid2_40.cpp
---
