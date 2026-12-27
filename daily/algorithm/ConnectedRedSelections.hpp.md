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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedRedSelections.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConnectedRedSelections.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ConnectedRedSelections.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ConnectedRedSelections.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConnectedRedSelections.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <unordered_set>\n\
    namespace eez::daily::board {\ninline std::size_t connected_red_selections(const\
    \ Bits &allowed, int k) {\n  auto [h, w] = detail::bits(allowed);\n  if (h > 8\
    \ || w > 8 || k < 1 || k > 8) {\n    throw std::invalid_argument(\"board or count\
    \ limit\");\n  }\n  std::uint64_t avail = 0, left = 0, right = 0;\n  std::unordered_set<std::uint64_t>\
    \ layer;\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n\
    \      auto b = std::uint64_t(1) << (r * w + c);\n      if (c) {\n        left\
    \ |= b;\n      }\n      if (c + 1 < w) {\n        right |= b;\n      }\n     \
    \ if (allowed[r][c] == '1') {\n        avail |= b;\n        layer.insert(b);\n\
    \      }\n    }\n  }\n  for (int s = 1; s < k && !layer.empty(); ++s) {\n    std::unordered_set<std::uint64_t>\
    \ next;\n    for (auto m : layer) {\n      auto adj = (((m & left) >> 1) | ((m\
    \ & right) << 1) | (m << w) | (m >> w)) & avail & ~m;\n      while (adj) {\n \
    \       auto b = adj & -adj;\n        next.insert(m | b);\n        adj -= b;\n\
    \      }\n    }\n    layer.swap(next);\n  }\n  return layer.size();\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ConnectedRedSelections.hpp
  requiredBy:
  - tests/sequence_grid2_12.cpp
  - tests/sequence_grid2_12_samples.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConnectedRedSelections.hpp
layout: document
title: "\u969C\u5BB3\u30BB\u30EB\u3092\u907F\u3051\u3066\u3061\u3087\u3046\u3069K\u30BB\
  \u30EB\u3092\u8FBA\u9023\u7D50\u306B\u9078\u3076\u65B9\u6CD5\u3092\u6570\u3048\u308B"
---

8×8以下の許可セルの中から異なる K セルを選ぶ。辺でつながる選択集合の数を、塗る順番の違いを区別せずに求める。

## API

`connected_red_selections(allowed,k)`。1が許可、1≤K≤8。合同でも位置や実セル集合が異なれば別の選択。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ConnectedRedSelections.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(connected_red_selections({"11","11"},2)==4);
}
~~~
{% endraw %}

## 正当性

単一セルから現在の集合の4近傍に許可セル1個を加えて次の層を作る。連結集合には全域木が存在し、葉を除いて帰納できるので全候補が生成される。同一マスクは各層で一度にまとめ、増やす順序を重複計上しない。

## 計算量・制約

サイズ $s$ の連結集合数を $F_s$、許可セル数を $P$ とする。ハッシュ集合の期待時間 $O(HW+P\sum_{s<K}F_s)$、領域 $O(\max_{s\le K} F_s)$。
