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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CutPointPortions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CutPointPortions.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CutPointPortions.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CutPointPortions.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CutPointPortions.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::pair<std::size_t,std::size_t> cut_point_portions(int h,int w,std::vector<int>\
    \ rows,std::vector<int> cols,const std::vector<Cell>& points){\n    auto prep=[](int\
    \ n,auto& cuts){if(n<=0)throw std::invalid_argument(\"nonpositive side\");std::sort(cuts.begin(),cuts.end());\n\
    \        if((!cuts.empty()&&(cuts.front()<=0||cuts.back()>=n))||std::adjacent_find(cuts.begin(),cuts.end())!=cuts.end())throw\
    \ std::invalid_argument(\"bad cut\");};\n    prep(h,rows);prep(w,cols);\n    std::map<std::pair<int,int>,std::size_t>\
    \ count;\n    auto bin=[](int x,int side,const auto& cuts){if(x<=0||x>=side)throw\
    \ std::invalid_argument(\"point out of bounds\");\n        auto it=std::lower_bound(cuts.begin(),cuts.end(),x);if(it!=cuts.end()&&*it==x)throw\
    \ std::invalid_argument(\"point lies on cut\");\n        return static_cast<int>(it-cuts.begin());};\n\
    \    for(auto [r,c]:points)++count[{bin(r,h,rows),bin(c,w,cols)}];\n    auto total=(std::uint64_t(rows.size())+1)*(std::uint64_t(cols.size())+1);\n\
    \    std::size_t lo=count.size()==total?points.size():0,hi=0;\n    for(auto [_,v]:count){lo=std::min(lo,v);hi=std::max(hi,v);}return\
    \ {lo,hi};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CutPointPortions.hpp
  requiredBy:
  - tests/sequence_grid2_03.cpp
  - tests/sequence_grid2_03_samples.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CutPointPortions.hpp
layout: document
title: "\u76F4\u4EA4\u3059\u308B\u5207\u65AD\u3067\u5206\u3051\u305F\u5168\u533A\u753B\
  \u306E\u70B9\u6570\u306E\u6700\u5C0F\u30FB\u6700\u5927"
---

長方形の内部にある点と、幅全体・高さ全体を貫く切断線が与えられる。点を線上に置かないとき、すべての区画の点数の最小・最大を求める。

## API

`cut_point_portions(h,w,rows,cols,points)`。切断位置と点は開区間内の整数座標。重複切断・境界・線上の点を拒否し、重なる点は別々に数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CutPointPortions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((cut_point_portions(4,4,{2},{2},{{1,1},{1,1},{3,3}})==std::pair<std::size_t,std::size_t>{0,2}));
}
~~~
{% endraw %}

## 正当性

各点の属する区画は行と列それぞれで手前にある切断位置の個数で一意に決まる。空でない区画だけを数え、その数が全区画数より小さければ最小は0。

## 計算量・制約

点数 $P$、切断数 $L$ に対し時間 $O((P+L)\log(P+L+2))$、領域 $O(P+L)$。座標は int。
