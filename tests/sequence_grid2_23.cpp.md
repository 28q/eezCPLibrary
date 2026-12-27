---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CornerMotifFlagCompletions.hpp
    title: "\u4E09\u6587\u5B57\u306EL\u5B57\u6A21\u69D8\u3092\u542B\u3080\u65D7\u306E\
      \u88DC\u5B8C\u6570\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CuboidFaceContacts.hpp
    title: "\u4F53\u7A4D\u306E\u91CD\u306A\u3089\u306A\u3044\u683C\u5B50\u76F4\u65B9\
      \u4F53\u306E\u63A5\u89E6\u76F8\u624B\u3068\u9762\u7A4D\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CuboidMultiplicityVolumeProfile.hpp
    title: "K\u500B\u4EE5\u4E0A\u306E\u76F4\u65B9\u4F53\u3067\u8986\u308F\u308C\u305F\
      \u7A7A\u9593\u306E\u4F53\u7A4D\u3092\u5168K\u3067\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExactPatchClassGrid.hpp
    title: "\u540C\u3058\u5927\u304D\u3055\u306E\u5168\u3066\u306E\u7A93\u3092\u5B8C\
      \u5168\u4E00\u81F4\u3067\u5206\u985E\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ExteriorHexFacade.hpp
    title: "\u516D\u89D2\u5F62\u306E\u5EFA\u7269\u3067\u5916\u304B\u3089\u98FE\u308C\
      \u308B\u58C1\u306E\u9577\u3055\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LongestThinIceTrail.hpp
    title: "\u5272\u3063\u305F\u6C37\u306B\u623B\u3089\u305A\u6B69\u3051\u308B\u6700\
      \u5927\u30DE\u30B9\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedMazeCheckpoints.hpp
    title: "\u58C1\u3092\u907F\u3051\u6307\u5B9A\u3055\u308C\u305F\u9806\u3067\u30C1\
      \u30A7\u30C3\u30AF\u30DD\u30A4\u30F3\u30C8\u3092\u305F\u3069\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SandcastleWaveTimes.hpp
    title: "\u7802\u306E\u5F37\u5EA6\u3068\u5468\u56F2\u516B\u30DE\u30B9\u306B\u3088\
      \u308B\u540C\u6642\u5D29\u58CA\u6642\u523B\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SpacedTurnPathCount.hpp
    title: "\u9023\u7D9A\u3057\u305F\u4E8C\u4EA4\u70B9\u3067\u66F2\u304C\u3089\u306A\
      \u3044\u5358\u8ABF\u7D4C\u8DEF\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeCubeOverlapVolumes.hpp
    title: "\u91CD\u306A\u308A\u306E\u591A\u91CD\u5EA6\u5225\u4F53\u7A4D\u304B\u3089\
      \u540C\u3058\u5927\u304D\u3055\u306E\u4E09\u7ACB\u65B9\u4F53\u3092\u7F6E\u304F"
  - icon: ':warning:'
    path: daily/geometry/BoxUnionVolume.hpp
    title: "\u8EF8\u5E73\u884C\u306A3\u6B21\u5143\u76F4\u65B9\u4F53\u306E\u548C\u96C6\
      \u5408\u306E\u4F53\u7A4D"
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
    \ daily/algorithm/CuboidFaceContacts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/CuboidFaceContacts.hpp\"\n#include \"../daily/algorithm/ThreeCubeOverlapVolumes.hpp\"\
    \n#include \"../daily/algorithm/CuboidMultiplicityVolumeProfile.hpp\"\n#include\
    \ \"../daily/algorithm/ExteriorHexFacade.hpp\"\n#include \"../daily/algorithm/OrderedMazeCheckpoints.hpp\"\
    \n#include \"../daily/algorithm/SpacedTurnPathCount.hpp\"\n#include \"../daily/algorithm/SandcastleWaveTimes.hpp\"\
    \n#include \"../daily/algorithm/LongestThinIceTrail.hpp\"\n#include \"../daily/algorithm/ExactPatchClassGrid.hpp\"\
    \n#include \"../daily/algorithm/CornerMotifFlagCompletions.hpp\"\n#include <iostream>\n\
    #include <random>\n#include <set>\nusing namespace eez::daily::board;\nnamespace\
    \ {\nint checks = 0;\nvoid ck(bool b) {\n  if (!b) {\n    throw std::logic_error(\"\
    case \" + std::to_string(checks));\n  }\n  ++checks;\n}\nstd::mt19937 gen(202623);\n\
    int rnd(int n) { return gen() % n; }\nusing Box = eez::daily::AxisAlignedBox3;\n\
    using A = std::array<int, 3>;\nvoid boxes() {\n  for (int it = 0; it < 500; ++it)\
    \ {\n    std::vector<Box> a, b;\n    int n = rnd(10);\n    for (int i = 0; i <\
    \ n; ++i) {\n      Box p{rnd(5) - 2, rnd(5) - 2, rnd(5) - 2, rnd(5) - 2, rnd(5)\
    \ - 2, rnd(5) - 2};\n      if (p.xl > p.xr) {\n        std::swap(p.xl, p.xr);\n\
    \      }\n      if (p.yl > p.yr) {\n        std::swap(p.yl, p.yr);\n      }\n\
    \      if (p.zl > p.zr) {\n        std::swap(p.zl, p.zr);\n      }\n      a.push_back(p);\n\
    \      if (p.xl == p.xr || p.yl == p.yr || p.zl == p.zr) {\n        continue;\n\
    \      }\n      bool ok = true;\n      for (auto q : b) {\n        if (p.xl <\
    \ q.xr && q.xl < p.xr && p.yl < q.yr && q.yl < p.yr && p.zl < q.zr &&\n      \
    \      q.zl < p.zr) {\n          ok = false;\n        }\n      }\n      if (ok)\
    \ {\n        b.push_back(p);\n      }\n    }\n    std::vector<std::uint64_t> histogram(n\
    \ + 1);\n    for (int x = -2; x < 2; ++x) {\n      for (int y = -2; y < 2; ++y)\
    \ {\n        for (int z = -2; z < 2; ++z) {\n          int k = 0;\n          for\
    \ (auto p : a) {\n            k += p.xl <= x && x < p.xr && p.yl <= y && y < p.yr\
    \ && p.zl <= z && z < p.zr;\n          }\n          for (int j = 1; j <= k; ++j)\
    \ {\n            ++histogram[j];\n          }\n        }\n      }\n    }\n   \
    \ ck(cuboid_multiplicity_volume_profile(a) == histogram);\n    std::map<std::pair<int,\
    \ int>, int> want, got;\n    for (int i = 0; i < int(b.size()); ++i) {\n     \
    \ for (int j = 0; j < i; ++j) {\n        auto p = b[i], q = b[j];\n        A over{int(std::min(p.xr,\
    \ q.xr) - std::max(p.xl, q.xl)),\n               int(std::min(p.yr, q.yr) - std::max(p.yl,\
    \ q.yl)),\n               int(std::min(p.zr, q.zr) - std::max(p.zl, q.zl))};\n\
    \        std::sort(over.begin(), over.end());\n        if (over[0] == 0 && over[1]\
    \ > 0) {\n          want[{j, i}] = over[1] * over[2];\n        }\n      }\n  \
    \  }\n    for (auto c : cuboid_face_contacts(b)) {\n      ck(got.emplace(std::pair{c.a,\
    \ c.b}, c.area).second);\n    }\n    ck(got == want);\n  }\n  bool threw = false;\n\
    \  try {\n    (void)cuboid_multiplicity_volume_profile({{INT64_MIN, INT64_MAX,\
    \ 0, 2, 0, 1}});\n  } catch (std::overflow_error const &) {\n    threw = true;\n\
    \  }\n  ck(threw);\n}\nA volumes(int l, const std::array<A, 3> &p) {\n  std::map<A,\
    \ int> vox;\n  for (auto [x, y, z] : p) {\n    for (int i = x; i < x + l; ++i)\
    \ {\n      for (int j = y; j < y + l; ++j) {\n        for (int k = z; k < z +\
    \ l; ++k) {\n          ++vox[{i, j, k}];\n        }\n      }\n    }\n  }\n  A\
    \ f{};\n  for (auto [v, t] : vox) {\n    (void)v;\n    ++f[t - 1];\n  }\n  return\
    \ f;\n}\nvoid cubes() {\n  for (int l : {1, 2}) {\n    std::set<A> feas;\n   \
    \ std::vector<A> starts;\n    for (int x = -l; x <= l; ++x) {\n      for (int\
    \ y = -l; y <= l; ++y) {\n        for (int z = -l; z <= l; ++z) {\n          starts.push_back({x,\
    \ y, z});\n        }\n      }\n    }\n    for (auto b : starts) {\n      for (auto\
    \ c : starts) {\n        feas.insert(volumes(l, {{{0, 0, 0}, b, c}}));\n     \
    \ }\n    }\n    int V = l * l * l;\n    for (int b = 0; b <= 3 * V / 2; ++b) {\n\
    \      for (int c = 0; c <= V; ++c) {\n        int a = 3 * V - 2 * b - 3 * c;\n\
    \        auto p = three_cube_overlap_volumes(l, a, b, c);\n        ck(bool(p)\
    \ == feas.contains({a, b, c}));\n        if (p) {\n          ck(volumes(l, *p)\
    \ == A{a, b, c});\n        }\n      }\n    }\n  }\n}\nint hex_oracle(Bits a) {\n\
    \  using P = std::pair<int, int>;\n  std::set<P> stones, air;\n  int h = a.size(),\
    \ w = a.front().size();\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0;\
    \ c < w; ++c) {\n      if (a[r][c] == '1') {\n        stones.emplace(r, 2 * c\
    \ + (r % 2 == 0));\n      }\n    }\n  }\n  const std::array<P, 6> ds{{{0, 2},\
    \ {0, -2}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}}};\n  std::vector<P> q{{-2, -3}};\n\
    \  air.insert(q[0]);\n  for (std::size_t i = 0; i < q.size(); ++i) {\n    for\
    \ (auto [dr, dc] : ds) {\n      auto [r, x] = q[i];\n      P v{r + dr, x + dc};\n\
    \      if (v.first >= -2 && v.first <= h + 1 && v.second >= -3 && v.second <=\
    \ 2 * w + 3 &&\n          !stones.contains(v) && air.insert(v).second) {\n   \
    \     q.push_back(v);\n      }\n    }\n  }\n  int ret = 0;\n  for (auto [r, x]\
    \ : stones) {\n    for (auto [dr, dx] : ds) {\n      ret += air.contains({r +\
    \ dr, x + dx});\n    }\n  }\n  return ret;\n}\nint checkpoint_oracle(const Bits\
    \ &b, const std::vector<Cell> &p) {\n  int h = b.size(), w = b[0].size();\n  auto\
    \ consume = [&](int s, int i) {\n    while (s < int(p.size()) && p[s] == Cell{i\
    \ / w, i % w}) {\n      ++s;\n    }\n    return s;\n  };\n  int i = p[0].r * w\
    \ + p[0].c;\n  std::vector<std::pair<int, int>> q{{consume(0, i), i}};\n  std::map<std::pair<int,\
    \ int>, int> dist{{q[0], 0}};\n  for (std::size_t z = 0; z < q.size(); ++z) {\n\
    \    auto [k, j] = q[z];\n    if (k == int(p.size())) {\n      return dist[q[z]];\n\
    \    }\n    for (int x = 0; x < h * w; ++x) {\n      if (std::abs(x / w - j /\
    \ w) + std::abs(x % w - j % w) == 1 && b[x / w][x % w] == '0') {\n        std::pair\
    \ s{consume(k, x), x};\n        if (!dist.contains(s)) {\n          dist[s] =\
    \ dist[q[z]] + 1;\n          q.push_back(s);\n        }\n      }\n    }\n  }\n\
    \  return -1;\n}\nint spaced(const Bits &b) {\n  int h = b.size(), w = b[0].size(),\
    \ n = h + w - 2, count = 0;\n  for (int mask = 0; mask < 1 << n; ++mask) {\n \
    \   int r = 0, c = 0, last = -1, change = -2;\n    bool ok = b[0][0] == '0';\n\
    \    for (int i = 0; i < n && ok; ++i) {\n      int d = mask >> i & 1;\n     \
    \ r += d;\n      c += 1 - d;\n      if (i && d != last) {\n        if (change\
    \ == i - 1) {\n          ok = false;\n        }\n        change = i;\n      }\n\
    \      last = d;\n      ok = ok && r < h && c < w && b[r][c] == '0';\n    }\n\
    \    count += ok && r == h - 1 && c == w - 1;\n  }\n  return count;\n}\nint thin(const\
    \ Bits &b) {\n  int h = b.size(), w = b[0].size(), n = h * w;\n  std::vector<int>\
    \ end(1 << n);\n  int res = 0;\n  for (int i = 0; i < n; ++i) {\n    if (b[i /\
    \ w][i % w] == '1') {\n      end[1 << i] = 1 << i;\n    }\n  }\n  for (int m =\
    \ 1; m < 1 << n; ++m) {\n    if (end[m]) {\n      res = std::max(res, std::popcount(unsigned(m)));\n\
    \      for (int i = 0; i < n; ++i) {\n        if (end[m] >> i & 1) {\n       \
    \   for (int j = 0; j < n; ++j) {\n            if (!(m >> j & 1) && b[j / w][j\
    \ % w] == '1' &&\n                std::abs(i / w - j / w) + std::abs(i % w - j\
    \ % w) == 1) {\n              end[m | 1 << j] |= 1 << j;\n            }\n    \
    \      }\n        }\n      }\n    }\n  }\n  return res;\n}\nvoid binary() {\n\
    \  for (int it = 0; it < 800; ++it) {\n    int h = rnd(3) + 1, w = rnd(4) + 1;\n\
    \    Bits b(h, std::string(w, '0'));\n    for (auto &row : b) {\n      for (auto\
    \ &x : row) {\n        x = '0' + rnd(2);\n      }\n    }\n    ck(exterior_hex_facade(b)\
    \ == hex_oracle(b));\n    ck(int(spaced_turn_path_count(b, 60)) == spaced(b) %\
    \ 60);\n    ck(longest_thin_ice_trail(b) == thin(b));\n    std::vector<Cell> open;\n\
    \    for (int i = 0; i < h * w; ++i) {\n      if (b[i / w][i % w] == '0') {\n\
    \        open.push_back({i / w, i % w});\n      }\n    }\n    if (open.empty())\
    \ {\n      continue;\n    }\n    std::vector<Cell> p;\n    for (int i = 0, n =\
    \ rnd(5) + 1; i < n; ++i) {\n      p.push_back(open[rnd(open.size())]);\n    }\n\
    \    auto v = ordered_maze_checkpoints(b, p);\n    ck((v ? v->steps : -1) == checkpoint_oracle(b,\
    \ p));\n    if (v) {\n      ck(int(v->path.size()) == v->steps + 1);\n      int\
    \ k = 0;\n      for (int i = 0; i < int(v->path.size()); ++i) {\n        auto\
    \ t = v->path[i];\n        ck(t.r >= 0 && t.r < h && t.c >= 0 && t.c < w && b[t.r][t.c]\
    \ == '0');\n        if (i) {\n          ck(std::abs(t.r - v->path[i - 1].r) +\
    \ std::abs(t.c - v->path[i - 1].c) == 1);\n        }\n        while (k < int(p.size())\
    \ && t == p[k]) {\n          ++k;\n        }\n      }\n      ck(k == int(p.size()));\n\
    \    }\n  }\n  bool threw = false;\n  try {\n    (void)longest_thin_ice_trail({\"\
    11\"}, 1);\n  } catch (std::length_error const &) {\n    threw = true;\n  }\n\
    \  ck(threw);\n}\nvoid sand() {\n  for (int it = 0; it < 1000; ++it) {\n    int\
    \ h = 1 + rnd(5), w = 1 + rnd(5);\n    Bits b(h, std::string(w, '.'));\n    Matrix\
    \ t(h, std::vector<std::int32_t>(w));\n    for (int i = 0; i < h * w; ++i) {\n\
    \      if (rnd(3)) {\n        b[i / w][i % w] = '1' + rnd(9);\n        t[i / w][i\
    \ % w] = -1;\n      }\n    }\n    auto a = b;\n    int wave = 0;\n    while (true)\
    \ {\n      auto next = a;\n      for (int r = 0; r < h; ++r) {\n        for (int\
    \ c = 0; c < w; ++c) {\n          if (a[r][c] != '.') {\n            int k = 0;\n\
    \            for (int y = 0; y < h; ++y) {\n              for (int x = 0; x <\
    \ w; ++x) {\n                k += std::max(std::abs(r - y), std::abs(c - x)) ==\
    \ 1 && a[y][x] == '.';\n              }\n            }\n            if (k >= a[r][c]\
    \ - '0') {\n              next[r][c] = '.';\n              t[r][c] = wave + 1;\n\
    \            }\n          }\n        }\n      }\n      if (next == a) {\n    \
    \    break;\n      }\n      a = next;\n      ++wave;\n    }\n    ck(sandcastle_wave_times(b)\
    \ == std::pair{wave, t});\n  }\n}\nvoid patches() {\n  for (int it = 0; it < 750;\
    \ ++it) {\n    int h = 1 + rnd(7), w = 1 + rnd(7);\n    Bits b(h, std::string(w,\
    \ 0));\n    for (auto &row : b) {\n      for (char &x : row) {\n        x = char(rnd(3)\
    \ * 110);\n      }\n    }\n    int ph = rnd(h) + 1, pw = rnd(w) + 1;\n    std::map<Bits,\
    \ int> ids;\n    Matrix want(h - ph + 1, std::vector<std::int32_t>(w - pw + 1));\n\
    \    for (int r = 0; r + ph <= h; ++r) {\n      for (int c = 0; c + pw <= w; ++c)\
    \ {\n        Bits patch;\n        for (int i = 0; i < ph; ++i) {\n          patch.push_back(b[r\
    \ + i].substr(c, pw));\n        }\n        want[r][c] = ids.try_emplace(patch,\
    \ int(ids.size())).first->second;\n      }\n    }\n    ck(exact_patch_class_grid(b,\
    \ ph, pw) == std::pair{int(ids.size()), want});\n  }\n}\nint color(Bits &a, int\
    \ i) {\n  int h = a.size(), w = a[0].size();\n  if (i == h * w) {\n    for (int\
    \ y = 0; y + 1 < h; ++y) {\n      for (int x = 0; x + 1 < w; ++x) {\n        if\
    \ (a[y][x] == 'J' && a[y][x + 1] == 'O' && a[y + 1][x] == 'I') {\n          return\
    \ 1;\n        }\n      }\n    }\n    return 0;\n  }\n  if (a[i / w][i % w] !=\
    \ '?') {\n    return color(a, i + 1);\n  }\n  int s = 0;\n  for (char c : std::string(\"\
    JOI\")) {\n    a[i / w][i % w] = c;\n    s += color(a, i + 1);\n  }\n  a[i / w][i\
    \ % w] = '?';\n  return s;\n}\nvoid flags() {\n  for (int it = 0; it < 900; ++it)\
    \ {\n    int h = 1 + rnd(3), w = 1 + rnd(3);\n    Bits a(h, std::string(w, '?'));\n\
    \    for (auto &row : a) {\n      for (char &c : row) {\n        c = std::string(\"\
    JOI??\")[rnd(5)];\n      }\n    }\n    std::uint32_t m = it % 9 == 0 ? UINT32_MAX\
    \ : 1 + rnd(100);\n    ck(corner_motif_flag_completions(a, m) == color(a, 0) %\
    \ m);\n  }\n}\n} // namespace\nint main() {\n  boxes();\n  cubes();\n  binary();\n\
    \  sand();\n  patches();\n  flags();\n  std::cout << checks << \" independent\
    \ checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/CuboidFaceContacts.hpp
  - daily/geometry/BoxUnionVolume.hpp
  - daily/algorithm/ThreeCubeOverlapVolumes.hpp
  - daily/algorithm/CuboidMultiplicityVolumeProfile.hpp
  - daily/algorithm/ExteriorHexFacade.hpp
  - daily/algorithm/OrderedMazeCheckpoints.hpp
  - daily/algorithm/SpacedTurnPathCount.hpp
  - daily/algorithm/SandcastleWaveTimes.hpp
  - daily/algorithm/LongestThinIceTrail.hpp
  - daily/algorithm/ExactPatchClassGrid.hpp
  - daily/algorithm/CornerMotifFlagCompletions.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_23.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_23.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_23.cpp
- /library/tests/sequence_grid2_23.cpp.html
title: tests/sequence_grid2_23.cpp
---
