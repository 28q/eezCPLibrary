---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_22.cpp
    title: tests/sequence_grid2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_22_samples.cpp
    title: tests/sequence_grid2_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualLineDominoTouches.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualLineDominoTouches.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EqualLineDominoTouches.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualLineDominoTouches.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualLineDominoTouches.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::optional<std::vector<std::pair<Cell,\
    \ Cell>>> equal_line_domino_touches(int n) {\n  if (n < 1) {\n    throw std::invalid_argument(\"\
    size\");\n  }\n  if (n < 3) {\n    return std::nullopt;\n  }\n  using P = std::array<int,\
    \ 4>;\n  const std::array<std::vector<P>, 5> tile{std::vector<P>{{0, 0, 0, 1},\
    \ {1, 2, 2, 2}},\n                                           std::vector<P>{{0,\
    \ 0, 0, 1},\n                                                          {0, 2,\
    \ 1, 2},\n                                                          {0, 3, 1,\
    \ 3},\n                                                          {1, 0, 1, 1},\n\
    \                                                          {2, 0, 3, 0},\n   \
    \                                                       {2, 1, 3, 1},\n      \
    \                                                    {2, 2, 2, 3},\n         \
    \                                                 {3, 2, 3, 3}},\n           \
    \                                std::vector<P>{{0, 0, 1, 0},\n              \
    \                                            {0, 1, 1, 1},\n                 \
    \                                         {0, 3, 0, 4},\n                    \
    \                                      {1, 4, 2, 4},\n                       \
    \                                   {2, 0, 3, 0},\n                          \
    \                                {2, 2, 2, 3},\n                             \
    \                             {3, 1, 3, 2},\n                                \
    \                          {3, 4, 4, 4},\n                                   \
    \                       {4, 0, 4, 1},\n                                      \
    \                    {4, 2, 4, 3}},\n                                        \
    \   std::vector<P>{{0, 0, 1, 0},\n                                           \
    \               {0, 2, 0, 3},\n                                              \
    \            {0, 4, 0, 5},\n                                                 \
    \         {1, 2, 2, 2},\n                                                    \
    \      {1, 4, 1, 5},\n                                                       \
    \   {2, 0, 2, 1},\n                                                          {2,\
    \ 3, 3, 3},\n                                                          {3, 0,\
    \ 3, 1},\n                                                          {3, 4, 3,\
    \ 5},\n                                                          {4, 1, 5, 1},\n\
    \                                                          {4, 2, 5, 2},\n   \
    \                                                       {4, 3, 5, 3}},\n     \
    \                                      std::vector<P>{{0, 2, 0, 3},\n        \
    \                                                  {0, 4, 1, 4},\n           \
    \                                               {0, 5, 0, 6},\n              \
    \                                            {1, 0, 1, 1},\n                 \
    \                                         {1, 2, 1, 3},\n                    \
    \                                      {2, 2, 3, 2},\n                       \
    \                                   {2, 4, 3, 4},\n                          \
    \                                {2, 5, 2, 6},\n                             \
    \                             {3, 5, 4, 5},\n                                \
    \                          {4, 0, 4, 1},\n                                   \
    \                       {4, 3, 4, 4},\n                                      \
    \                    {5, 0, 6, 0},\n                                         \
    \                 {5, 1, 6, 1},\n                                            \
    \              {5, 6, 6, 6}}};\n  std::vector<std::pair<Cell, Cell>> out;\n  for\
    \ (int i = 0; i < n;) {\n    int size = n - i <= 7 ? n - i : 4;\n    for (auto\
    \ [r, c, y, x] : tile[size - 3]) {\n      out.emplace_back(Cell{i + r, i + c},\
    \ Cell{i + y, i + x});\n    }\n    i += size;\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualLineDominoTouches.hpp
  requiredBy:
  - tests/sequence_grid2_22_samples.cpp
  - tests/sequence_grid2_22.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualLineDominoTouches.hpp
layout: document
title: "\u5168\u3066\u306E\u884C\u5217\u304C\u540C\u3058\u679A\u6570\u306E\u30C9\u30DF\
  \u30CE\u306B\u89E6\u308C\u308B\u914D\u7F6E\u3092\u69CB\u6210\u3059\u308B"
---

正方盤に重ならないドミノを1枚以上置く。各行・各列に少なくとも1マスが含まれるドミノの枚数を全て等しくする配置を一つ求める。

## API

`equal_line_domino_touches(n)`。N は正。行内の横ドミノは二マスあっても1枚と数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EqualLineDominoTouches.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=equal_line_domino_touches(7); assert(a && a->size()==14);
}
~~~
{% endraw %}

## 正当性

横枚数 u・縦枚数 v、各線の品質 k とすると u+2v=2u+v=Nk。よって u=v、かつ Nk は3の倍数。1・2角では不可能。3角は品質1の二枚構成。それ以上は4角の対角ブロックと末尾4〜7角のブロックに分け、全て品質3の具体的な小配置を使う。異なる対角ブロックは行列を共有しない。

## 計算量・制約

時間・出力空間 $O(N)$。
