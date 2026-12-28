---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_41.cpp
    title: tests/sequence_grid2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_41_samples.cpp
    title: tests/sequence_grid2_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RaggedDiagonalVisit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RaggedDiagonalVisit.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RaggedDiagonalVisit.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RaggedDiagonalVisit.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RaggedDiagonalVisit.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<Cell> ragged_diagonal_visit(const std::vector<int> &lengths)\
    \ {\n  if (lengths.size() > std::size_t(std::numeric_limits<int>::max() - 1))\
    \ {\n    throw std::length_error(\"rows\");\n  }\n  int h = lengths.size();\n\
    \  std::size_t bags = 0;\n  for (int i = 0; i < h; ++i) {\n    if (lengths[i]\
    \ < 0) {\n      throw std::invalid_argument(\"length\");\n    }\n    if (lengths[i])\
    \ {\n      bags = std::max(bags, std::size_t(i) + lengths[i]);\n    }\n  }\n \
    \ std::vector<std::vector<Cell>> b(bags);\n  for (int i = h - 1; i >= 0; --i)\
    \ {\n    for (int j = 0; j < lengths[i]; ++j) {\n      b[std::size_t(i) + j].push_back({i,\
    \ j});\n    }\n  }\n  std::vector<Cell> z;\n  for (auto &row : b) {\n    z.insert(z.end(),\
    \ row.begin(), row.end());\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RaggedDiagonalVisit.hpp
  requiredBy:
  - tests/sequence_grid2_41.cpp
  - tests/sequence_grid2_41_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RaggedDiagonalVisit.hpp
layout: document
title: "\u7A7A\u884C\u3092\u542B\u3080\u4E0D\u63C3\u3044\u884C\u5217\u3092\u659C\u3081\
  \u9806\u306B\u4E26\u3079\u308B\u30BB\u30EB\u5217\u3092\u6C42\u3081\u308B"
---

行ごとに長さが異なる行列の行長を与える。有効セルを行番号と列番号の和が小さい順、同じ和では行の大きい順にちょうど一度ずつ列挙する。

## API

`ragged_diagonal_visit(lengths)`。空行を許し、欠けた部分を矩形に埋めない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RaggedDiagonalVisit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=ragged_diagonal_visit({2,0,1}); assert(z.size()==3 && z.back()==(Cell{2,0}));
}
~~~
{% endraw %}

## 正当性

行を大きい方から走査して和ごとの箱に加え、箱を和の昇順に連結する。各箱の挿入順が要求の下から上である。

## 計算量・制約

行数 $H$、実セル総数 $V$ として時間・空間 $O(H+V)$。
