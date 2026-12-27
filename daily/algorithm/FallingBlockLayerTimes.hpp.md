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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FallingBlockLayerTimes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingBlockLayerTimes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FallingBlockLayerTimes.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FallingBlockLayerTimes.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingBlockLayerTimes.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<std::optional<std::int64_t>>\nfalling_block_layer_times(int\
    \ w, const std::vector<std::pair<int, std::int64_t>> &blocks) {\n  if (w <= 0)\
    \ {\n    throw std::invalid_argument(\"columns\");\n  }\n  using E = std::pair<std::int64_t,\
    \ std::size_t>;\n  std::vector<std::vector<E>> by(w);\n  for (std::size_t i =\
    \ 0; i < blocks.size(); ++i) {\n    auto [c, y] = blocks[i];\n    if (c < 0 ||\
    \ c >= w || y < 1) {\n      throw std::invalid_argument(\"block\");\n    }\n \
    \   by[c].push_back({y, i});\n  }\n  std::size_t layers = blocks.size();\n  for\
    \ (auto &col : by) {\n    std::sort(col.begin(), col.end());\n    for (std::size_t\
    \ j = 1; j < col.size(); ++j) {\n      if (col[j - 1].first == col[j].first) {\n\
    \        throw std::invalid_argument(\"occupied\");\n      }\n    }\n    layers\
    \ = std::min(layers, col.size());\n  }\n  std::vector<std::optional<std::int64_t>>\
    \ out(blocks.size());\n  for (std::size_t j = 0; j < layers; ++j) {\n    std::int64_t\
    \ time = 0;\n    for (auto const &col : by) {\n      time = std::max(time, col[j].first);\n\
    \    }\n    for (auto const &col : by) {\n      out[col[j].second] = time;\n \
    \   }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FallingBlockLayerTimes.hpp
  requiredBy:
  - tests/sequence_grid2_12_samples.cpp
  - tests/sequence_grid2_12.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FallingBlockLayerTimes.hpp
layout: document
title: "\u7E26\u306B\u843D\u3061\u308B\u30D6\u30ED\u30C3\u30AF\u304C\u5168\u5217\u305D\
  \u308D\u3063\u3066\u6D88\u3048\u308B\u6642\u523B\u3092\u6C42\u3081\u308B"
---

各列の異なる正の高さに単位ブロックを置く。各整数時刻に全列の最下段が埋まっていればそれを消し、残りを下から順に可能なら1段落とす。各ブロックが盤から消える時刻を求める。

## API

`falling_block_layer_times(w,blocks)`。要素は (0始まり列,1始まり高さ)。消滅時刻 t のブロックは t+0.5 には既にない。初期に同じセルを占めてはならない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FallingBlockLayerTimes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=falling_block_layer_times(2,{{0,1},{1,3},{1,6}});
    assert(x[0]==3 && x[1]==3 && !x[2]);
}
~~~
{% endraw %}

## 正当性

列内の上下関係は不変で、下から j 番目のブロック同士だけが同時に消える。最も高い初期高さが y ならそのブロックは y 時刻より早く消えない。同一列の高さは狭義増加のため前層の待ちを含めても y までに全列がそろう。いずれかの列に対応層がなければ以降は揃わない。

## 計算量・制約

$P$ 個、$W$ 列で時間 $O(P\log P+W)$、領域 $O(P+W)$。
