---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_03.cpp
    title: tests/sequence_grid2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_03_samples.cpp
    title: tests/sequence_grid2_03_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneDarkRectangleCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneDarkRectangleCompletion.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OneDarkRectangleCompletion.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OneDarkRectangleCompletion.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneDarkRectangleCompletion.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct DarkRect{int top,left,bottom,right;};\ninline std::optional<DarkRect>\
    \ one_dark_rectangle_completion(const Bits& g){\n    auto [h,w]=detail::shape(g);DarkRect\
    \ z{h,w,0,0};Cell free{-1,-1};\n    for(int i=0;i<h;++i)for(int j=0;j<w;++j)switch(g[i][j]){\n\
    \        case '#':z.top=std::min(z.top,i);z.left=std::min(z.left,j);z.bottom=std::max(z.bottom,i+1);z.right=std::max(z.right,j+1);break;\n\
    \        case '?':free={i,j};break;case '.':break;default:throw std::invalid_argument(\"\
    cell\");\n    }\n    if(z.bottom==0){if(free.r<0)return std::nullopt;return DarkRect{free.r,free.c,free.r+1,free.c+1};}\n\
    \    for(int i=z.top;i<z.bottom;++i)for(int j=z.left;j<z.right;++j)if(g[i][j]=='.')return\
    \ std::nullopt;\n    return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneDarkRectangleCompletion.hpp
  requiredBy:
  - tests/sequence_grid2_03.cpp
  - tests/sequence_grid2_03_samples.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneDarkRectangleCompletion.hpp
layout: document
title: "\u672A\u78BA\u5B9A\u30BB\u30EB\u3092\u57CB\u3081\u3066\u9ED2\u9818\u57DF\u3092\
  \u4E00\u3064\u306E\u9577\u65B9\u5F62\u306B\u3059\u308B"
---

黒・白・未確定の長方形盤に対し、既知の色を保って未確定セルを塗り、黒セル全体がちょうど一つの非空な長方形になるかを判定する。可能なら面積最小の一例を求める。

## API

`one_dark_rectangle_completion(g)`。黒は `#`、白は `.`、未確定は `?`。返り値 `DarkRect{top,left,bottom,right}`。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OneDarkRectangleCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=one_dark_rectangle_completion({"#?","?#"});
    assert(r&&r->bottom==2&&r->right==2);
}
~~~
{% endraw %}

## 正当性

黒指定があれば、それらの外接長方形をすべて黒にすることが必要。内部に白指定が無ければその外接長方形そのものが十分で最小。黒指定が無ければ任意の未確定セルを一つだけ黒にすればよい。

## 計算量・制約

時間 $O(HW)$、追加領域 $O(1)$。幅0では形状検査に $O(H)$。
