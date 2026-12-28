---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ApproachSignedArrowMaze.hpp
    title: "\u9032\u5165\u65B9\u5411\u5225\u306E\u77E2\u5370\u306B\u5F93\u3046\u4EA4\
      \u5DEE\u70B9\u8FF7\u8DEF\u306E\u6700\u77ED\u7D4C\u8DEF\u3092\u5FA9\u5143\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/CenterReturnBilliards.hpp
    title: "\u9577\u65B9\u5F62\u53F0\u306E\u4E2D\u592E\u3078\u623B\u308B\u53CD\u5C04\
      \u56DE\u6570\u304B\u3089\u521D\u901F\u3068\u89D2\u5EA6\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ColoredShapeOverprint.hpp
    title: "\u5186\u3068\u6B63\u65B9\u5F62\u306E\u6DF7\u8272\u5370\u5237\u304B\u3089\
      \u6307\u5B9A\u70B9\u306ERGB\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CongruentSquareSheetChoice.hpp
    title: "\u540C\u3058\u5927\u304D\u3055\u306E\u6B63\u65B9\u5F62\u3092\u6307\u5B9A\
      \u679A\u6570\u5207\u308A\u51FA\u305B\u308B\u6700\u826F\u306E\u539F\u7D19\u3092\
      \u9078\u3076"
  - icon: ':warning:'
    path: daily/algorithm/FilledPolygonInkGroups.hpp
    title: "\u5857\u308A\u3064\u3076\u3057\u305F\u591A\u89D2\u5F62\u304C\u4F5C\u308B\
      \u9023\u7D50\u306A\u30A4\u30F3\u30AF\u9818\u57DF\u3092\u5206\u985E\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MorleyTrisectorTriangle.hpp
    title: "\u96A3\u308A\u5408\u3046\u5185\u89D2\u4E09\u7B49\u5206\u7DDA\u304B\u3089\
      \u30E2\u30FC\u30EA\u30FC\u306E\u6B63\u4E09\u89D2\u5F62\u3092\u69CB\u6210\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/NestedCircularOrbits.hpp
    title: "\u5165\u308C\u5B50\u306E\u5186\u8ECC\u9053\u3092\u6301\u3064\u5168\u3066\
      \u306E\u5929\u4F53\u306E\u4F4D\u7F6E\u3092\u6642\u523B\u3054\u3068\u306B\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OffsetMemoryPairLayouts.hpp
    title: "\u6307\u5B9A\u76F8\u5BFE\u4F4D\u7F6E\u3092\u6E80\u305F\u3059\u795E\u7D4C\
      \u8870\u5F31\u306E\u30DA\u30A2\u914D\u7F6E\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OverlappingSquareCarpets.hpp
    title: "\u50B7\u30BB\u30EB\u3060\u3051\u3092\u91CD\u306A\u308A\u53EF\u306E\u6B63\
      \u65B9\u5F62\u3067\u8986\u3046\u6700\u5C11\u679A\u6570\u3068\u914D\u7F6E\u3092\
      \u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TangentCircleRingGaps.hpp
    title: "\u5186\u306E\u5185\u5074\u306B\u7B49\u5186\u306E\u74B0\u3092\u4F5C\u3063\
      \u305F\u3068\u304D\u306E\u534A\u5F84\u3068\u4E2D\u5FC3\u5074\u30FB\u5916\u5074\
      \u306E\u3059\u304D\u9593\u9762\u7A4D\u3092\u6C42\u3081\u308B"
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
    \ daily/algorithm/TangentCircleRingGaps.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/TangentCircleRingGaps.hpp\"\n#include \"../daily/algorithm/CenterReturnBilliards.hpp\"\
    \n#include \"../daily/algorithm/NestedCircularOrbits.hpp\"\n#include \"../daily/algorithm/ColoredShapeOverprint.hpp\"\
    \n#include \"../daily/algorithm/MorleyTrisectorTriangle.hpp\"\n#include \"../daily/algorithm/CongruentSquareSheetChoice.hpp\"\
    \n#include \"../daily/algorithm/FilledPolygonInkGroups.hpp\"\n#include \"../daily/algorithm/ApproachSignedArrowMaze.hpp\"\
    \n#include \"../daily/algorithm/OverlappingSquareCarpets.hpp\"\n#include \"../daily/algorithm/OffsetMemoryPairLayouts.hpp\"\
    \n#include <iostream>\n#include <random>\n#include <functional>\nusing namespace\
    \ eez::daily::board;\nint count48 = 0;\nvoid ck(bool ok) {\n  ++count48;\n  if\
    \ (!ok) {\n    std::cerr << \"failed \" << count48 << \"\\n\";\n    std::abort();\n\
    \  }\n}\nint main() {\n  std::mt19937 gen(202648);\n  auto rd = [&](int n) { return\
    \ int(gen() % n); };\n  using F = long double;\n  using P = std::complex<F>;\n\
    \  const F pi = std::acos(-1.L);\n  for (int n = 1; n <= 200; ++n) {\n    for\
    \ (int r : {0, 1, 10, 170}) {\n      auto z = tangent_circle_ring_gaps(r, n);\n\
    \      F polygon = 0, sector = 0;\n      for (int i = 0; i < n; ++i) {\n     \
    \   auto u = std::polar(r - z.radius, 2 * pi * i / n),\n             v = std::polar(r\
    \ - z.radius, 2 * pi * (i + 1) / n);\n        polygon += std::imag(std::conj(u)\
    \ * v) / 2;\n        if (n > 1) {\n          ck(std::abs(std::abs(u - v) - 2 *\
    \ z.radius) < 1e-9L);\n        }\n        if (n > 2) {\n          auto t = std::polar(r\
    \ - z.radius, 2 * pi * (i - 1) / n);\n          if (r) {\n            sector +=\
    \ std::abs(std::arg((t - u) / (v - u))) * z.radius * z.radius / 2;\n         \
    \ }\n        }\n      }\n      ck(std::abs(z.center_area - (polygon - sector))\
    \ < 1e-8L &&\n         std::abs(z.center_area + z.rim_area + n * pi * z.radius\
    \ * z.radius - pi * r * r) < 1e-8L);\n    }\n  }\n  for (int tc = 0; tc < 500;\
    \ ++tc) {\n    int w = 1 + rd(16), h = 1 + rd(16), m = rd(15), n = rd(15), s =\
    \ 1 + rd(8);\n    auto z = center_return_billiards(w, h, s, m, n);\n    auto bounce\
    \ = [](F coord, F v, F t, int L) {\n      int nh = 0;\n      F left = t;\n   \
    \   while (v > 0 && left > 0) {\n        F dx = (L - coord) / v;\n        if (dx\
    \ > left) {\n          break;\n        }\n        left -= dx;\n        coord =\
    \ 0;\n        ++nh;\n      }\n      coord += left * v;\n      return std::pair{nh,\
    \ nh % 2 ? L - coord : coord};\n    };\n    auto [u, x] = bounce(F(w) / 2, z.vx,\
    \ s, w);\n    auto [v, y] = bounce(F(h) / 2, z.vy, s, h);\n    ck(u == m && v\
    \ == n && std::abs(x - F(w) / 2) < 1e-8L && std::abs(y - F(h) / 2) < 1e-8L);\n\
    \  }\n  for (int tc = 0; tc < 400; ++tc) {\n    std::vector<CircularOrbit> a(1\
    \ + rd(8));\n    int t = rd(21) - 10;\n    for (auto &z : a) {\n      z = {rd(12),\
    \ 1 + rd(14)};\n    }\n    auto pos = nested_circular_orbits(a, t);\n    P sum{};\n\
    \    for (std::size_t i = 0; i < a.size(); ++i) {\n      P p(a[i].radius, 0),\
    \ rot = std::polar(1.L, 2 * pi * (t < 0 ? -1 : 1) / a[i].period);\n      for (int\
    \ j = 0; j < std::abs(t); ++j) {\n        p *= rot;\n      }\n      sum += p;\n\
    \      ck(std::abs(sum - pos[i]) < 1e-9L);\n    }\n  }\n  for (int tc = 0; tc\
    \ < 500; ++tc) {\n    std::vector<ColorInkShape> a(rd(11));\n    for (auto &v\
    \ : a) {\n      v = {bool(rd(2)), rd(11) - 5, rd(11) - 5, rd(7), {rd(256), rd(256),\
    \ rd(256)}};\n    }\n    int x = rd(16) - 6, y = rd(16) - 6;\n    std::array<int,\
    \ 3> expected{255, 255, 255};\n    std::array<F, 3> sum{};\n    int num = 0;\n\
    \    bool edge = false;\n    for (auto z : a) {\n      F d = z.circle\n      \
    \          ? std::hypot(F(x - z.x), F(y - z.y)) - z.size\n                : std::max(std::abs(x\
    \ - z.x - F(z.size) / 2), std::abs(y - z.y - F(z.size) / 2)) -\n             \
    \         F(z.size) / 2;\n      if (std::abs(d) < 1e-12L) {\n        edge = true;\n\
    \      }\n      if (d < -1e-12L) {\n        ++num;\n        for (int k = 0; k\
    \ < 3; ++k) {\n          sum[k] += z.rgb[k];\n        }\n      }\n    }\n    if\
    \ (edge) {\n      expected = {0, 0, 0};\n    } else if (num) {\n      for (int\
    \ k = 0; k < 3; ++k) {\n        expected[k] = int(std::round(sum[k] / num));\n\
    \      }\n    }\n    ck(colored_shape_overprint(a, x, y) == expected);\n  }\n\
    \  for (int tc = 0; tc < 500; ++tc) {\n    std::array<P, 3> a;\n    for (auto\
    \ &z : a) {\n      z = {F(rd(31) - 15), F(rd(31) - 15)};\n    }\n    if (std::imag(std::conj(a[1]\
    \ - a[0]) * (a[2] - a[0])) == 0) {\n      continue;\n    }\n    auto q = morley_trisector_triangle(a[0],\
    \ a[1], a[2]);\n    auto angle = [](P p, P u, P v) { return std::abs(std::arg((u\
    \ - p) / (v - p))); };\n    for (int k = 0; k < 3; ++k) {\n      P u = a[(k +\
    \ 1) % 3], v = a[(k + 2) % 3];\n      ck(std::abs(3 * angle(u, v, q[k]) - angle(u,\
    \ v, a[k])) < 1e-8L &&\n         std::abs(3 * angle(v, u, q[k]) - angle(v, u,\
    \ a[k])) < 1e-8L);\n      ck(std::abs(std::abs(q[k] - q[(k + 1) % 3]) - std::abs(q[(k\
    \ + 2) % 3] - q[k])) < 1e-8L);\n    }\n  }\n  for (int tc = 0; tc < 700; ++tc)\
    \ {\n    std::vector<std::pair<int, int>> s(1 + rd(8));\n    for (auto &p : s)\
    \ {\n      p = {1 + rd(30), 1 + rd(30)};\n    }\n    int k = 1 + rd(20);\n   \
    \ auto z = congruent_square_sheet_choice(s, k);\n    F best = -1;\n    std::size_t\
    \ idx = 0;\n    for (std::size_t i = 0; i < s.size(); ++i) {\n      auto [w, h]\
    \ = s[i];\n      F l = 0, r = 31;\n      for (int j = 0; j < 65; ++j) {\n    \
    \    F m = (l + r) / 2;\n        if (std::floor(w / m) * std::floor(h / m) >=\
    \ k) {\n          l = m;\n        } else {\n          r = m;\n        }\n    \
    \  }\n      if (l > best + 1e-10L) {\n        best = l;\n        idx = i;\n  \
    \    }\n    }\n    ck(z.sheet == idx && std::abs(F(z.num) / z.den - best) < 1e-8L\
    \ && z.rows * z.cols >= k);\n  }\n  for (int tc = 0; tc < 400; ++tc) {\n    int\
    \ n = 1 + rd(8);\n    std::vector<std::vector<InkPolygonPoint>> a;\n    std::vector<std::array<int,\
    \ 4>> rect;\n    for (int i = 0; i < n; ++i) {\n      int x = rd(17) - 8, y =\
    \ rd(17) - 8, w = 1 + rd(8), h = 1 + rd(8);\n      a.push_back({{x, y}, {x + w,\
    \ y}, {x + w, y + h}, {x, y + h}});\n      rect.push_back({x, y, x + w, y + h});\n\
    \    }\n    auto z = filled_polygon_ink_groups(a);\n    std::vector<std::vector<int>>\
    \ adj(n, std::vector<int>(n));\n    for (int i = 0; i < n; ++i) {\n      for (int\
    \ j = 0; j < n; ++j) {\n        auto l = rect[i], r = rect[j];\n        adj[i][j]\
    \ = std::max(l[0], r[0]) <= std::min(l[2], r[2]) &&\n                    std::max(l[1],\
    \ r[1]) <= std::min(l[3], r[3]);\n      }\n    }\n    for (int k = 0; k < n; ++k)\
    \ {\n      for (int i = 0; i < n; ++i) {\n        for (int j = 0; j < n; ++j)\
    \ {\n          adj[i][j] |= adj[i][k] & adj[k][j];\n        }\n      }\n    }\n\
    \    for (int i = 0; i < n; ++i) {\n      for (int j = 0; j < n; ++j) {\n    \
    \    ck((z.label[i] == z.label[j]) == bool(adj[i][j]));\n      }\n    }\n  }\n\
    \  std::vector<InkPolygonPoint> el{{0, 0}, {4, 0}, {4, 1}, {1, 1}, {1, 4}, {0,\
    \ 4}},\n      notch{{2, 2}, {3, 2}, {2, 3}};\n  ck(filled_polygon_ink_groups({el,\
    \ notch}).count == 2);\n  for (int tc = 0; tc < 450; ++tc) {\n    int h = 2 +\
    \ rd(3), w = 2 + rd(3), n = h * w;\n    std::vector<std::vector<ArrowSigns>> a(h,\
    \ std::vector<ArrowSigns>(w));\n    for (auto &r : a) {\n      for (auto &v :\
    \ r) {\n        for (auto &u : v) {\n          u = rd(8);\n        }\n      }\n\
    \    }\n    Cell s{rd(h), rd(w)}, g{rd(h), rd(w)};\n    int f = rd(4);\n    auto\
    \ z = approach_signed_arrow_maze(a, s, f, g);\n    std::vector<int> dist(4 * n,\
    \ 10000);\n    auto inside = [&](int r, int c) { return r >= 0 && r < h && c >=\
    \ 0 && c < w; };\n    int rr = s.r + detail::dr[f], cc = s.c + detail::dc[f];\n\
    \    if (inside(rr, cc)) {\n      dist[4 * (rr * w + cc) + f] = 1;\n    }\n  \
    \  for (int u = 0; u < 4 * n; ++u) {\n      bool upd = false;\n      for (int\
    \ r = 0; r < h; ++r) {\n        for (int c = 0; c < w; ++c) {\n          for (int\
    \ d = 0; d < 4; ++d) {\n            for (int j = 0; j < 3; ++j) {\n          \
    \    int k = (d + 3 + j) % 4, x = r + detail::dr[k], y = c + detail::dc[k];\n\
    \              if (inside(x, y) && (a[r][c][d] >> j & 1U) &&\n               \
    \   dist[4 * (x * w + y) + k] > dist[4 * (r * w + c) + d] + 1) {\n           \
    \     dist[4 * (x * w + y) + k] = dist[4 * (r * w + c) + d] + 1;\n           \
    \     upd = true;\n              }\n            }\n          }\n        }\n  \
    \    }\n      if (!upd) {\n        break;\n      }\n    }\n    int best = *std::min_element(dist.begin()\
    \ + 4 * (g.r * w + g.c),\n                                 dist.begin() + 4 *\
    \ (g.r * w + g.c) + 4);\n    ck(z ? (z->front() == s && z->back() == g && int(z->size())\
    \ == best + 1) : best == 10000);\n  }\n  for (unsigned board = 0; board < (1U\
    \ << 9); ++board) {\n    Bits b(3, \"000\");\n    for (int i = 0; i < 9; ++i)\
    \ {\n      if (board >> i & 1U) {\n        b[i / 3][i % 3] = '1';\n      }\n \
    \   }\n    std::vector<unsigned> sq;\n    for (int r = 0; r < 3; ++r) {\n    \
    \  for (int c = 0; c < 3; ++c) {\n        for (int l = 1; r + l <= 3 && c + l\
    \ <= 3; ++l) {\n          unsigned m = 0;\n          for (int i = 0; i < l; ++i)\
    \ {\n            for (int j = 0; j < l; ++j) {\n              m |= 1U << ((r +\
    \ i) * 3 + c + j);\n            }\n          }\n          if ((m & board) == m)\
    \ {\n            sq.push_back(m);\n          }\n        }\n      }\n    }\n  \
    \  std::array<int, 512> dp;\n    dp.fill(20);\n    dp[0] = 0;\n    for (auto m\
    \ : sq) {\n      for (unsigned i = 0; i < 512; ++i) {\n        dp[i | m] = std::min(dp[i\
    \ | m], dp[i] + 1);\n      }\n    }\n    auto z = overlapping_square_carpets(b);\n\
    \    unsigned m = 0;\n    for (auto x : z) {\n      for (int i = 0; i < x.side;\
    \ ++i) {\n        for (int j = 0; j < x.side; ++j) {\n          m |= 1U << ((x.corner.r\
    \ + i) * 3 + x.corner.c + j);\n        }\n      }\n    }\n    ck(int(z.size())\
    \ == dp[board] && m == board);\n  }\n  for (int tc = 0; tc < 200; ++tc) {\n  \
    \  int h = 1 + rd(3), w = 1 + rd(3), n = h * w;\n    std::vector<Cell> d;\n  \
    \  for (int i = 0; i < 4; ++i) {\n      d.push_back({rd(5) - 2, rd(5) - 2});\n\
    \    }\n    std::vector<int> v(n);\n    for (int i = 0; i < n; ++i) {\n      v[i]\
    \ = i;\n    }\n    int total = 0;\n    if (n % 2 == 0) {\n      do {\n       \
    \ bool ok = true;\n        for (int i = 0; i < n; i += 2) {\n          int r =\
    \ v[i] / w - v[i + 1] / w, c = v[i] % w - v[i + 1] % w;\n          ok &= v[i]\
    \ < v[i + 1] && (!i || v[i - 2] < v[i]) &&\n                (std::find(d.begin(),\
    \ d.end(), Cell{r, c}) != d.end() ||\n                 std::find(d.begin(), d.end(),\
    \ Cell{-r, -c}) != d.end());\n        }\n        total += ok;\n      } while (std::next_permutation(v.begin(),\
    \ v.end()));\n    }\n    ck(offset_memory_pair_layouts(h, w, d) == total);\n \
    \ }\n  std::cout << count48 << \" independent grid checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/TangentCircleRingGaps.hpp
  - daily/algorithm/CenterReturnBilliards.hpp
  - daily/algorithm/NestedCircularOrbits.hpp
  - daily/algorithm/ColoredShapeOverprint.hpp
  - daily/algorithm/MorleyTrisectorTriangle.hpp
  - daily/algorithm/CongruentSquareSheetChoice.hpp
  - daily/algorithm/FilledPolygonInkGroups.hpp
  - daily/algorithm/ApproachSignedArrowMaze.hpp
  - daily/algorithm/OverlappingSquareCarpets.hpp
  - daily/algorithm/OffsetMemoryPairLayouts.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_48.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_48.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_48.cpp
- /library/tests/sequence_grid2_48.cpp.html
title: tests/sequence_grid2_48.cpp
---
