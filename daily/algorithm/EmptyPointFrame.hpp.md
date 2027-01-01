---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_42.cpp
    title: tests/sequence_grid2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_42_samples.cpp
    title: tests/sequence_grid2_42_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EmptyPointFrame.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EmptyPointFrame.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EmptyPointFrame.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/EmptyPointFrame.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EmptyPointFrame.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct EmptyPointFrame {\n  std::uint64_t area;\n  Cell low, high;\n};\n\
    inline std::optional<EmptyPointFrame> empty_point_frame(const std::vector<Cell>\
    \ &a) {\n  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 3)) {\n\
    \    throw std::length_error(\"points\");\n  }\n  using I = std::int64_t;\n  const\
    \ I none = std::numeric_limits<I>::min();\n  std::vector<std::pair<int, int>>\
    \ p;\n  std::vector<int> ys;\n  for (auto v : a) {\n    p.emplace_back(v.c, v.r);\n\
    \    ys.push_back(v.r);\n  }\n  std::sort(p.begin(), p.end());\n  if (std::adjacent_find(p.begin(),\
    \ p.end()) != p.end()) {\n    throw std::invalid_argument(\"duplicate\");\n  }\n\
    \  std::sort(ys.begin(), ys.end());\n  ys.erase(std::unique(ys.begin(), ys.end()),\
    \ ys.end());\n  int n = ys.size();\n  std::vector<I> d(2 * n, none);\n  auto ix\
    \ = [&](int y) { return int(std::lower_bound(ys.begin(), ys.end(), y) - ys.begin());\
    \ };\n  auto maxx = [&](int l, int r) {\n    I v = none;\n    for (l += n, r +=\
    \ n; l < r; l /= 2, r /= 2) {\n      if (l & 1) {\n        v = std::max(v, d[l++]);\n\
    \      }\n      if (r & 1) {\n        v = std::max(v, d[--r]);\n      }\n    }\n\
    \    return v;\n  };\n  std::optional<EmptyPointFrame> z;\n  for (int i = 0; i\
    \ < int(p.size());) {\n    int j = i;\n    while (j < int(p.size()) && p[j].first\
    \ == p[i].first) {\n      ++j;\n    }\n    for (int k = i + 1; k < j; ++k) {\n\
    \      int l = ix(p[k - 1].second), r = ix(p[k].second);\n      I x = d[l + n];\n\
    \      if (x != none && x == d[r + n] && maxx(l + 1, r) < x) {\n        auto area\
    \ = std::uint64_t(p[i].first - x) * std::uint64_t(I(ys[r]) - ys[l]);\n       \
    \ if (!z || z->area < area) {\n          z = EmptyPointFrame{area, {ys[l], int(x)},\
    \ {ys[r], p[i].first}};\n        }\n      }\n    }\n    for (int k = i; k < j;\
    \ ++k) {\n      int u = ix(p[k].second) + n;\n      d[u] = p[i].first;\n     \
    \ while (u > 1) {\n        u /= 2;\n        d[u] = std::max(d[2 * u], d[2 * u\
    \ + 1]);\n      }\n    }\n    i = j;\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EmptyPointFrame.hpp
  requiredBy:
  - tests/sequence_grid2_42.cpp
  - tests/sequence_grid2_42_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EmptyPointFrame.hpp
layout: document
title: "\u56DB\u9685\u4EE5\u5916\u306B\u70B9\u3092\u542B\u307E\u306A\u3044\u6700\u5927\
  \u306E\u8EF8\u5E73\u884C\u9577\u65B9\u5F62\u3092\u6C42\u3081\u308B"
---

相異なる格子点列から四隅を選ぶ。閉長方形の辺上と内部にこの四点以外が一つもないものの最大面積を求める。

## API

`empty_point_frame(points)`。Cellの列がx、行がy。重複入力は拒否。面積は符号なし64bit。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EmptyPointFrame.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<Cell>a{{1,2},{4,2},{1,5},{4,5}};auto z=empty_point_frame(a);assert(z&&z->area==9);
}
~~~
{% endraw %}

## 正当性

xの昇順に走査する。右辺の上下端は同じx上の隣接二点でなければならない。両端yの直前のxが同じ、かつ間のyにおける最後のxがそれより小さい場合に限り、前の列を左辺とする空長方形になる。同一列の記録は候補を全て調べた後で更新する。

## 計算量・制約

時間 $O(N\log N)$、空間 $O(N)$。
