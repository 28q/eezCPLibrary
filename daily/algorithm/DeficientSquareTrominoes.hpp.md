---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_03.cpp
    title: tests/sequence_grid_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DeficientSquareTrominoes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeficientSquareTrominoes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeficientSquareTrominoes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DeficientSquareTrominoes.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include <array>\nnamespace eez::daily::board\
    \ {\n// Tile a 2^k square with exactly one absent cell using L-shaped trominoes.\n\
    inline std::vector<std::array<Cell,3>> deficient_square_trominoes(int n,Cell hole){\n\
    \    if(n<=0||!std::has_single_bit(static_cast<unsigned>(n)))throw std::invalid_argument(\"\
    side must be power of two\");\n    if(std::int64_t(n)*n>std::numeric_limits<int>::max()-1)throw\
    \ std::length_error(\"board size limit\");\n    if(hole.r<0||hole.c<0||hole.r>=n||hole.c>=n)throw\
    \ std::invalid_argument(\"hole outside square\");\n    std::vector<std::array<Cell,3>>\
    \ out;\n    auto solve=[&](auto&& self,int r,int c,int len,Cell x)->void{if(len==1)return;int\
    \ m=len/2,excluded=2*(x.r>=r+m)+(x.c>=c+m);std::array<Cell,4> centers;\n     \
    \   std::array<Cell,3> tile{};int t=0;for(int k=0;k<4;++k){centers[k]={r+m-1+k/2,c+m-1+k%2};if(k!=excluded)tile[t++]=centers[k];}out.push_back(tile);\n\
    \        for(int k=0;k<4;++k)self(self,r+(k/2)*m,c+(k%2)*m,m,k==excluded?x:centers[k]);};\n\
    \    solve(solve,0,0,n,hole);return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DeficientSquareTrominoes.hpp
  requiredBy:
  - tests/sequence_grid_03.cpp
  timestamp: '2026-12-25 01:57:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DeficientSquareTrominoes.hpp
layout: document
title: "\u4E00\u30DE\u30B9\u6B20\u3051\u305F\u6B63\u65B9\u5F62\u3092 L \u30C8\u30ED\
  \u30DF\u30CE\u3067\u6577\u304D\u8A70\u3081\u308B"
---

一辺が二の冪で一セルだけ欠けた正方形盤面に対し、L 字型三マスタイルの重なりのない完全な敷き詰めを一つ求める。

## API

`deficient_square_trominoes(n,hole)`（名前空間 `eez::daily::board`）

各要素が `array<Cell,3>` の配置列。任意の欠損位置に対して常に可能。一辺が正の二の冪でない、または欠損位置が範囲外なら `invalid_argument`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DeficientSquareTrominoes.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=deficient_square_trominoes(4,{1,2});
    assert(p.size()==5);
}
~~~
{% endraw %}

## 判定の根拠

盤面を四等分する。欠損を含まない三つの象限の中央に最も近いセルを一個ずつ、合わせて一枚の L で埋める。どの象限も未使用領域からは一セル欠けた同じ小問題となる。辺長一を基底として再帰すれば重なりも空きもない。

## 計算量と契約

出力枚数は $(N^2-1)/3$。時間 $O(N^2)$、出力を除いた追加空間 $O(\log N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
