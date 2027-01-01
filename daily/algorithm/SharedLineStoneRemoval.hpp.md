---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_32.cpp
    title: tests/sequence_grid2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_32_samples.cpp
    title: tests/sequence_grid2_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SharedLineStoneRemoval.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedLineStoneRemoval.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SharedLineStoneRemoval.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedLineStoneRemoval.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedLineStoneRemoval.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct SharedStoneRemoval {\n  std::vector<int> erase, keep;\n};\ninline\
    \ SharedStoneRemoval shared_line_stone_removal(const std::vector<Cell> &a) {\n\
    \  if (a.size() > static_cast<unsigned>(INT32_MAX)) {\n    throw std::length_error(\"\
    stone count\");\n  }\n  int n = a.size();\n  std::map<int, int> row, col;\n  std::vector<std::vector<int>>\
    \ adj(n);\n  auto link = [&](auto &mp, int key, int i) {\n    auto [it, ok] =\
    \ mp.emplace(key, i);\n    if (!ok) {\n      adj[i].push_back(it->second);\n \
    \     adj[it->second].push_back(i);\n    }\n  };\n  for (int i = 0; i < n; ++i)\
    \ {\n    link(row, a[i].r, i);\n    link(col, a[i].c, i);\n  }\n  SharedStoneRemoval\
    \ v;\n  std::vector<bool> seen(n);\n  for (int i = 0; i < n; ++i) {\n    if (!seen[i])\
    \ {\n      v.keep.push_back(i);\n      std::vector<int> q{i};\n      seen[i] =\
    \ true;\n      for (std::size_t t = 0; t < q.size(); ++t) {\n        for (int\
    \ x : adj[q[t]]) {\n          if (!seen[x]) {\n            seen[x] = true;\n \
    \           q.push_back(x);\n          }\n        }\n      }\n      for (int t\
    \ = int(q.size()) - 1; t > 0; --t) {\n        v.erase.push_back(q[t]);\n     \
    \ }\n    }\n  }\n  return v;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SharedLineStoneRemoval.hpp
  requiredBy:
  - tests/sequence_grid2_32_samples.cpp
  - tests/sequence_grid2_32.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SharedLineStoneRemoval.hpp
layout: document
title: "\u540C\u884C\u30FB\u540C\u5217\u30B0\u30E9\u30D5\u306E\u9023\u7D50\u6210\u5206\
  \u3054\u3068\u306E\u4E00\u70B9\u3092\u6B8B\u3059\u6700\u5927\u524A\u9664\u6570"
---

整数格子の石から、同じ行または同じ列に別の残存石があるものを一個ずつ取り除く。取り除ける最大個数と実行可能な順序を求める。

## API

`shared_line_stone_removal(stones)`。座標には負値も使える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SharedLineStoneRemoval.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=shared_line_stone_removal({{0,1},{0,2},{3,2},{9,9}}); assert(p.erase.size()==2 && p.keep.size()==2);
}
~~~
{% endraw %}

## 正当性

同一線上の石を結んだグラフでは各成分の最後の石を消せない。一線につき最初の石だけに他を結んでも連結性は同じ。得られる探索木を子から親の順で消せば親がまだ残っており、代表一つ以外をすべて消せる。

## 計算量・制約

$N$ 個の石に対し時間 $O(N\log N)$、空間 $O(N)$。
