---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_21.cpp
    title: tests/sequence_grid2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_21_samples.cpp
    title: tests/sequence_grid2_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PinnedRegularBinaryBoard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PinnedRegularBinaryBoard.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PinnedRegularBinaryBoard.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PinnedRegularBinaryBoard.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PinnedRegularBinaryBoard.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<Cell> pinned_regular_binary_board(int n, int k,\n    \
    \                                                 const std::vector<Cell> &required)\
    \ {\n  if (n <= 0 || k < 0 || k > n || required.size() > std::size_t(k)) {\n \
    \   throw std::invalid_argument(\"counts\");\n  }\n  std::vector<unsigned char>\
    \ chosen(n);\n  std::vector<int> d;\n  for (auto [r, c] : required) {\n    if\
    \ (r < 0 || r >= n || c < 0 || c >= n) {\n      throw std::out_of_range(\"pin\"\
    );\n    }\n    int z = c >= r ? c - r : n - (r - c);\n    if (!chosen[z]) {\n\
    \      chosen[z] = 1;\n      d.push_back(z);\n    }\n  }\n  for (int i = 0; int(d.size())\
    \ < k; ++i) {\n    if (!chosen[i]) {\n      d.push_back(i);\n    }\n  }\n  std::vector<Cell>\
    \ ans;\n  for (int z : d) {\n    for (int r = 0; r < n; ++r) {\n      ans.push_back({r,\
    \ r >= n - z ? r - (n - z) : r + z});\n    }\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PinnedRegularBinaryBoard.hpp
  requiredBy:
  - tests/sequence_grid2_21.cpp
  - tests/sequence_grid2_21_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PinnedRegularBinaryBoard.hpp
layout: document
title: "\u5FC5\u9808\u306E1\u3092\u4FDD\u3061\u5168\u884C\u30FB\u5168\u5217\u306B\u540C\
  \u6570\u306E1\u3092\u7F6E\u304F"
---

一辺 N の二値盤に高々 K 個の指定位置がある。指定位置を全て1に保ち、どの行・どの列の1の数もちょうど K 個になる配置を構成する。

## API

`pinned_regular_binary_board(n,k,required)`。指定の個数は K 以下、$0\le K\le N$。同一位置の重複も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PinnedRegularBinaryBoard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=pinned_regular_binary_board(3,1,{{1,0}}); assert(v.size()==3 && std::find(v.begin(),v.end(),Cell{1,0})!=v.end());
}
~~~
{% endraw %}

## 正当性

差 (列−行) mod N が一定の巡回対角線は各行・各列を一度だけ覆う。指定点の属する対角線を全て採用しても本数は K 以下。別の対角線で K 本まで補えばよい。

## 計算量・制約

時間 $O(N+NK)$、追加空間 $O(N)$、出力 $O(NK)$。
