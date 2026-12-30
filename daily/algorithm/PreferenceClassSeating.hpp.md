---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_15.cpp
    title: tests/sequence_grid2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_15_samples.cpp
    title: tests/sequence_grid2_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PreferenceClassSeating.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PreferenceClassSeating.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PreferenceClassSeating.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PreferenceClassSeating.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PreferenceClassSeating.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ClassSeating {\n  Matrix seats;\n  std::int64_t score;\n};\ninline\
    \ ClassSeating preference_class_seating(int n, const std::vector<int> &order,\n\
    \                                             const std::vector<std::vector<int>>\
    \ &liked) {\n  if (n < 1 || std::int64_t(n) * n > std::numeric_limits<int>::max()\
    \ - 1 ||\n      order.size() != static_cast<std::size_t>(n * n) || liked.size()\
    \ != order.size()) {\n    throw std::invalid_argument(\"size\");\n  }\n  int N\
    \ = n * n;\n  std::vector<bool> done(N);\n  for (int a : order) {\n    if (a <\
    \ 0 || a >= N || done[a]) {\n      throw std::invalid_argument(\"order\");\n \
    \   }\n    done[a] = true;\n    auto v = liked[a];\n    if (v.size() > 4) {\n\
    \      throw std::invalid_argument(\"list too long\");\n    }\n    std::sort(v.begin(),\
    \ v.end());\n    if (!v.empty() &&\n        (v.front() < 0 || v.back() >= N ||\
    \ std::adjacent_find(v.begin(), v.end()) != v.end())) {\n      throw std::invalid_argument(\"\
    liked IDs\");\n    }\n  }\n  ClassSeating out{Matrix(n, std::vector<std::int32_t>(n,\
    \ -1)), 0};\n  auto around = [&](int a, int r, int c) {\n    int empty = 0, friends\
    \ = 0;\n    for (int d = 0; d < 4; ++d) {\n      int y = r + detail::dr[d], x\
    \ = c + detail::dc[d];\n      if (y < 0 || y >= n || x < 0 || x >= n) {\n    \
    \    continue;\n      }\n      int u = out.seats[y][x];\n      empty += u < 0;\n\
    \      friends += std::find(liked[a].begin(), liked[a].end(), u) != liked[a].end();\n\
    \    }\n    return std::pair{friends, empty};\n  };\n  for (int a : order) {\n\
    \    std::pair<int, int> best{-1, -1};\n    Cell at{};\n    for (int r = 0; r\
    \ < n; ++r) {\n      for (int c = 0; c < n; ++c) {\n        if (out.seats[r][c]\
    \ >= 0) {\n          continue;\n        }\n        auto s = around(a, r, c);\n\
    \        if (s > best) {\n          best = s;\n          at = {r, c};\n      \
    \  }\n      }\n    }\n    out.seats[at.r][at.c] = a;\n  }\n  constexpr int score[]\
    \ = {0, 1, 10, 100, 1000};\n  for (int r = 0; r < n; ++r) {\n    for (int c =\
    \ 0; c < n; ++c) {\n      out.score += score[around(out.seats[r][c], r, c).first];\n\
    \    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PreferenceClassSeating.hpp
  requiredBy:
  - tests/sequence_grid2_15.cpp
  - tests/sequence_grid2_15_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PreferenceClassSeating.hpp
layout: document
title: "\u96A3\u63A5\u6307\u5B9A\u8981\u7D20\u6570\u30FB\u7A7A\u304D\u8FD1\u508D\u6570\
  \u30FB\u5EA7\u6A19\u9806\u3067\u6C7A\u3081\u308B\u9010\u6B21\u683C\u5B50\u914D\u7F6E"
---

N×Nの教室に生徒を指定順に座らせる。各生徒は(1)上下左右に好きな人が多い、(2)上下左右に空席が多い、(3)行、列が小さい、の優先順で空席を選ぶ。最後の座席と満足度を求める。

## API

`preference_class_seating(n,order,liked)`。IDは0..N²−1の順列。好きなIDは各0..4個で重複なし。最終的に好きな隣人数が0,1,2,3,4なら点数は0,1,10,100,1000。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PreferenceClassSeating.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=preference_class_seating(1,{0},{{}});
    assert(p.score==0 && p.seats[0][0]==0);
}
~~~
{% endraw %}

## 正当性

配置時の盤のみを読み、着席済みの好きな人の個数と、その時点の空き近傍数を比較する。行優先走査で同点を更新しなければ座標タイブレークも一致する。点数は全員配置後に改めて数える。

## 計算量・制約

$S=N^2$ として時間 $O(S^2)$、領域 $O(S)$。
