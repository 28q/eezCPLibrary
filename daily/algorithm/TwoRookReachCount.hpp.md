---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_12.cpp
    title: tests/sequence_grid2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_12_samples.cpp
    title: tests/sequence_grid2_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRookReachCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRookReachCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoRookReachCount.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRookReachCount.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRookReachCount.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t two_rook_reach_count(int h, int w, const std::vector<Cell>\
    \ &blocked) {\n  if (h <= 0 || w <= 0 || h == std::numeric_limits<int>::max()\
    \ ||\n      w == std::numeric_limits<int>::max()) {\n    throw std::invalid_argument(\"\
    size\");\n  }\n  std::vector<int> row(h, w), col(w, h);\n  for (auto p : blocked)\
    \ {\n    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w || (p.r == 0 && p.c ==\
    \ 0)) {\n      throw std::invalid_argument(\"obstacle\");\n    }\n    row[p.r]\
    \ = std::min(row[p.r], p.c);\n    col[p.c] = std::min(col[p.c], p.r);\n  }\n \
    \ std::vector<std::vector<int>> expire(h);\n  std::vector<int> bit(std::size_t(w)\
    \ + 1);\n  auto add = [&](int j, int d) {\n    for (std::size_t i = std::size_t(j)\
    \ + 1; i < bit.size(); i += i & -i) {\n      bit[i] += d;\n    }\n  };\n  auto\
    \ sum = [&](int end) {\n    int v = 0;\n    for (int i = end; i; i -= i & -i)\
    \ {\n      v += bit[i];\n    }\n    return v;\n  };\n  std::int64_t ans = 0;\n\
    \  for (int c = 0; c < row[0]; ++c) {\n    ans += col[c];\n    add(c, 1);\n  \
    \  if (col[c] < h) {\n      expire[col[c]].push_back(c);\n    }\n  }\n  for (int\
    \ r = 0; r < col[0]; ++r) {\n    for (int c : expire[r]) {\n      add(c, -1);\n\
    \    }\n    ans += row[r] - sum(row[r]);\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoRookReachCount.hpp
  requiredBy:
  - tests/sequence_grid2_12.cpp
  - tests/sequence_grid2_12_samples.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoRookReachCount.hpp
layout: document
title: "\u758E\u306A\u969C\u5BB3\u7269\u4ED8\u304D\u5DE8\u5927\u683C\u5B50\u3067\u53F3\
  \u30FB\u4E0B\u65B9\u5411\u76F4\u90322\u56DE\u4EE5\u5185\u306E\u5230\u9054\u30BB\u30EB\
  \u6570"
---

長方形盤の障害セルを座標列で与える。左上から右または下に障害を越えず任意距離を進む手を2回まで使い、到達できる異なるセル数を求める。

## API

`two_rook_reach_count(h,w,blocked)`。左上セルは空であること。障害の重複指定は許容。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoRookReachCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(two_rook_reach_count(2,3,{{0,1}})==4);
}
~~~
{% endraw %}

## 正当性

右→下で到達できる各列の先頭区間と、下→右で届く各行の先頭区間を足して共通部分を引く。行を上から走査し、まだ最初の障害に達していない横始動の列を Fenwick 木に保てば、その行の縦始動区間との重複数を得られる。

## 計算量・制約

障害数 $M$ として時間 $O(M+(H+W)\log(W+1))$、領域 $O(H+W)$。
