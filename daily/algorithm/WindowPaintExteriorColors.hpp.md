---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_01.cpp
    title: tests/sequence_grid2_01.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_01_samples.cpp
    title: tests/sequence_grid2_01_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WindowPaintExteriorColors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowPaintExteriorColors.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/WindowPaintExteriorColors.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/WindowPaintExteriorColors.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowPaintExteriorColors.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline Matrix window_paint_exterior_colors(const\
    \ Matrix& g,int kh,int kw){\n    auto [h,w]=detail::shape(g);if(kh<1||kw<1||kh>h||kw>w)throw\
    \ std::invalid_argument(\"bad window\");\n    std::map<std::int32_t,std::array<int,4>>\
    \ boxes;\n    for(int r=0;r<h;++r)for(int c=0;c<w;++c){\n        auto [it,new_color]=boxes.try_emplace(g[r][c],std::array<int,4>{r,r,c,c});\n\
    \        if(!new_color){auto& b=it->second;b[1]=r;b[2]=std::min(b[2],c);b[3]=std::max(b[3],c);}\n\
    \    }\n    int nr=h-kh+1,nc=w-kw+1;Matrix cover(nr,std::vector<std::int32_t>(nc));\n\
    \    for(const auto& it:boxes){\n        auto [a,b,c,d]=it.second;\n        int\
    \ r0=std::max(0,b-kh+1),r1=std::min(a+1,nr);\n        int c0=std::max(0,d-kw+1),c1=std::min(c+1,nc);\n\
    \        if(r0>=r1||c0>=c1)continue;\n        ++cover[r0][c0];if(r1<nr)--cover[r1][c0];\n\
    \        if(c1<nc)--cover[r0][c1];\n        if(r1<nr&&c1<nc)++cover[r1][c1];\n\
    \    }\n    for(int i=0;i<nr;++i)for(int j=1;j<nc;++j)cover[i][j]+=cover[i][j-1];\n\
    \    for(int i=1;i<nr;++i)for(int j=0;j<nc;++j)cover[i][j]+=cover[i-1][j];\n \
    \   for(auto& row:cover)for(auto& x:row)x=static_cast<int>(boxes.size())-x;\n\
    \    return cover;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WindowPaintExteriorColors.hpp
  requiredBy:
  - tests/sequence_grid2_01_samples.cpp
  - tests/sequence_grid2_01.cpp
  timestamp: '2026-12-27 01:46:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WindowPaintExteriorColors.hpp
layout: document
title: "\u56FA\u5B9A\u30B5\u30A4\u30BA\u9577\u65B9\u5F62\u306E\u5916\u90E8\u306B\u3042\
  \u308B\u7570\u306A\u308B\u5024\u306E\u500B\u6570"
---

色つきの盤と固定サイズの窓について、窓を任意の位置に置き、その内側をすべて隠す。各配置で見えている異なる色の数を求める。

## API

`window_paint_exterior_colors(g,kh,kw)`。色は任意の32ビット整数。窓は各辺正で盤内に収まるものに限る。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WindowPaintExteriorColors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((window_paint_exterior_colors({{1,1,2}},1,2)==Matrix{{1,1}}));
}
~~~
{% endraw %}

## 正当性

ある色が見えなくなる必要十分条件は、その色の全セルの外接長方形を窓が含むこと。これを満たす窓左上位置の集合も長方形になる。色ごとの長方形に1を加える二次元差分を積分し、全色数から引く。

## 計算量・制約

セル数 $N=HW$、色数 $C$ なら時間 $O(N\log(C+1))$、領域 $O(N)$（出力込み）。
