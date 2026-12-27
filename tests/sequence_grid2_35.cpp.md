---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AsteroidSightStations.hpp
    title: "\u540C\u4E00\u76F4\u7DDA\u4E0A\u306E\u624B\u524D\u306E\u70B9\u3060\u3051\
      \u3092\u898B\u901A\u305B\u308B\u89B3\u6E2C\u5730\u70B9\u3092\u63A2\u3059"
  - icon: ':warning:'
    path: daily/algorithm/CascadingFlashRaster.hpp
    title: "8\u8FD1\u508D\u3078\u9023\u9396\u3059\u308B\u767A\u5149\u76E4\u306E\u7DCF\
      \u767A\u5149\u6570\u3068\u521D\u56DE\u540C\u671F\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CrowdingSeatEquilibrium.hpp
    title: "\u5468\u56F2\u306E\u6DF7\u307F\u5177\u5408\u3067\u4E00\u6589\u306B\u7740\
      \u5E2D\u30FB\u96E2\u5E2D\u3059\u308B\u5EA7\u5E2D\u76E4\u3092\u5B89\u5B9A\u307E\
      \u3067\u66F4\u65B0\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DihedralPatchEnlargement.hpp
    title: "\u56DE\u8EE2\u30FB\u93E1\u6620\u3092\u540C\u4E00\u8996\u3059\u308B2\xD7\
      2\u30FB3\xD73\u30BF\u30A4\u30EB\u7F6E\u63DB\u3067\u7D75\u3092\u62E1\u5927\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/FiniteManhattanTerritories.hpp
    title: "\u5404\u5730\u70B9\u304C\u552F\u4E00\u306E\u6700\u8FD1\u508D\u306B\u306A\
      \u308B\u683C\u5B50\u9818\u57DF\u306E\u5927\u304D\u3055\u3068\u6709\u9650\u6027\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IrregularKeypadStroke.hpp
    title: "\u7A74\u306E\u3042\u308B\u30AD\u30FC\u30D1\u30C3\u30C9\u3067\u65B9\u5411\
      \u5217\u306E\u5404\u884C\u672B\u306B\u6307\u3059\u30AD\u30FC\u3092\u8AAD\u3080"
  - icon: ':warning:'
    path: daily/algorithm/PixelPanelCommands.hpp
    title: "\u70B9\u706F\u77E9\u5F62\u3068\u884C\u30FB\u5217\u30B9\u30AF\u30ED\u30FC\
      \u30EB\u3092\u53D7\u3051\u308B\u8868\u793A\u76E4\u3092\u66F4\u65B0\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ReadingOrderRailCollision.hpp
    title: "\u8AAD\u66F8\u9806\u306B\u8D70\u308B\u30C8\u30ED\u30C3\u30B3\u304C\u6700\
      \u521D\u306B\u885D\u7A81\u3059\u308B\u30DE\u30B9\u3068\u6642\u523B\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TurningTubeLetterTrace.hpp
    title: "\u4EA4\u5DEE\u3067\u306F\u76F4\u9032\u3057\u66F2\u304C\u308A\u5370\u3067\
      \u3060\u3051\u6298\u308C\u308B\u7DDA\u8DEF\u56F3\u306E\u6587\u5B57\u3092\u8AAD\
      \u3080"
  - icon: ':warning:'
    path: daily/algorithm/TwoPhaseTorusTraffic.hpp
    title: "\u6771\u884C\u7FA4\u30FB\u5357\u884C\u7FA4\u304C\u9806\u306B\u4E00\u6589\
      \u79FB\u52D5\u3059\u308B\u30C8\u30FC\u30E9\u30B9\u76E4\u306E\u505C\u6B62\u6642\
      \u523B\u3092\u8ABF\u3079\u308B"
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
    \ daily/algorithm/IrregularKeypadStroke.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/IrregularKeypadStroke.hpp\"\n#include \"../daily/algorithm/PixelPanelCommands.hpp\"\
    \n#include \"../daily/algorithm/TurningTubeLetterTrace.hpp\"\n#include \"../daily/algorithm/DihedralPatchEnlargement.hpp\"\
    \n#include \"../daily/algorithm/FiniteManhattanTerritories.hpp\"\n#include \"\
    ../daily/algorithm/ReadingOrderRailCollision.hpp\"\n#include \"../daily/algorithm/AsteroidSightStations.hpp\"\
    \n#include \"../daily/algorithm/CascadingFlashRaster.hpp\"\n#include \"../daily/algorithm/CrowdingSeatEquilibrium.hpp\"\
    \n#include \"../daily/algorithm/TwoPhaseTorusTraffic.hpp\"\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing namespace eez::daily::board;\nint\
    \ checks = 0;\nvoid test(bool b) {\n  assert(b);\n  ++checks;\n}\nint main() {\n\
    \  std::mt19937 g(351122);\n  for (int t = 0; t < 550; ++t) {\n    int h = 1 +\
    \ g() % 5, w = 1 + g() % 4;\n    std::vector<std::string> a(h, std::string(w,\
    \ ' '));\n    Cell p{int(g() % h), int(g() % w)};\n    for (auto &r : a) {\n \
    \     for (auto &c : r) {\n        c = g() % 4 == 0 ? ' ' : char('a' + g() % 10);\n\
    \      }\n    }\n    a[p.r][p.c] = 'A';\n    std::vector<std::string> lines;\n\
    \    for (int i = 0; i < 5; ++i) {\n      std::string s;\n      for (int j = g()\
    \ % 12; j--;) {\n        s += \"URDL\"[g() % 4];\n      }\n      lines.push_back(s);\n\
    \    }\n    auto q = irregular_keypad_stroke(a, p, lines);\n    for (int i = 0;\
    \ i < 5; ++i) {\n      for (char c : lines[i]) {\n        int r = p.r + (c ==\
    \ 'D') - (c == 'U'), x = p.c + (c == 'R') - (c == 'L');\n        if (r >= 0 &&\
    \ r < h && x >= 0 && x < w && a[r][x] != ' ') {\n          p = {r, x};\n     \
    \   }\n      }\n      test(q.ends[i] == p && q.keys[i] == a[p.r][p.c]);\n    }\n\
    \    PixelPanelCommands panel(h, w);\n    Bits exp(h, std::string(w, '0'));\n\
    \    for (int j = 0; j < 22; ++j) {\n      int op = g() % 3;\n      if (!op) {\n\
    \        int R = g() % (h + 1), C = g() % (w + 1);\n        panel.light(R, C);\n\
    \        for (int i = 0; i < R; ++i) {\n          for (int x = 0; x < C; ++x)\
    \ {\n            exp[i][x] = '1';\n          }\n        }\n      } else if (op\
    \ == 1) {\n        int r = g() % h, n = g() % 27;\n        panel.row_right(r,\
    \ n);\n        while (n--) {\n          char c = exp[r].back();\n          exp[r].pop_back();\n\
    \          exp[r].insert(exp[r].begin(), c);\n        }\n      } else {\n    \
    \    int c = g() % w, n = g() % 28;\n        panel.column_down(c, n);\n      \
    \  while (n--) {\n          char v = exp.back()[c];\n          for (int i = h\
    \ - 1; i > 0; --i) {\n            exp[i][c] = exp[i - 1][c];\n          }\n  \
    \        exp[0][c] = v;\n        }\n      }\n      int count = 0;\n      for (auto\
    \ &r : exp) {\n        count += std::count(r.begin(), r.end(), '1');\n      }\n\
    \      test(exp == panel.pixels() && count == panel.lit());\n    }\n  }\n  for\
    \ (int h = 2; h < 20; ++h) {\n    for (int w = 2; w < 16; ++w) {\n      for (int\
    \ left = 0; left < 2; ++left) {\n        std::vector<std::string> b(h, std::string(w,\
    \ ' '));\n        int c = left ? w - 1 : 0;\n        std::string letters;\n  \
    \      for (int i = 0; i < h - 1; ++i) {\n          b[i][c] = char('A' + i % 26);\n\
    \          letters += b[i][c];\n        }\n        b[h - 1][c] = '+';\n      \
    \  for (int j = 1; j < w; ++j) {\n          int x = left ? c - j : c + j;\n  \
    \        b[h - 1][x] = char('A' + (j + 4) % 26);\n          letters += b[h - 1][x];\n\
    \        }\n        auto p = turning_tube_letter_trace(b);\n        test(p &&\
    \ p->letters == letters && p->cells == h + w - 1);\n      }\n    }\n  }\n  test(!turning_tube_letter_trace({\"\
    \ | \", \"-+-\"}));\n  test(!turning_tube_letter_trace({\" | \", \" + \"}));\n\
    \  auto rotate = [](Bits a) {\n    int n = a.size();\n    auto b = a;\n    for\
    \ (int i = 0; i < n; ++i) {\n      for (int j = 0; j < n; ++j) {\n        b[j][n\
    \ - i - 1] = a[i][j];\n      }\n    }\n    return b;\n  };\n  for (int n : {2,\
    \ 3}) {\n    for (int mask = 0; mask < (1 << (n * n)); ++mask) {\n      Bits tile(n,\
    \ std::string(n, '0')), output(n + 1, std::string(n + 1, '0'));\n      for (int\
    \ i = 0; i < n * n; ++i) {\n        if (mask >> i & 1) {\n          tile[i / n][i\
    \ % n] = '1';\n        }\n      }\n      for (auto &r : output) {\n        for\
    \ (auto &c : r) {\n          c = char('0' + g() % 2);\n        }\n      }\n  \
    \    std::vector<std::pair<Bits, Bits>> rule{{tile, output}};\n      for (int\
    \ flip = 0; flip < 2; ++flip) {\n        for (int t = 0; t < 4; ++t) {\n     \
    \     test(dihedral_patch_enlargement(tile, rule, 1) == output);\n          tile\
    \ = rotate(tile);\n        }\n        std::reverse(tile.begin(), tile.end());\n\
    \      }\n    }\n  }\n  test(!dihedral_patch_enlargement({\"01\", \"00\"}, {},\
    \ 1));\n  for (int mask = 1; mask < 512; ++mask) {\n    std::vector<Cell> ps;\n\
    \    for (int i = 0; i < 9; ++i) {\n      if (mask >> i & 1) {\n        ps.push_back({i\
    \ / 3, i % 3});\n      }\n    }\n    auto v = finite_manhattan_territories(ps);\n\
    \    std::vector<int> inside(ps.size());\n    std::vector<bool> unbound(ps.size());\n\
    \    for (int y = -5; y <= 7; ++y) {\n      for (int x = -5; x <= 7; ++x) {\n\
    \        int best = 100, w = -1;\n        bool tie = false;\n        for (int\
    \ i = 0; i < int(ps.size()); ++i) {\n          int d = std::abs(ps[i].r - y) +\
    \ std::abs(ps[i].c - x);\n          if (d < best) {\n            best = d;\n \
    \           w = i;\n            tie = false;\n          } else if (d == best)\
    \ {\n            tie = true;\n          }\n        }\n        if (!tie) {\n  \
    \        ++inside[w];\n          if (y < 0 || x < 0 || y > 2 || x > 2) {\n   \
    \         unbound[w] = true;\n          }\n        }\n      }\n    }\n    auto\
    \ z = asteroid_sight_stations(ps);\n    std::vector<int> visible(ps.size());\n\
    \    for (int i = 0; i < int(ps.size()); ++i) {\n      test(unbound[i] ? !v[i]\
    \ : v[i] == unsigned(inside[i]));\n      for (int j = 0; j < int(ps.size()); ++j)\
    \ {\n        if (i != j) {\n          int x = ps[j].c - ps[i].c, y = ps[j].r -\
    \ ps[i].r;\n          bool clear = true;\n          for (int k = 0; k < int(ps.size());\
    \ ++k) {\n            if (k != i && k != j) {\n              int dx = ps[k].c\
    \ - ps[i].c, dy = ps[k].r - ps[i].r;\n              if (dx * y == dy * x && dx\
    \ * x + dy * y > 0 && dx * x + dy * y < x * x + y * y) {\n                clear\
    \ = false;\n              }\n            }\n          }\n          visible[i]\
    \ += clear;\n        }\n      }\n    }\n    std::vector<int> win;\n    for (int\
    \ i = 0; i < int(ps.size()); ++i) {\n      if (visible[i] == *std::max_element(visible.begin(),\
    \ visible.end())) {\n        win.push_back(i);\n      }\n    }\n    test(z.visible\
    \ == visible && z.best == win);\n  }\n  for (int q = 0; q < 800; ++q) {\n    int\
    \ h = 3 + g() % 5, w = 3 + g() % 5;\n    std::vector<Cell> ring;\n    for (int\
    \ c = 0; c < w; ++c) {\n      ring.push_back({0, c});\n    }\n    for (int r =\
    \ 1; r < h; ++r) {\n      ring.push_back({r, w - 1});\n    }\n    for (int c =\
    \ w - 2; c >= 0; --c) {\n      ring.push_back({h - 1, c});\n    }\n    for (int\
    \ r = h - 2; r > 0; --r) {\n      ring.push_back({r, 0});\n    }\n    int n =\
    \ ring.size();\n    std::vector<std::string> a(h, std::string(w, ' '));\n    std::vector<int>\
    \ flat;\n    for (int i = 0; i < n; ++i) {\n      auto p = ring[i];\n      bool\
    \ edgeRow = !p.r || p.r == h - 1, edgeCol = !p.c || p.c == w - 1;\n      if (edgeCol\
    \ && edgeRow) {\n        a[p.r][p.c] = ((p.r == 0) == (p.c == 0)) ? '/' : '\\\\\
    ';\n      } else {\n        flat.push_back(i);\n        a[p.r][p.c] = edgeRow\
    \ ? '-' : '|';\n      }\n    }\n    std::shuffle(flat.begin(), flat.end(), g);\n\
    \    std::array<int, 2> idx{flat[0], flat[1]}, s{g() % 2 ? 1 : -1, g() % 2 ? 1\
    \ : -1};\n    for (int i = 0; i < 2; ++i) {\n      auto p = ring[idx[i]], next\
    \ = ring[(idx[i] + s[i] + n) % n];\n      a[p.r][p.c] = next.r > p.r ? 'v' : next.r\
    \ < p.r ? '^' : next.c > p.c ? '>' : '<';\n    }\n    int limit = g() % (2 * n\
    \ + 1);\n    auto hit = reading_order_rail_collision(a, limit);\n    int tick\
    \ = -1;\n    Cell x{};\n    for (int t = 1; t <= limit && tick < 0; ++t) {\n \
    \     auto p = ring[idx[0]], z = ring[idx[1]];\n      int f = std::pair(p.r, p.c)\
    \ < std::pair(z.r, z.c) ? 0 : 1;\n      for (int i : {f, 1 - f}) {\n        idx[i]\
    \ = (idx[i] + s[i] + n) % n;\n        if (idx[i] == idx[1 - i]) {\n          tick\
    \ = t;\n          x = ring[idx[i]];\n          break;\n        }\n      }\n  \
    \  }\n    test(bool(hit) == (tick >= 0));\n    if (hit) {\n      test(hit->tick\
    \ == unsigned(tick) && hit->at == x);\n    }\n  }\n  for (int q = 0; q < 480;\
    \ ++q) {\n    int h = 1 + g() % 4, w = 1 + g() % 5, T = g() % 10;\n    Matrix\
    \ a(h, std::vector<int>(w));\n    for (auto &r : a) {\n      for (auto &v : r)\
    \ {\n        v = g() % 10;\n      }\n    }\n    auto z = cascading_flash_raster(a,\
    \ T);\n    int tot = 0;\n    std::optional<int> sync;\n    for (int it = 1; it\
    \ <= T; ++it) {\n      for (auto &r : a) {\n        for (auto &v : r) {\n    \
    \      ++v;\n        }\n      }\n      std::set<std::pair<int, int>> done;\n \
    \     for (;;) {\n        std::vector<Cell> next;\n        for (int r = 0; r <\
    \ h; ++r) {\n          for (int c = 0; c < w; ++c) {\n            if (a[r][c]\
    \ > 9 && !done.count({r, c})) {\n              next.push_back({r, c});\n     \
    \       }\n          }\n        }\n        if (next.empty()) {\n          break;\n\
    \        }\n        for (auto p : next) {\n          done.emplace(p.r, p.c);\n\
    \          for (int r = 0; r < h; ++r) {\n            for (int c = 0; c < w; ++c)\
    \ {\n              if (std::max(std::abs(r - p.r), std::abs(c - p.c)) == 1) {\n\
    \                ++a[r][c];\n              }\n            }\n          }\n   \
    \     }\n      }\n      tot += done.size();\n      for (auto [y, x] : done) {\n\
    \        a[y][x] = 0;\n      }\n      if (int(done.size()) == h * w && !sync)\
    \ {\n        sync = it;\n      }\n    }\n    test(z.energy == a && z.total ==\
    \ unsigned(tot) && z.first_sync == sync);\n    std::vector<std::string> seats(h,\
    \ std::string(w, '.'));\n    std::set<std::pair<int, int>> filled;\n    for (int\
    \ r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c) {\n        seats[r][c]\
    \ = \".L#\"[g() % 3];\n        if (seats[r][c] == '#') {\n          filled.emplace(r,\
    \ c);\n        }\n      }\n    }\n    auto b = crowding_seat_equilibrium(seats,\
    \ T);\n    int steps = 0;\n    bool stable = false;\n    while (true) {\n    \
    \  auto next = filled;\n      for (int r = 0; r < h; ++r) {\n        for (int\
    \ c = 0; c < w; ++c) {\n          if (seats[r][c] != '.') {\n            int near\
    \ = 0;\n            for (auto [y, x] : filled) {\n              near += std::max(std::abs(r\
    \ - y), std::abs(c - x)) == 1;\n            }\n            if (!near) {\n    \
    \          next.emplace(r, c);\n            } else if (near >= 4) {\n        \
    \      next.erase({r, c});\n            }\n          }\n        }\n      }\n \
    \     if (next == filled) {\n        stable = true;\n        break;\n      }\n\
    \      if (steps == T) {\n        break;\n      }\n      filled.swap(next);\n\
    \      ++steps;\n    }\n    for (int r = 0; r < h; ++r) {\n      for (int c =\
    \ 0; c < w; ++c) {\n        if (seats[r][c] != '.') {\n          seats[r][c] =\
    \ filled.count({r, c}) ? '#' : 'L';\n        }\n      }\n    }\n    test(b.stable\
    \ == stable && b.rounds == steps && b.board == seats &&\n         b.occupied ==\
    \ int(filled.size()));\n  }\n  for (int h = 1; h <= 2; ++h) {\n    for (int w\
    \ = 1; w <= 3; ++w) {\n      int states = 1;\n      for (int i = 0; i < h * w;\
    \ ++i) {\n        states *= 3;\n      }\n      for (int s = 0; s < states; ++s)\
    \ {\n        std::vector<std::string> a(h, std::string(w, '.'));\n        std::set<int>\
    \ east, south;\n        int m = s;\n        for (int i = 0; i < h * w; ++i) {\n\
    \          a[i / w][i % w] = \".>v\"[m % 3];\n          if (m % 3 == 1) {\n  \
    \          east.insert(i);\n          } else if (m % 3 == 2) {\n            south.insert(i);\n\
    \          }\n          m /= 3;\n        }\n        int lim = s % 9;\n       \
    \ auto z = two_phase_torus_traffic(a, lim);\n        std::optional<int> fixed;\n\
    \        for (int t = 1; t <= lim; ++t) {\n          bool moved = false;\n   \
    \       for (int d = 0; d < 2; ++d) {\n            auto &own = d ? south : east;\n\
    \            std::set<int> next;\n            for (int x : own) {\n          \
    \    int y = d ? (x / w + 1) % h * w + x % w : x / w * w + (x % w + 1) % w;\n\
    \              bool go = !east.count(y) && !south.count(y);\n              next.insert(go\
    \ ? y : x);\n              moved |= go;\n            }\n            own.swap(next);\n\
    \          }\n          if (!moved) {\n            fixed = t;\n            break;\n\
    \          }\n        }\n        for (int i = 0; i < h * w; ++i) {\n         \
    \ a[i / w][i % w] = east.count(i) ? '>' : south.count(i) ? 'v' : '.';\n      \
    \  }\n        test(z.board == a && z.stationary_tick == fixed);\n      }\n   \
    \ }\n  }\n  std::cout << checks << \" independent grid checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/IrregularKeypadStroke.hpp
  - daily/algorithm/PixelPanelCommands.hpp
  - daily/algorithm/TurningTubeLetterTrace.hpp
  - daily/algorithm/DihedralPatchEnlargement.hpp
  - daily/algorithm/FiniteManhattanTerritories.hpp
  - daily/algorithm/ReadingOrderRailCollision.hpp
  - daily/algorithm/AsteroidSightStations.hpp
  - daily/algorithm/CascadingFlashRaster.hpp
  - daily/algorithm/CrowdingSeatEquilibrium.hpp
  - daily/algorithm/TwoPhaseTorusTraffic.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_35.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_35.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_35.cpp
- /library/tests/sequence_grid2_35.cpp.html
title: tests/sequence_grid2_35.cpp
---
