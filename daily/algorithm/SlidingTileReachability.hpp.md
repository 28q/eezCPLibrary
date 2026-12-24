---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_01.cpp
    title: tests/sequence_grid_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SlidingTileReachability.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlidingTileReachability.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlidingTileReachability.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SlidingTileReachability.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\n//\
    \ A rectangular board containing a permutation of 0..HW-1. Zero is the only blank.\n\
    inline bool sliding_tile_reachable(const Matrix& p,const Matrix& q){\n    auto\
    \ [h,w]=detail::shape(p);if(detail::shape(q)!=detail::Shape{h,w})return false;\n\
    \    const int n=h*w;if(!n)return true;\n    auto inverse=[&](const Matrix& x){std::vector<int>\
    \ pos(n,-1);for(int i=0;i<h;++i)for(int j=0;j<w;++j){auto v=x[i][j];if(v<0||v>=n||pos[v]>=0)throw\
    \ std::invalid_argument(\"not a tile permutation\");pos[v]=i*w+j;}return pos;};\n\
    \    auto a=inverse(p),b=inverse(q);\n    if(h==1||w==1){int s=0;for(auto const&\
    \ row:p)for(auto v:row)if(v){while(q[s/w][s%w]==0)++s;if(q[s/w][s%w]!=v)return\
    \ false;++s;}return true;}\n    std::vector<bool> seen(n);int cycles=0;for(int\
    \ k=0;k<n;++k)if(!seen[k]){++cycles;int x=k;while(!seen[x]){seen[x]=true;x=b[p[x/w][x%w]];}}\n\
    \    return ((n-cycles)&1)==(((a[0]/w)^(a[0]%w)^(b[0]/w)^(b[0]%w))&1);\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SlidingTileReachability.hpp
  requiredBy:
  - tests/sequence_grid_01.cpp
  timestamp: '2026-12-25 01:47:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SlidingTileReachability.hpp
layout: document
title: "\u7A7A\u767D\u4E00\u500B\u306E\u30B9\u30E9\u30A4\u30C9\u30D1\u30BA\u30EB\u306E\
  \u5230\u9054\u6027"
---

長方形盤面 $P,Q$ が同じ $0,\ldots,HW-1$ の順列であるとき、空白 $0$ と上下左右の隣のタイルを何度でも交換して $P$ を $Q$ にできるかを判定する。

## API

`sliding_tile_reachable(p,q)`（名前空間 `eez::daily::board`）

`bool`。形不一致は偽。形が一致する場合に範囲外・重複ラベルがあれば `invalid_argument`。空盤面同士は真。手数や交換列は返さない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SlidingTileReachability.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(!sliding_tile_reachable({{0,1,2},{3,4,5}},{{0,2,1},{3,4,5}}));
}
~~~
{% endraw %}

## 判定の根拠

一手は置換の符号と空白の市松色を同時に変える。両辺が $2$ 以上の長方形では古典的なスライドパズルのパリティ定理により、これらの変化量の一致は十分でもある。置換のサイクル数から符号を求める。一列または一行だけなら非空白タイルの順序が不変で、これが必要十分。

## 計算量と契約

時間・空間 $O(HW)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。

パリティ定理の背景：Johnson・Story の長方形盤面の結果について、[Parity Property of Hexagonal Sliding Puzzles](https://pmc.ncbi.nlm.nih.gov/articles/PMC12152070/) の導入に整理がある。
