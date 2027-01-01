---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_10.cpp
    title: tests/sequence_grid2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_10_samples.cpp
    title: tests/sequence_grid2_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MoatLayoutTable.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MoatLayoutTable.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MoatLayoutTable.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MoatLayoutTable.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MoatLayoutTable.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass MoatLayoutTable {\n  std::vector<int> answers_;\n  static unsigned\
    \ expand(unsigned m) {\n    return (((m & 0x7777u) << 1) | ((m & 0xeeeeu) >> 1)\
    \ | (m << 4) | (m >> 4)) & 65535u;\n  }\n  static unsigned fill(unsigned seeds,\
    \ unsigned allowed) {\n    for (;;) {\n      unsigned next = (seeds | expand(seeds))\
    \ & allowed;\n      if (next == seeds) {\n        return seeds;\n      }\n   \
    \   seeds = next;\n    }\n  }\n\npublic:\n  MoatLayoutTable() : answers_(65536)\
    \ {\n    for (unsigned m = 1; m < 65536; ++m) {\n      unsigned outside = 65535u\
    \ ^ m;\n      if (fill(m & (-m), m) == m && fill(outside & 0xf99fu, outside) ==\
    \ outside) {\n        answers_[m] = 1;\n      }\n    }\n    for (unsigned b =\
    \ 1; b < 65536; b <<= 1) {\n      for (unsigned m = 0; m < 65536; ++m) {\n   \
    \     if (!(m & b)) {\n          answers_[m] += answers_[m | b];\n        }\n\
    \      }\n    }\n  }\n  int count(std::uint16_t required) const { return answers_[required];\
    \ }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MoatLayoutTable.hpp
  requiredBy:
  - tests/sequence_grid2_10.cpp
  - tests/sequence_grid2_10_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MoatLayoutTable.hpp
layout: document
title: "4\xD74\u306E\u6307\u5B9A\u30BB\u30EB\u3092\u3059\u3079\u3066\u56F2\u3080\u5358\
  \u7D14\u306A\u683C\u5B50\u591A\u89D2\u5F62\u3092\u6570\u3048\u308B"
---

4×4盤の必須セルに対し、すべての中心を内側に含み、格子辺だけからなる自己交差のない単一境界の領域数を求める。複数の必須集合への問い合わせもできる。

## API

`MoatLayoutTable t; t.count(bits)`。bits の k=4r+c ビットが必須セル。空指定も許し、空領域は数えない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MoatLayoutTable.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    MoatLayoutTable t;
    assert(t.count(0xffffu)==1);
}
~~~
{% endraw %}

## 正当性

16ビットで領域を列挙する。内側が4連結で、外側セルがすべて外周と4連結なら穴も自己接触もない（局所的な対角接触は一方を分断する）。単純境界との対応は一対一。妥当マスクを上位集合和で集計する。

## 計算量・制約

前処理時間 $O(16\cdot 2^{16})$（16セルの連結判定にはビット伝播）、領域 $O(2^{16})$、問い合わせ $O(1)$。
