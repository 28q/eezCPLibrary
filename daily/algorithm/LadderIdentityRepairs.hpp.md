---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_07.cpp
    title: tests/sequence_grid2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_07_samples.cpp
    title: tests/sequence_grid2_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LadderIdentityRepairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LadderIdentityRepairs.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LadderIdentityRepairs.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LadderIdentityRepairs.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LadderIdentityRepairs.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::vector<Cell>> ladder_identity_repairs(Bits g, int\
    \ limit = 3) {\n  auto [h, w] = detail::bits(g);\n  if (h == 0 || w == 0 || limit\
    \ < 0 || limit > 3) {\n    throw std::invalid_argument(\"ladder\");\n  }\n  for\
    \ (auto &row : g) {\n    for (int j = 1; j < w; ++j) {\n      if (row[j] == '1'\
    \ && row[j - 1] == '1') {\n        throw std::invalid_argument(\"touching rungs\"\
    );\n      }\n    }\n  }\n  auto identity = [&]() {\n    std::vector<int> label(w\
    \ + 1);\n    for (int j = 0; j <= w; ++j) {\n      label[j] = j;\n    }\n    for\
    \ (auto &row : g) {\n      for (int j = 0; j < w; ++j) {\n        if (row[j] ==\
    \ '1') {\n          std::swap(label[j], label[j + 1]);\n        }\n      }\n \
    \   }\n    for (int j = 0; j <= w; ++j) {\n      if (label[j] != j) {\n      \
    \  return false;\n      }\n    }\n    return true;\n  };\n  std::vector<Cell>\
    \ path;\n  auto dfs = [&](auto &&self, int from, int left) -> bool {\n    if (!left)\
    \ {\n      return identity();\n    }\n    for (int v = from; v <= h * w - left;\
    \ ++v) {\n      int r = v / w, c = v % w;\n      if (g[r][c] == '1' || (c && g[r][c\
    \ - 1] == '1') || (c + 1 < w && g[r][c + 1] == '1')) {\n        continue;\n  \
    \    }\n      path.push_back({r, c});\n      g[r][c] = '1';\n      if (self(self,\
    \ v + 1, left - 1)) {\n        return true;\n      }\n      path.pop_back();\n\
    \      g[r][c] = '0';\n    }\n    return false;\n  };\n  for (int count = 0; count\
    \ <= limit; ++count) {\n    if (dfs(dfs, 0, count)) {\n      return path;\n  \
    \  }\n  }\n  return std::nullopt;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LadderIdentityRepairs.hpp
  requiredBy:
  - tests/sequence_grid2_07_samples.cpp
  - tests/sequence_grid2_07.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LadderIdentityRepairs.hpp
layout: document
title: "\u96A3\u63A5\u4EA4\u63DB\u3092\u9AD8\u30053\u500B\u8FFD\u52A0\u3057\u3066\u9806\
  \u5217\u3092\u6052\u7B49\u306B\u3059\u308B\u69CB\u6210"
---

複数の縦線と段ごとの横棒の配置に対し、横棒を高々3本追加し、すべての縦線が最上段から同じ番号の最下段へ着くようにする。可能なら最少の追加と位置を求める。

## API

`ladder_identity_repairs(g,limit=3)`。幅 $W$ の0/1盤は $W+1$ 本の縦線の間を表す。同段で隣接する横棒は不可。limitは0〜3。入力が元々恒等なら空の列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LadderIdentityRepairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=ladder_identity_repairs({"10","00"});
    assert(a&&a->size()==1&&(a->front()==Cell{1,0}));
}
~~~
{% endraw %}

## 正当性

追加本数を小さい順に固定し、位置番号が増える順の組のみ調べる。重なり・横隣接は除外できる。完成したあみだを実際に通り抜け、全始点の終点が一致するか判定するため、最初に見つけたものが最少。

## 計算量・制約

横棒候補 $N=HW$、上限 $K\leq3$。非空盤で最悪時間 $O(N^{K+1})$、領域 $O(N+W)$。
