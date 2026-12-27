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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRowDominoColorings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRowDominoColorings.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoRowDominoColorings.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRowDominoColorings.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRowDominoColorings.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint32_t two_row_domino_colorings(const std::string &blocks,\
    \ std::uint32_t k,\n                                              std::uint32_t\
    \ mod) {\n  if (!mod) {\n    throw std::invalid_argument(\"modulus\");\n  }\n\
    \  using U = std::uint64_t;\n  for (char x : blocks) {\n    if (x != 'H' && x\
    \ != 'V') {\n      throw std::invalid_argument(\"blocks\");\n    }\n  }\n  if\
    \ (blocks.empty()) {\n    return 1 % mod;\n  }\n  if (k == 0) {\n    return 0;\n\
    \  }\n  if (k == 1) {\n    return (blocks == \"V\") ? 1 % mod : 0;\n  }\n  U K\
    \ = k, a = (blocks.front() == 'V' ? K : K * (K - 1)) % mod;\n  for (std::size_t\
    \ i = 1; i < blocks.size(); ++i) {\n    bool x = blocks[i - 1] == 'H', y = blocks[i]\
    \ == 'H';\n    U f = !x && !y  ? K - 1\n          : !x && y ? (K - 1) * (K - 2)\n\
    \          : x && !y ? K - 2\n                    : (K - 2) * (K - 2) + (K - 1);\n\
    \    a = a * (f % mod) % mod;\n  }\n  return a;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoRowDominoColorings.hpp
  requiredBy:
  - tests/sequence_grid2_21.cpp
  - tests/sequence_grid2_21_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoRowDominoColorings.hpp
layout: document
title: "\u6577\u304D\u8A70\u3081\u6E08\u307F\u4E8C\u6BB5\u30C9\u30DF\u30CE\u3092\u96A3\
  \u63A5\u7570\u8272\u306B\u5857\u308B"
---

二段盤のドミノの敷き方と色数 K に対し、辺を共有する別々のドミノが異色になる塗り方の数を求める。

## API

`two_row_domino_colorings(blocks,k,mod)`。左からVは縦ドミノ1枚、Hは上下二枚の横ドミノ（幅2）。空列は1通り。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoRowDominoColorings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(two_row_domino_colorings("VH",3,100)==6);
}
~~~
{% endraw %}

## 正当性

境界に現れる色は縦1色または横2色。V→V は K−1、V→H は (K−1)(K−2)、H→V は K−2 通り。H→H は上段色が前の下段と同じとき K−1 通り、他の K−2 通りの各選択には下段 K−2 通りである。

## 計算量・制約

ブロック数 $B$ に対し時間 $O(B)$、追加空間 $O(1)$。
