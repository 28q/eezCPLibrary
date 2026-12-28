---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CompactingPairPatience.hpp
    title: "\u540C\u5024\u8FD1\u63A5\u5BFE\u3092\u6D88\u3057\u3066\u884C\u512A\u5148\
      \u306B\u8A70\u3081\u76F4\u3059\u76E4\u306E\u6700\u5C11\u6B8B\u6570\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ConsecutiveRoomRun.hpp
    title: "\u9023\u756A\u306E\u90E8\u5C4B\u3060\u3051\u306B\u9032\u3081\u308B\u8FF7\
      \u8DEF\u306E\u6700\u9577\u8A2A\u554F\u5217\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualAreaRibbonCuts.hpp
    title: "\u4E8C\u6298\u308C\u7DDA\u306E\u9593\u3092\u7B49\u9762\u7A4D\u306E\u7E26\
      \u5207\u7247\u306B\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExposedDiscPairRemoval.hpp
    title: "\u91CD\u306A\u308B\u5186\u677F\u304B\u3089\u9732\u51FA\u3057\u305F\u540C\
      \u8272\u5BFE\u3092\u6D88\u3059\u6700\u5927\u679A\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrthogonalRoyalMoveAudit.hpp
    title: "\u76F4\u4EA4\u4E8C\u99D2\u306E\u6307\u793A\u624B\u3092\u9055\u53CD\u30FB\
      \u7D99\u7D9A\u30FB\u624B\u8A70\u307E\u308A\u306B\u5206\u985E\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PolarEdgeJigsaw.hpp
    title: "\u6975\u6027\u4ED8\u304D\u306E\u8FBA\u3092\u6301\u3064\u6B63\u65B9\u5F62\
      \u30BF\u30A4\u30EB\u306E\u6574\u5408\u914D\u7F6E\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/QuarterTurnPolylineKey.hpp
    title: "\u4E26\u9032\u30FB\u76F4\u89D2\u56DE\u8EE2\u30FB\u9006\u9806\u3067\u4E00\
      \u81F4\u3059\u308B\u6298\u308C\u7DDA\u3092\u5206\u985E\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RotatedPatchOccurrences.hpp
    title: "\u9577\u65B9\u5F62\u30E2\u30C1\u30FC\u30D5\u306E\u56DB\u56DE\u8EE2\u305D\
      \u308C\u305E\u308C\u306E\u51FA\u73FE\u4F4D\u7F6E\u3092\u5217\u6319\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StraightBinaryRuns.hpp
    title: "\u56DB\u3064\u306E\u8EF8\u65B9\u5411\u3067\u6700\u9577\u306E1\u306E\u9023\
      \u7D9A\u5217\u3068\u4E21\u7AEF\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TiltedBoxFill.hpp
    title: "\u958B\u3044\u305F\u76F4\u65B9\u4F53\u3092\u50BE\u3051\u305F\u5F8C\u306E\
      \u6DB2\u4F53\u306E\u6B8B\u91CF\u3068\u6D41\u51FA\u91CF\u3092\u6C42\u3081\u308B"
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
    \ daily/algorithm/StraightBinaryRuns.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/StraightBinaryRuns.hpp\"\n#include \"../daily/algorithm/PolarEdgeJigsaw.hpp\"\
    \n#include \"../daily/algorithm/QuarterTurnPolylineKey.hpp\"\n#include \"../daily/algorithm/ExposedDiscPairRemoval.hpp\"\
    \n#include \"../daily/algorithm/CompactingPairPatience.hpp\"\n#include \"../daily/algorithm/OrthogonalRoyalMoveAudit.hpp\"\
    \n#include \"../daily/algorithm/RotatedPatchOccurrences.hpp\"\n#include \"../daily/algorithm/TiltedBoxFill.hpp\"\
    \n#include \"../daily/algorithm/ConsecutiveRoomRun.hpp\"\n#include \"../daily/algorithm/EqualAreaRibbonCuts.hpp\"\
    \n#include <cassert>\n#include <source_location>\n#include <iostream>\n#include\
    \ <random>\n#include <set>\nusing namespace eez::daily::board;\nint ct;\nvoid\
    \ ck(bool ok, std::source_location loc = std::source_location::current()) {\n\
    \  if (!ok) {\n    std::cerr << \"comparison \" << ct << \" line \" << loc.line()\
    \ << \"\\n\";\n  }\n  assert(ok);\n  ++ct;\n}\nint main() {\n  std::mt19937 rng(1744);\n\
    \  auto R = [&](int n) { return int(rng() % n); };\n  for (int h = 1; h <= 3;\
    \ ++h) {\n    for (int w = 1; w <= 4; ++w) {\n      for (int m = 0; m < (1 <<\
    \ (h * w)); ++m) {\n        Bits b(h, std::string(w, '0'));\n        for (int\
    \ p = 0; p < h * w; ++p) {\n          b[p / w][p % w] += m >> p & 1;\n       \
    \ }\n        auto z = straight_binary_runs(b);\n        constexpr int dr[] = {0,\
    \ 1, 1, 1}, dc[] = {1, 0, 1, -1};\n        for (int d = 0; d < 4; ++d) {\n   \
    \       int best = 0;\n          for (int p = 0; p < h * w; ++p) {\n         \
    \   for (int k = 1; k <= h + w; ++k) {\n              int r = p / w + (k - 1)\
    \ * dr[d], c = p % w + (k - 1) * dc[d];\n              if (r < 0 || r >= h ||\
    \ c < 0 || c >= w || b[r][c] == '0') {\n                break;\n             \
    \ }\n              best = std::max(best, k);\n            }\n          }\n   \
    \       ck(z[d].length == best && (!best || (z[d].first.r + (best - 1) * dr[d]\
    \ == z[d].last.r &&\n                                               z[d].first.c\
    \ + (best - 1) * dc[d] == z[d].last.c)));\n        }\n      }\n    }\n  }\n  for\
    \ (int k = 0; k < 95; ++k) {\n    int h = 1 + R(2), w = 1 + R(2), n = h * w;\n\
    \    Bits a(n, std::string(4, 'a'));\n    for (auto &r : a) {\n      for (auto\
    \ &v : r) {\n        v = \"aAbB\"[R(4)];\n      }\n    }\n    std::vector<int>\
    \ p(n);\n    for (int i = 0; i < n; ++i) {\n      p[i] = i;\n    }\n    std::set<std::vector<std::pair<int,\
    \ std::string>>> seen;\n    do {\n      for (int m = 0; m < (1 << (2 * n)); ++m)\
    \ {\n        std::vector<std::pair<int, std::string>> board;\n        bool ok\
    \ = true;\n        for (int i = 0; i < n; ++i) {\n          std::string s = a[p[i]];\n\
    \          int r = (m >> (2 * i)) & 3;\n          std::rotate(s.begin(), s.begin()\
    \ + r, s.end());\n          if (i >= w) {\n            ok &= std::abs(board[i\
    \ - w].second[2] - s[0]) == 32;\n          }\n          if (i % w) {\n       \
    \     ok &= std::abs(board[i - 1].second[1] - s[3]) == 32;\n          }\n    \
    \      board.emplace_back(p[i], s);\n        }\n        if (ok) {\n          seen.insert(board);\n\
    \        }\n      }\n    } while (std::next_permutation(p.begin(), p.end()));\n\
    \    auto z = polar_edge_jigsaw(h, w, a);\n    ck(z.count == seen.size());\n \
    \   if (z.count) {\n      std::vector<std::pair<int, std::string>> b;\n      for\
    \ (auto [i, r] : z.example) {\n        auto s = a[i];\n        std::rotate(s.begin(),\
    \ s.begin() + r, s.end());\n        b.emplace_back(i, s);\n      }\n      ck(seen.contains(b));\n\
    \    }\n  }\n  for (int k = 0; k < 1200; ++k) {\n    int n = 1 + R(8);\n    std::vector<Cell>\
    \ a(n), b;\n    for (auto &p : a) {\n      p = {R(21) - 10, R(21) - 10};\n   \
    \ }\n    b = a;\n    int turn = R(4), flip = R(2);\n    for (auto &p : b) {\n\
    \      for (int z = 0; z < turn; ++z) {\n        p = {p.c, -p.r};\n      }\n \
    \     p.r += 33;\n      p.c -= 15;\n    }\n    if (flip) {\n      std::reverse(b.begin(),\
    \ b.end());\n    }\n    if (R(2)) {\n      ++b[R(n)].r;\n    }\n    bool ok =\
    \ false;\n    auto v = a;\n    for (int d = 0; d < 8; ++d) {\n      bool good\
    \ = true;\n      for (int i = 0; i < n; ++i) {\n        good &= b[i].r - b[0].r\
    \ == v[i].r - v[0].r && b[i].c - b[0].c == v[i].c - v[0].c;\n      }\n      ok\
    \ |= good;\n      for (auto &p : v) {\n        p = {p.c, -p.r};\n      }\n   \
    \   if (d == 3) {\n        std::reverse(v.begin(), v.end());\n      }\n    }\n\
    \    ck((quarter_turn_polyline_key(a) == quarter_turn_polyline_key(b)) == ok);\n\
    \  }\n  for (int k = 0; k < 600; ++k) {\n    int n = 1 + R(8);\n    std::vector<StackedColorDisc>\
    \ a;\n    for (int i = 0; i < n; ++i) {\n      a.push_back({R(12), R(12), 1 +\
    \ R(4), R(3)});\n    }\n    auto exposed = [&](int i, unsigned s) {\n      for\
    \ (int j = 0; j < i; ++j) {\n        if ((s >> j & 1) &&\n            std::hypot(a[j].x\
    \ - a[i].x, a[j].y - a[i].y) < a[j].radius + a[i].radius) {\n          return\
    \ false;\n        }\n      }\n      return true;\n    };\n    std::set<unsigned>\
    \ q{(1U << n) - 1};\n    int best = n;\n    while (!q.empty()) {\n      auto u\
    \ = *q.begin();\n      q.erase(q.begin());\n      best = std::min(best, std::popcount(u));\n\
    \      for (int i = 0; i < n; ++i) {\n        if ((u >> i & 1) && exposed(i, u))\
    \ {\n          for (int j = 0; j < i; ++j) {\n            if ((u >> j & 1) &&\
    \ exposed(j, u) && a[j].color == a[i].color) {\n              q.insert(u ^ (1U\
    \ << i) ^ (1U << j));\n            }\n          }\n        }\n      }\n    }\n\
    \    auto z = exposed_disc_pair_removal(a);\n    unsigned m = (1U << n) - 1;\n\
    \    for (auto [i, j] : z) {\n      ck(i != j && (m >> i & 1) && (m >> j & 1)\
    \ && exposed(i, m) && exposed(j, m) &&\n         a[i].color == a[j].color);\n\
    \      m ^= (1U << i) | (1U << j);\n    }\n    ck(std::popcount(m) == best);\n\
    \  }\n  for (int t = 0; t < 500; ++t) {\n    int n = 1 + R(10), w = 1 + R(5);\n\
    \    std::vector<int> a(n);\n    for (int &v : a) {\n      v = R(4);\n    }\n\
    \    auto rec = [&](auto &&self, std::vector<int> b) -> int {\n      int best\
    \ = b.size();\n      for (int i = 0; i < int(b.size()); ++i) {\n        for (int\
    \ j = 0; j < i; ++j) {\n          if (b[i] == b[j] && std::max(i / w - j / w,\
    \ std::abs(i % w - j % w)) == 1) {\n            auto v = b;\n            v.erase(v.begin()\
    \ + i);\n            v.erase(v.begin() + j);\n            best = std::min(best,\
    \ self(self, v));\n          }\n        }\n      }\n      return best;\n    };\n\
    \    auto z = compacting_pair_patience(a, w);\n    std::vector<int> ids(n);\n\
    \    for (int i = 0; i < n; ++i) {\n      ids[i] = i;\n    }\n    for (auto [x,\
    \ y] : z.removals) {\n      int i = std::find(ids.begin(), ids.end(), x) - ids.begin(),\n\
    \          j = std::find(ids.begin(), ids.end(), y) - ids.begin();\n      ck(i\
    \ < j && j < int(ids.size()) && a[x] == a[y] &&\n         std::max(j / w - i /\
    \ w, std::abs(i % w - j % w)) == 1);\n      ids.erase(ids.begin() + j);\n    \
    \  ids.erase(ids.begin() + i);\n    }\n    ck(z.left == int(ids.size()) && z.left\
    \ == rec(rec, a));\n  }\n  for (int h = 1; h <= 4; ++h) {\n    for (int w = 1;\
    \ w <= 4; ++w) {\n      int n = h * w;\n      for (int s = 0; s < n; ++s) {\n\
    \        for (int q = 0; q < n; ++q) {\n          for (int e = 0; e < n; ++e)\
    \ {\n            auto point = [&](int p) { return Cell{p / w, p % w}; };\n   \
    \         auto line = [&](int from, int wall) {\n              std::set<int> x;\n\
    \              for (auto [dy, dx] :\n                   std::array<std::pair<int,\
    \ int>, 4>{{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}}) {\n                for (int i\
    \ = 1;; ++i) {\n                  int r = from / w + i * dy, c = from % w + i\
    \ * dx;\n                  if (r < 0 || c < 0 || r >= h || c >= w || r * w + c\
    \ == wall) {\n                    break;\n                  }\n              \
    \    x.insert(r * w + c);\n                }\n              }\n              return\
    \ x;\n            };\n            auto king = [&](int a, int b) {\n          \
    \    return std::abs(a / w - b / w) + std::abs(a % w - b % w) == 1;\n        \
    \    };\n            int ans;\n            if (s == q) {\n              ans =\
    \ 0;\n            } else if (!line(q, s).contains(e)) {\n              ans = 1;\n\
    \            } else if (king(s, e)) {\n              ans = 2;\n            } else\
    \ {\n              ans = 4;\n              auto fire = line(e, -1);\n        \
    \      for (int j = 0; j < n; ++j) {\n                if (king(s, j) && j != e\
    \ && !fire.contains(j)) {\n                  ans = 3;\n                }\n   \
    \           }\n            }\n            ck(int(orthogonal_royal_move_audit(h,\
    \ w, point(s), point(q), point(e)).status) == ans);\n          }\n        }\n\
    \      }\n    }\n  }\n  for (int t = 0; t < 900; ++t) {\n    int h = 1 + R(5),\
    \ w = 1 + R(4), u = 1 + R(3), v = 1 + R(4);\n    Bits a(h, std::string(w, 'a')),\
    \ p(u, std::string(v, 'a'));\n    for (auto &x : a) {\n      for (char &c : x)\
    \ {\n        c += R(2);\n      }\n    }\n    for (auto &x : p) {\n      for (char\
    \ &c : x) {\n        c += R(2);\n      }\n    }\n    auto z = rotated_patch_occurrences(a,\
    \ p);\n    for (int d = 0; d < 4; ++d) {\n      std::vector<Cell> b;\n      for\
    \ (int r = 0; r + (d % 2 ? v : u) <= h; ++r) {\n        for (int c = 0; c + (d\
    \ % 2 ? u : v) <= w; ++c) {\n          bool ok = true;\n          for (int i =\
    \ 0; i < u; ++i) {\n            for (int j = 0; j < v; ++j) {\n              int\
    \ dy = d == 0 ? i : d == 1 ? j : d == 2 ? u - 1 - i : v - 1 - j;\n           \
    \   int dx = d == 0 ? j : d == 1 ? u - 1 - i : d == 2 ? v - 1 - j : i;\n     \
    \         ok &= p[i][j] == a[r + dy][c + dx];\n            }\n          }\n  \
    \        if (ok) {\n            b.push_back({r, c});\n          }\n        }\n\
    \      }\n      ck(z[d] == b);\n    }\n  }\n  for (int i = 0; i < 1200; ++i) {\n\
    \    long double l = 1 + R(20), w = 1 + R(10), h = 1 + R(20), angle = R(90),\n\
    \                initial = (l * w * h) * R(101) / 100;\n    auto z = tilted_box_fill(l,\
    \ w, h, angle, initial);\n    using P = std::pair<long double, long double>;\n\
    \    std::vector<P> rect = {{0, 0}, {l, 0}, {l, h}, {0, h}}, clipped;\n    const\
    \ long double m = std::tan(angle * std::acos(-1.L) / 180);\n    auto side = [&](P\
    \ p) { return h - p.second - m * p.first; };\n    for (int j = 0; j < 4; ++j)\
    \ {\n      auto a = rect[j], b = rect[(j + 1) % 4];\n      long double va = side(a),\
    \ vb = side(b);\n      if (va >= 0) {\n        clipped.push_back(a);\n      }\n\
    \      if ((va < 0) != (vb < 0)) {\n        long double t = va / (va - vb);\n\
    \        clipped.emplace_back(a.first + t * (b.first - a.first),\n           \
    \                  a.second + t * (b.second - a.second));\n      }\n    }\n  \
    \  long double volume = 0;\n    for (std::size_t j = 0; j < clipped.size(); ++j)\
    \ {\n      auto a = clipped[j], b = clipped[(j + 1) % clipped.size()];\n     \
    \ volume += a.first * b.second - a.second * b.first;\n    }\n    volume = std::abs(volume)\
    \ * w / 2;\n    ck(std::abs(z.left - std::min(volume, initial)) < 1e-9L &&\n \
    \      std::abs(initial - z.left - z.spilled) < 1e-9L);\n  }\n  for (int t = 0;\
    \ t < 1500; ++t) {\n    int h = 1 + R(5), w = 1 + R(5), n = h * w;\n    std::vector<int>\
    \ v(n);\n    for (int i = 0; i < n; ++i) {\n      v[i] = i + 1;\n    }\n    std::shuffle(v.begin(),\
    \ v.end(), rng);\n    Matrix a(h, std::vector<int>(w));\n    for (int i = 0; i\
    \ < n; ++i) {\n      a[i / w][i % w] = v[i];\n    }\n    int len = 0, start =\
    \ -1;\n    for (int i = 0; i < n; ++i) {\n      int p = i, l = 1;\n      for (;;)\
    \ {\n        int q = 0;\n        while (q < n &&\n               (v[q] != v[p]\
    \ + 1 || std::abs(q / w - p / w) + std::abs(q % w - p % w) != 1)) {\n        \
    \  ++q;\n        }\n        if (q == n) {\n          break;\n        }\n     \
    \   p = q;\n        ++l;\n      }\n      if (l > len || (l == len && v[i] < start))\
    \ {\n        len = l;\n        start = v[i];\n      }\n    }\n    auto z = consecutive_room_run(a);\n\
    \    ck(z.start == start && int(z.path.size()) == len);\n    for (int i = 0; i\
    \ < len; ++i) {\n      ck(a[z.path[i].r][z.path[i].c] == start + i);\n    }\n\
    \  }\n  for (int t = 0; t < 700; ++t) {\n    int n = 2 + R(10), g = 2 + R(10);\n\
    \    std::vector<RibbonPoint> a, b;\n    for (int j = 0; j < n; ++j) {\n     \
    \ long double y = R(8);\n      a.push_back({static_cast<long double>(j), y});\n\
    \      b.push_back({static_cast<long double>(j), y + 1 + R(8)});\n    }\n    auto\
    \ ref = [&](long double x) {\n      long double area = 0;\n      for (int i =\
    \ 1; i < n; ++i) {\n        long double tt = std::clamp(x - i + 1, 0.L, 1.L),\
    \ s = b[i - 1].y - a[i - 1].y,\n                    e = b[i].y - a[i].y;\n   \
    \     area += tt * (s + (e - s) * tt / 2);\n      }\n      return area;\n    };\n\
    \    auto z = equal_area_ribbon_cuts(a, b, g);\n    ck(std::abs(z.area - ref(n\
    \ - 1)) < 1e-8L);\n    for (int i = 1; i < g; ++i) {\n      ck(std::abs(ref(z.cuts[i\
    \ - 1]) - z.area * i / g) < 1e-8L);\n    }\n  }\n  std::cout << ct << \" independent\
    \ grid checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/StraightBinaryRuns.hpp
  - daily/algorithm/PolarEdgeJigsaw.hpp
  - daily/algorithm/QuarterTurnPolylineKey.hpp
  - daily/algorithm/ExposedDiscPairRemoval.hpp
  - daily/algorithm/CompactingPairPatience.hpp
  - daily/algorithm/OrthogonalRoyalMoveAudit.hpp
  - daily/algorithm/RotatedPatchOccurrences.hpp
  - daily/algorithm/TiltedBoxFill.hpp
  - daily/algorithm/ConsecutiveRoomRun.hpp
  - daily/algorithm/EqualAreaRibbonCuts.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_46.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_46.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_46.cpp
- /library/tests/sequence_grid2_46.cpp.html
title: tests/sequence_grid2_46.cpp
---
