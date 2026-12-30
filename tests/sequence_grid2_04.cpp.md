---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CopyingBoardDie.hpp
    title: "\u7ACB\u65B9\u4F53\u306E\u9762\u306E\u56DE\u8EE2\u3068\u30BB\u30EB\u30FB\
      \u5E95\u9762\u306E\u5024\u4EA4\u63DB\u306E\u30B7\u30DF\u30E5\u30EC\u30FC\u30B7\
      \u30E7\u30F3"
  - icon: ':warning:'
    path: daily/algorithm/FiniteLifeGeneration.hpp
    title: "\u4E8C\u5024\u683C\u5B50\u306E\u516B\u8FD1\u508D\u500B\u6570\u306B\u4F9D\
      \u5B58\u3059\u308B\u540C\u6642\u66F4\u65B0\uFF08\u30E9\u30A4\u30D5\u30B2\u30FC\
      \u30E0\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/FrequencySortedBoardSteps.hpp
    title: "\u884C\u30FB\u5217\u306E\u983B\u5EA6\u9806\u30DA\u30A2\u7F6E\u63DB\u306E\
      \u6307\u5B9A\u30BB\u30EB\u5230\u9054\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/GrowingAppleSnake.hpp
    title: "\u6210\u9577\u4ED8\u304D\u81EA\u5DF1\u56DE\u907F\u683C\u5B50\u7D4C\u8DEF\
      \u306E\u6700\u521D\u306E\u885D\u7A81\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/LeftTurningFloorCleaner.hpp
    title: "\u672A\u8A2A\u554F\u96A3\u63A5\u30BB\u30EB\u3078\u306E\u512A\u5148\u65CB\
      \u56DE\u30FB\u5F8C\u9000\u306B\u3088\u308B\u683C\u5B50\u79FB\u52D5\u306E\u505C\
      \u6B62\u72B6\u614B"
  - icon: ':warning:'
    path: daily/algorithm/LegalHexPosition.hpp
    title: "\u52DD\u5229\u3067\u7D42\u5C40\u3059\u308B\u516D\u89D2\u683C\u5B50\u306E\
      \u77F3\u914D\u7F6E\u304C\u5408\u6CD5\u304B\u3092\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/OpposedChuteBallExits.hpp
    title: "\u5404\u884C\u306E\u96A3\u63A5\u65B9\u5411\u4E00\u81F4\u3067\u5B9A\u307E\
      \u308B\u5217\u9077\u79FB\u306E\u6700\u7D42\u5230\u9054\u5217"
  - icon: ':warning:'
    path: daily/algorithm/RotateSettlingBox.hpp
    title: "\u884C\u5217\u306E 90 \u5EA6\u56DE\u8EE2\u3068\u969C\u5BB3\u7269\u4ED8\
      \u304D\u5217\u5727\u7E2E"
  - icon: ':warning:'
    path: daily/algorithm/RunwayRampLines.hpp
    title: "\u96A3\u63A5\u5DEE \xB11 \u306E\u6BB5\u5DEE\u3054\u3068\u306B\u9577\u3055\
      \ L \u306E\u5E73\u5766\u533A\u9593\u3092\u5272\u308A\u5F53\u3066\u308B\u884C\
      \u30FB\u5217"
  - icon: ':warning:'
    path: daily/algorithm/SlashFenceRegions.hpp
    title: "\u5347\u76EE\u306B\u5F15\u3044\u305F\u659C\u7DDA\u3067\u4ED5\u5207\u3089\
      \u308C\u308B\u9818\u57DF\u3092\u6570\u3048\u308B"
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
    \ daily/algorithm/FiniteLifeGeneration.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/algorithm/FiniteLifeGeneration.hpp\"\n#include \"../daily/algorithm/RotateSettlingBox.hpp\"\
    \n#include \"../daily/algorithm/CopyingBoardDie.hpp\"\n#include \"../daily/algorithm/LeftTurningFloorCleaner.hpp\"\
    \n#include \"../daily/algorithm/RunwayRampLines.hpp\"\n#include \"../daily/algorithm/GrowingAppleSnake.hpp\"\
    \n#include \"../daily/algorithm/FrequencySortedBoardSteps.hpp\"\n#include \"../daily/algorithm/OpposedChuteBallExits.hpp\"\
    \n#include \"../daily/algorithm/SlashFenceRegions.hpp\"\n#include \"../daily/algorithm/LegalHexPosition.hpp\"\
    \n#include <array>\n#include <iostream>\n#include <random>\n#include <set>\nusing\
    \ namespace eez::daily::board;\nnamespace {\nint checks = 0;\nvoid ck(bool ok)\
    \ {\n  ++checks;\n  if (!ok) {\n    std::cerr << \"failed at check \" << checks\
    \ << '\\n';\n    std::abort();\n  }\n}\nconstexpr std::array<int, 4> dy = {-1,\
    \ 0, 1, 0}, dx = {0, 1, 0, -1};\nbool ramp(const std::vector<int32_t> &a, int\
    \ l) {\n  int n = static_cast<int>(a.size());\n  std::vector<bool> used(n);\n\
    \  for (int i = 1; i < n; ++i) {\n    if (a[i - 1] != a[i]) {\n      std::int64_t\
    \ d = std::int64_t(a[i]) - a[i - 1];\n      if (d != 1 && d != -1) {\n       \
    \ return false;\n      }\n      for (int k = 0; k < l; ++k) {\n        int j =\
    \ d > 0 ? i - 1 - k : i + k;\n        if (j < 0 || j >= n || a[j] != std::min(a[i],\
    \ a[i - 1]) || used[j]) {\n          return false;\n        }\n        used[j]\
    \ = true;\n      }\n    }\n  }\n  return true;\n}\nMatrix transpose(const Matrix\
    \ &a) {\n  if (a.empty() || a[0].empty()) {\n    return {};\n  }\n  Matrix b(a[0].size(),\
    \ std::vector<std::int32_t>(a.size()));\n  for (std::size_t i = 0; i < a.size();\
    \ ++i) {\n    for (std::size_t j = 0; j < a[0].size(); ++j) {\n      b[j][i] =\
    \ a[i][j];\n    }\n  }\n  return b;\n}\nMatrix freq(Matrix in) {\n  if (in.empty()\
    \ || in[0].empty()) {\n    return {};\n  }\n  bool rotate = in.size() < in[0].size();\n\
    \  if (rotate) {\n    in = transpose(in);\n  }\n  Matrix out;\n  std::size_t w\
    \ = 0;\n  for (auto &row : in) {\n    std::set<std::int32_t> remain(row.begin(),\
    \ row.end());\n    remain.erase(0);\n    std::vector<std::int32_t> s;\n    while\
    \ (!remain.empty() && s.size() < 100) {\n      auto pick = remain.begin();\n \
    \     for (auto it = remain.begin(); it != remain.end(); ++it) {\n        if (std::count(row.begin(),\
    \ row.end(), *it) < std::count(row.begin(), row.end(), *pick)) {\n          pick\
    \ = it;\n        }\n      }\n      s.push_back(*pick);\n      s.push_back(static_cast<std::int32_t>(std::count(row.begin(),\
    \ row.end(), *pick)));\n      remain.erase(pick);\n    }\n    w = std::max(w,\
    \ s.size());\n    out.push_back(s);\n  }\n  for (auto &row : out) {\n    row.resize(w,\
    \ 0);\n  }\n  if (w == 0) {\n    return {};\n  }\n  return rotate ? transpose(out)\
    \ : out;\n}\nint raster(const Bits &a) {\n  int h = static_cast<int>(a.size()),\
    \ w = static_cast<int>(a[0].size());\n  Bits b(3 * h, std::string(3 * w, '.'));\n\
    \  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if\
    \ (a[r][c] != ' ') {\n        for (int k = 0; k < 3; ++k) {\n          b[3 * r\
    \ + k][3 * c + (a[r][c] == '/' ? 2 - k : k)] = '#';\n        }\n      }\n    }\n\
    \  }\n  int count = 0;\n  for (int r = 0; r < 3 * h; ++r) {\n    for (int c =\
    \ 0; c < 3 * w; ++c) {\n      if (b[r][c] == '.') {\n        ++count;\n      \
    \  std::vector<Cell> stack = {{r, c}};\n        b[r][c] = '#';\n        while\
    \ (!stack.empty()) {\n          auto p = stack.back();\n          stack.pop_back();\n\
    \          for (int d = 0; d < 4; ++d) {\n            int i = p.r + dy[d], j =\
    \ p.c + dx[d];\n            if (i >= 0 && i < 3 * h && j >= 0 && j < 3 * w &&\
    \ b[i][j] == '.') {\n              b[i][j] = '#';\n              stack.push_back({i,\
    \ j});\n            }\n          }\n        }\n      }\n    }\n  }\n  return count;\n\
    }\n// Forward play over the entire game tree. Stop as soon as a side connects.\n\
    void hex_history(int n) {\n  int cells = n * n, total = 1;\n  for (int i = 0;\
    \ i < cells; ++i) {\n    total *= 3;\n  }\n  std::vector<HexPosition> legal(total,\
    \ HexPosition::invalid);\n  auto encode = [&](const Bits &g) {\n    int x = 0;\n\
    \    for (auto &row : g) {\n      for (char s : row) {\n        x = 3 * x + (s\
    \ == 'X' ? 1 : s == 'O' ? 2 : 0);\n      }\n    }\n    return x;\n  };\n  auto\
    \ edge = [&](int i, int j) {\n    int r = i / n - j / n, c = i % n - j % n;\n\
    \    return std::max({std::abs(r), std::abs(c), std::abs(r + c)}) == 1;\n  };\n\
    \  Bits g(n, std::string(n, '.'));\n  auto visit = [&](auto &&self, char to_move)\
    \ -> void {\n    int id = encode(g);\n    if (legal[id] != HexPosition::invalid)\
    \ {\n      return;\n    }\n    char side = to_move == 'X' ? 'O' : 'X';\n    int\
    \ mask = 0;\n    for (int i = 0; i < cells; ++i) {\n      if (g[i / n][i % n]\
    \ == side && (side == 'X' ? i / n == 0 : i % n == 0)) {\n        mask |= 1 <<\
    \ i;\n      }\n    }\n    for (int t = 0; t < cells; ++t) {\n      for (int i\
    \ = 0; i < cells; ++i) {\n        if (mask >> i & 1) {\n          for (int j =\
    \ 0; j < cells; ++j) {\n            if (g[j / n][j % n] == side && edge(i, j))\
    \ {\n              mask |= 1 << j;\n            }\n          }\n        }\n  \
    \    }\n    }\n    for (int j = 0; j < cells; ++j) {\n      if ((mask >> j & 1)\
    \ && (side == 'X' ? j / n == n - 1 : j % n == n - 1)) {\n        legal[id] = side\
    \ == 'X' ? HexPosition::x_wins : HexPosition::o_wins;\n        return;\n     \
    \ }\n    }\n    legal[id] = HexPosition::ongoing;\n    for (int j = 0; j < cells;\
    \ ++j) {\n      if (g[j / n][j % n] == '.') {\n        g[j / n][j % n] = to_move;\n\
    \        self(self, side);\n        g[j / n][j % n] = '.';\n      }\n    }\n \
    \ };\n  visit(visit, 'X');\n  for (int id = 0; id < total; ++id) {\n    int x\
    \ = id;\n    for (int j = cells - 1; j >= 0; --j) {\n      g[j / n][j % n] = \"\
    .XO\"[x % 3];\n      x /= 3;\n    }\n    ck(legal_hex_position(g) == legal[id]);\n\
    \  }\n}\nvoid test() {\n  std::mt19937 rng(284062);\n  auto ri = [&](int x) {\
    \ return static_cast<int>(rng() % x); };\n  for (int rep = 0; rep < 1600; ++rep)\
    \ {\n    int h = 1 + ri(4), w = 1 + ri(4);\n    auto inside = [&](int i, int j)\
    \ { return i >= 0 && i < h && j >= 0 && j < w; };\n    Bits g(h, std::string(w,\
    \ '0')), box = g, sl = g, floor = g, apples = g;\n    Matrix heights(h, std::vector<std::int32_t>(w)),\
    \ slopes = heights;\n    for (int i = 0; i < h; ++i) {\n      for (int j = 0;\
    \ j < w; ++j) {\n        g[i][j] = \"01\"[ri(2)];\n        box[i][j] = \".*#\"\
    [ri(3)];\n        sl[i][j] = \" /\\\\\"[ri(3)];\n        floor[i][j] = ri(3) ?\
    \ '.' : '#';\n        apples[i][j] = ri(3) ? '.' : 'a';\n        heights[i][j]\
    \ = ri(4);\n        slopes[i][j] = ri(2) ? 1 : -1;\n      }\n    }\n    Bits life\
    \ = g;\n    for (int i = 0; i < h; ++i) {\n      for (int j = 0; j < w; ++j) {\n\
    \        int count = 0;\n        for (int r = 0; r < h; ++r) {\n          for\
    \ (int c = 0; c < w; ++c) {\n            if ((r != i || c != j) && std::max(std::abs(r\
    \ - i), std::abs(c - j)) == 1 &&\n                g[r][c] == '1') {\n        \
    \      ++count;\n            }\n          }\n        }\n        life[i][j] = count\
    \ == 3 || (count == 2 && g[i][j] == '1') ? '1' : '0';\n      }\n    }\n    ck(finite_life_generation(g)\
    \ == life);\n    Bits fall(w, std::string(h, '.'));\n    for (int i = 0; i < h;\
    \ ++i) {\n      for (int j = 0; j < w; ++j) {\n        fall[j][h - 1 - i] = box[i][j];\n\
    \      }\n    }\n    for (int t = 0; t < w; ++t) {\n      for (int i = w - 1;\
    \ i > 0; --i) {\n        for (int j = 0; j < h; ++j) {\n          if (fall[i][j]\
    \ == '.' && fall[i - 1][j] == '#') {\n            std::swap(fall[i][j], fall[i\
    \ - 1][j]);\n          }\n        }\n      }\n    }\n    ck(rotate_settling_box(box)\
    \ == fall);\n    ck(slash_fence_regions(sl) == raster(sl));\n    int l = 1 + ri(5);\n\
    \    auto ramp_answer = runway_ramp_lines(heights, l);\n    std::pair<std::vector<int>,\
    \ std::vector<int>> refs;\n    for (int i = 0; i < h; ++i) {\n      if (ramp(heights[i],\
    \ l)) {\n        refs.first.push_back(i);\n      }\n    }\n    auto tr = transpose(heights);\n\
    \    for (int j = 0; j < w; ++j) {\n      if (ramp(tr[j], l)) {\n        refs.second.push_back(j);\n\
    \      }\n    }\n    ck(ramp_answer == refs);\n    auto exits = opposed_chute_ball_exits(slopes);\n\
    \    for (int start = 0; start < w; ++start) {\n      int c = start;\n      for\
    \ (int r = 0; r < h; ++r) {\n        int d = slopes[r][c];\n        c += d;\n\
    \        if (c < 0 || c >= w || slopes[r][c] != d) {\n          c = -1;\n    \
    \      break;\n        }\n      }\n      ck(exits[start] == c);\n    }\n    Cell\
    \ start{ri(h), ri(w)};\n    floor[start.r][start.c] = '.';\n    int d = ri(4);\n\
    \    auto cleaned = left_turning_floor_cleaner(floor, start, d);\n    auto p =\
    \ start;\n    int count = 0, turns = 0;\n    for (;;) {\n      if (floor[p.r][p.c]\
    \ == '.') {\n        floor[p.r][p.c] = 'o';\n        ++count;\n      }\n     \
    \ if (turns < 4) {\n        d = (d + 3) % 4;\n        int i = p.r + dy[d], j =\
    \ p.c + dx[d];\n        ++turns;\n        if (inside(i, j) && floor[i][j] == '.')\
    \ {\n          p = {i, j};\n          turns = 0;\n        }\n      } else {\n\
    \        int i = p.r - dy[d], j = p.c - dx[d];\n        if (!inside(i, j) || floor[i][j]\
    \ == '#') {\n          break;\n        }\n        p = {i, j};\n        turns =\
    \ 0;\n      }\n    }\n    ck(cleaned.board == floor && cleaned.cleaned == count\
    \ && cleaned.position == p &&\n       cleaned.direction == d);\n    std::array<std::int32_t,\
    \ 6> init = {10, 11, 12, 13, 14, 15};\n    std::string commands;\n    for (int\
    \ i = 0; i < 20; ++i) {\n      commands += \"URDL\"[ri(4)];\n    }\n    auto die\
    \ = copying_board_die(heights, start, commands, init);\n    Matrix board = heights;\n\
    \    p = start;\n    std::array<std::array<int, 3>, 6> normal = {\n        {{0,\
    \ 0, 1}, {0, 0, -1}, {0, -1, 0}, {0, 1, 0}, {-1, 0, 0}, {1, 0, 0}}};\n    const\
    \ auto slots = normal;\n    std::vector<std::int32_t> top;\n    for (char ch :\
    \ commands) {\n      int dir = static_cast<int>(std::string(\"URDL\").find(ch));\n\
    \      int i = p.r + dy[dir], j = p.c + dx[dir];\n      if (!inside(i, j)) {\n\
    \        continue;\n      }\n      p = {i, j};\n      for (auto &xyz : normal)\
    \ {\n        auto [x, y, z] = xyz;\n        switch (ch) {\n        case 'R':\n\
    \          xyz = {z, y, -x};\n          break;\n        case 'L':\n          xyz\
    \ = {-z, y, x};\n          break;\n        case 'U':\n          xyz = {x, -z,\
    \ y};\n          break;\n        default:\n          xyz = {x, z, -y};\n     \
    \   }\n      }\n      for (int v = 0; v < 6; ++v) {\n        if (normal[v][2]\
    \ == 1) {\n          top.push_back(init[v]);\n        }\n        if (normal[v][2]\
    \ == -1) {\n          if (board[i][j]) {\n            init[v] = board[i][j];\n\
    \            board[i][j] = 0;\n          } else {\n            board[i][j] = init[v];\n\
    \          }\n        }\n      }\n    }\n    ck(die.tops == top && die.position\
    \ == p && die.board == board);\n    for (int v = 0; v < 6; ++v) {\n      int q\
    \ = static_cast<int>(std::find(slots.begin(), slots.end(), normal[v]) - slots.begin());\n\
    \      ck(die.faces[q] == init[v]);\n    }\n    apples[0][0] = '.';\n    std::vector<std::pair<std::int64_t,\
    \ char>> plan;\n    for (int t = 1; t < 16; ++t) {\n      if (ri(2)) {\n     \
    \   plan.push_back({t, ri(2) ? 'L' : 'R'});\n      }\n    }\n    auto crash =\
    \ growing_apple_snake(apples, plan);\n    std::vector<Cell> body = {{0, 0}};\n\
    \    int tick = 1, dir = 1;\n    for (;; ++tick) {\n      auto q = body.front();\n\
    \      q.r += dy[dir];\n      q.c += dx[dir];\n      if (!inside(q.r, q.c) ||\
    \ std::find(body.begin(), body.end(), q) != body.end()) {\n        break;\n  \
    \    }\n      if (apples[q.r][q.c] == '.') {\n        body.pop_back();\n     \
    \ } else {\n        apples[q.r][q.c] = '.';\n      }\n      body.insert(body.begin(),\
    \ q);\n      for (auto [t, turn] : plan) {\n        if (t == tick) {\n       \
    \   dir = (dir + (turn == 'R' ? 1 : 3)) % 4;\n        }\n      }\n    }\n    ck(crash\
    \ == tick);\n    Cell goal{ri(5), ri(5)};\n    int wanted = ri(6), bound = ri(5);\n\
    \    std::optional<int> answer;\n    auto cur = heights;\n    for (int t = 0;\
    \ t <= bound; ++t) {\n      if (goal.r < static_cast<int>(cur.size()) && goal.c\
    \ < static_cast<int>(cur[goal.r].size()) &&\n          cur[goal.r][goal.c] ==\
    \ wanted) {\n        answer = t;\n        break;\n      }\n      cur = freq(cur);\n\
    \    }\n    ck(frequency_sorted_board_steps(heights, goal, wanted, bound) == answer);\n\
    \  }\n  for (int n = 1; n <= 3; ++n) {\n    hex_history(n);\n  }\n}\n} // namespace\n\
    int main() {\n  test();\n  std::cout << checks << \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/FiniteLifeGeneration.hpp
  - daily/algorithm/RotateSettlingBox.hpp
  - daily/algorithm/CopyingBoardDie.hpp
  - daily/algorithm/LeftTurningFloorCleaner.hpp
  - daily/algorithm/RunwayRampLines.hpp
  - daily/algorithm/GrowingAppleSnake.hpp
  - daily/algorithm/FrequencySortedBoardSteps.hpp
  - daily/algorithm/OpposedChuteBallExits.hpp
  - daily/algorithm/SlashFenceRegions.hpp
  - daily/algorithm/LegalHexPosition.hpp
  isVerificationFile: false
  path: tests/sequence_grid2_04.cpp
  requiredBy: []
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_grid2_04.cpp
layout: document
redirect_from:
- /library/tests/sequence_grid2_04.cpp
- /library/tests/sequence_grid2_04.cpp.html
title: tests/sequence_grid2_04.cpp
---
