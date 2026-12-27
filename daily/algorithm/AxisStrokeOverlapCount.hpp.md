---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_36.cpp
    title: tests/sequence_grid2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_36_samples.cpp
    title: tests/sequence_grid2_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AxisStrokeOverlapCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AxisStrokeOverlapCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AxisStrokeOverlapCount.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AxisStrokeOverlapCount.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AxisStrokeOverlapCount.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::int64_t axis_stroke_overlap_count(const\
    \ std::vector<std::array<int, 4>> &segments) {\n  using I = std::int64_t;\n  if\
    \ (segments.size() > 200000) {\n    throw std::length_error(\"stroke count\");\n\
    \  }\n  using Span = std::array<I, 3>;\n  std::array<std::map<int, std::vector<std::pair<I,\
    \ int>>>, 2> events;\n  for (auto [x, y, X, Y] : segments) {\n    if (x != X &&\
    \ y != Y) {\n      throw std::invalid_argument(\"diagonal stroke\");\n    }\n\
    \    int d = (y != Y);\n    int line = d ? x : y;\n    I a = d ? y : x, b = d\
    \ ? Y : X;\n    if (a > b) {\n      std::swap(a, b);\n    }\n    auto &v = events[d][line];\n\
    \    v.emplace_back(a, 1);\n    v.emplace_back(b + 1, -1);\n  }\n  std::array<std::array<std::vector<Span>,\
    \ 2>, 2> groups;\n  I total = 0;\n  for (int d = 0; d < 2; ++d) {\n    for (auto\
    \ &[line, ev] : events[d]) {\n      std::sort(ev.begin(), ev.end());\n      int\
    \ cov = 0;\n      I last = ev[0].first;\n      for (std::size_t i = 0; i < ev.size();)\
    \ {\n        I x = ev[i].first;\n        if (cov && last < x) {\n          groups[d][cov\
    \ >= 2].push_back({line, last, x - 1});\n          if (cov >= 2) {\n         \
    \   total += x - last;\n          }\n        }\n        while (i < ev.size() &&\
    \ ev[i].first == x) {\n          cov += ev[i++].second;\n        }\n        last\
    \ = x;\n      }\n    }\n  }\n  auto crossings = [](const std::vector<Span> &hs,\
    \ const std::vector<Span> &vs) {\n    std::vector<I> ys;\n    std::vector<std::array<I,\
    \ 4>> jobs;\n    for (auto [y, l, r] : hs) {\n      ys.push_back(y);\n      jobs.push_back({l,\
    \ 0, y, 1});\n      jobs.push_back({r + 1, 0, y, -1});\n    }\n    for (auto [x,\
    \ l, r] : vs) {\n      jobs.push_back({x, 1, l, r});\n    }\n    std::sort(ys.begin(),\
    \ ys.end());\n    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());\n   \
    \ std::sort(jobs.begin(), jobs.end());\n    std::vector<int> bit(ys.size() + 1);\n\
    \    auto prefix = [&](int i) {\n      int s = 0;\n      for (; i; i -= i & -i)\
    \ {\n        s += bit[i];\n      }\n      return s;\n    };\n    I ans = 0;\n\
    \    for (auto [x, t, l, r] : jobs) {\n      (void)x;\n      int a = std::lower_bound(ys.begin(),\
    \ ys.end(), l) - ys.begin();\n      if (!t) {\n        for (int i = a + 1; i <\
    \ int(bit.size()); i += i & -i) {\n          bit[i] += int(r);\n        }\n  \
    \    } else {\n        int b = std::upper_bound(ys.begin(), ys.end(), r) - ys.begin();\n\
    \        ans += prefix(b) - prefix(a);\n      }\n    }\n    return ans;\n  };\n\
    \  return total - crossings(groups[0][1], groups[1][1]) + crossings(groups[0][0],\
    \ groups[1][0]);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AxisStrokeOverlapCount.hpp
  requiredBy:
  - tests/sequence_grid2_36_samples.cpp
  - tests/sequence_grid2_36.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AxisStrokeOverlapCount.hpp
layout: document
title: "\u6C34\u5E73\u30FB\u5782\u76F4\u7DDA\u5206\u306E\u3046\u30612\u672C\u4EE5\u4E0A\
  \u3067\u8986\u308F\u308C\u308B\u683C\u5B50\u70B9\u3092\u91CD\u8907\u306A\u304F\u6570\
  \u3048\u308B"
---

整数端点を持つ閉じた水平・垂直線分の多重集合を与える。同一直線上での重なりや交差点を含め、全線分のうち2本以上に属する異なる格子点の個数を求める。

## API

`axis_stroke_overlap_count(segments)`。各要素は{x1,y1,x2,y2}。斜線は対象外。最大20万本。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AxisStrokeOverlapCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto n=axis_stroke_overlap_count({{0,0,4,0},{2,0,6,0},{3,-2,3,2}}); assert(n==3);
}
~~~
{% endraw %}

## 正当性

各水平線・垂直線の上で被覆が1回と2回以上の区間を掃き出す。2回以上の水平・垂直区間の点数を足し、それら相互の交差を引く。まだ数えていない点は水平1回・垂直1回の交差に限られるのでこれを加える。交差は閉区間の直交走査で数える。

## 計算量・制約

線分数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。長い線分の格子点を展開しない。
