---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_35.cpp
    title: tests/sequence_grid2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_35_samples.cpp
    title: tests/sequence_grid2_35_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IrregularKeypadStroke.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IrregularKeypadStroke.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IrregularKeypadStroke.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/IrregularKeypadStroke.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IrregularKeypadStroke.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <string_view>\n\
    namespace eez::daily::board {\nstruct KeypadStrokeResult {\n  std::string keys;\n\
    \  std::vector<Cell> ends;\n};\ninline KeypadStrokeResult irregular_keypad_stroke(const\
    \ std::vector<std::string> &a, Cell p,\n                                     \
    \             const std::vector<std::string> &moves) {\n  auto [h, w] = detail::shape(a);\n\
    \  if (p.r < 0 || p.c < 0 || p.r >= h || p.c >= w || a[p.r][p.c] == ' ') {\n \
    \   throw std::invalid_argument(\"keypad start\");\n  }\n  KeypadStrokeResult\
    \ out;\n  for (auto &word : moves) {\n    for (char ch : word) {\n      auto d\
    \ = std::string_view(\"URDL\").find(ch);\n      if (d == std::string_view::npos)\
    \ {\n        throw std::invalid_argument(\"key direction\");\n      }\n      int\
    \ r = p.r + detail::dr[d], c = p.c + detail::dc[d];\n      if (r >= 0 && c >=\
    \ 0 && r < h && c < w && a[r][c] != ' ') {\n        p = {r, c};\n      }\n   \
    \ }\n    out.keys += a[p.r][p.c];\n    out.ends.push_back(p);\n  }\n  return out;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IrregularKeypadStroke.hpp
  requiredBy:
  - tests/sequence_grid2_35_samples.cpp
  - tests/sequence_grid2_35.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IrregularKeypadStroke.hpp
layout: document
title: "\u7A74\u306E\u3042\u308B\u30AD\u30FC\u30D1\u30C3\u30C9\u3067\u65B9\u5411\u5217\
  \u306E\u5404\u884C\u672B\u306B\u6307\u3059\u30AD\u30FC\u3092\u8AAD\u3080"
---

文字キーと空所を持つ盤、始点、方向列のリストに対し、上下左右の移動を順に行い、各列の終了時の文字を求める。盤外または空所へ向かう一歩は無視する。

## API

`irregular_keypad_stroke(board,start,lines)`。空所は空白、命令はUDLR。空のストロークも現在キーを読む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IrregularKeypadStroke.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=irregular_keypad_stroke({"123","456","789"},{1,1},{"ULL","RRDDD"}); assert(v.keys=="19");
}
~~~
{% endraw %}

## 正当性

各一歩は現在セルと方向だけで移動先が決まるので、初期位置から順に有効な隣接だけを辿れば、行末で返すキーは問題の指位置と一致する。

## 計算量・制約

盤の形状確認 $O(H)$、以後は全命令長と行数の和に線形。
