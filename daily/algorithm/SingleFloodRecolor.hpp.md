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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleFloodRecolor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleFloodRecolor.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleFloodRecolor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleFloodRecolor.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ FloodStroke{Cell seed;std::int32_t color;};\n// Whole maximal 4-connected equal-color\
    \ component; zero as ordinary color.\ninline std::optional<std::vector<FloodStroke>>\
    \ single_flood_recolor(const Matrix& p,const Matrix& q){\n    auto [h,w]=detail::shape(p);if(detail::shape(q)!=detail::Shape{h,w})return\
    \ {};\n    Cell start{-1,-1};int diff=0;for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(p[i][j]!=q[i][j]){if(!diff)start={i,j};++diff;}\n\
    \    if(!diff)return std::vector<FloodStroke>{};\n    const auto old=p[start.r][start.c],color=q[start.r][start.c];std::vector<bool>\
    \ seen(h*w);\n    std::vector<Cell> todo{start};seen[start.r*w+start.c]=true;\n\
    \    for(std::size_t i=0;i<todo.size();++i){auto [r,c]=todo[i];if(q[r][c]!=color)return\
    \ {};\n        for(int k=0;k<4;++k){int y=r+detail::dr[k],x=c+detail::dc[k];if(y<0||y>=h||x<0||x>=w||seen[y*w+x]||p[y][x]!=old)continue;seen[y*w+x]=true;todo.push_back({y,x});}}\n\
    \    if(todo.size()!=static_cast<std::size_t>(diff))return {};\n    return std::vector<FloodStroke>{{start,color}};\n\
    }\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleFloodRecolor.hpp
  requiredBy:
  - tests/sequence_grid_01.cpp
  timestamp: '2026-12-25 01:47:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleFloodRecolor.hpp
layout: document
title: "\u540C\u8272\u9023\u7D50\u6210\u5206\u3092\u4E00\u5EA6\u3060\u3051\u5857\u308A\
  \u66FF\u3048\u308B"
---

整数盤面 $P,Q$ に対し、一つのセルを選び、同色の上下左右連結成分全体を一色で塗り替える。高々一回で $P$ を $Q$ にできるかを求める。

## API

`single_flood_recolor(p,q)`（名前空間 `eez::daily::board`）

`optional<vector<FloodStroke>>`。一致なら空、ちょうど一手なら `{seed,color}` 一件、不能なら `nullopt`。色には負数も使用可能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleFloodRecolor.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto plan = single_flood_recolor({{4,4},{9,4}},{{0,0},{9,0}});
    assert(plan && plan->size()==1 && plan->front().color==0);
}
~~~
{% endraw %}

## 判定の根拠

任意の不一致セルを種にすると、変えるべき元の成分と新しい色は決まる。その成分のすべてのセルが新色を要求し、全不一致セル数が成分サイズに一致することが必要十分。

## 計算量と契約

時間・空間 $O(HW)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。
