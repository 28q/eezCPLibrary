---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_05.cpp
    title: tests/sequence_grid2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_05_samples.cpp
    title: tests/sequence_grid2_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForcedOpeningTimesWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForcedOpeningTimesWalk.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ForcedOpeningTimesWalk.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ForcedOpeningTimesWalk.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForcedOpeningTimesWalk.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <functional>\n\
    namespace eez::daily::board {\ninline std::optional<std::int64_t> forced_opening_times_walk(const\
    \ Matrix &a) {\n  auto [h, w] = detail::shape(a);\n  if (!h || !w || a[0][0])\
    \ {\n    throw std::invalid_argument(\"start time\");\n  }\n  for (auto &row :\
    \ a) {\n    for (auto t : row) {\n      if (t < 0) {\n        throw std::invalid_argument(\"\
    negative time\");\n      }\n    }\n  }\n  if (h * w == 1) {\n    return 0;\n \
    \ }\n  if ((h == 1 || a[1][0] > 1) && (w == 1 || a[0][1] > 1)) {\n    return std::nullopt;\n\
    \  }\n  using P = std::pair<std::int64_t, int>;\n  std::priority_queue<P, std::vector<P>,\
    \ std::greater<P>> q;\n  std::vector<std::int64_t> earliest(h * w, std::numeric_limits<std::int64_t>::max());\n\
    \  q.push({0, 0});\n  earliest[0] = 0;\n  while (!q.empty()) {\n    auto [t, u]\
    \ = q.top();\n    q.pop();\n    if (t != earliest[u]) {\n      continue;\n   \
    \ }\n    if (u == h * w - 1) {\n      return t;\n    }\n    for (int d = 0; d\
    \ < 4; ++d) {\n      int r = u / w + detail::dr[d], c = u % w + detail::dc[d];\n\
    \      if (r < 0 || r >= h || c < 0 || c >= w) {\n        continue;\n      }\n\
    \      auto arrival = std::max<std::int64_t>(t + 1, a[r][c]);\n      arrival +=\
    \ (arrival - t - 1) % 2;\n      int v = r * w + c;\n      if (arrival < earliest[v])\
    \ {\n        earliest[v] = arrival;\n        q.push({arrival, v});\n      }\n\
    \    }\n  }\n  return std::nullopt;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ForcedOpeningTimesWalk.hpp
  requiredBy:
  - tests/sequence_grid2_05_samples.cpp
  - tests/sequence_grid2_05.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForcedOpeningTimesWalk.hpp
layout: document
title: "\u30BB\u30EB\u306E\u901A\u904E\u53EF\u5426\u958B\u59CB\u6642\u523B\u4ED8\u304D\
  \u683C\u5B50\u306E\u5F85\u6A5F\u4E0D\u53EF\u6700\u77ED\u8DEF"
---

各セルに初めて進入可能な時刻がある盤面で、左上から毎秒必ず四近傍の一つへ移る。元のセルで待機できないとき、右下へ着く最少時刻を求める。

## API

`forced_opening_times_walk(a)`。解禁時刻は非負、左上は0。1セル盤は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ForcedOpeningTimesWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(forced_opening_times_walk({{0,1,10}})==10);
    assert(!forced_opening_times_walk({{0,2}}));
}
~~~
{% endraw %}

## 正当性

最初の一歩が可能なら、入ってきた辺を往復して2秒ずつ待てる。格子は二部グラフなので特定セルへの到着時刻の偶奇は固定される。各辺で解禁時刻以上かつ正しい偶奇の最小時刻に緩和すればよい。

## 計算量・制約

$N=HW$ として時間 $O(N\log N)$、領域 $O(N)$。時刻は64ビット。
