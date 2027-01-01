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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiamondWallErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiamondWallErasure.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DiamondWallErasure.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DiamondWallErasure.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiamondWallErasure.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct DiamondBrush{Cell center;int radius;};\ninline Bits diamond_wall_erasure(Bits\
    \ g,const std::vector<DiamondBrush>& brushes){\n    auto [h,w]=detail::shape(g);Matrix\
    \ reach(h,std::vector<std::int32_t>(w,-1));\n    for(auto [p,x]:brushes){if(p.r<0||p.r>=h||p.c<0||p.c>=w||x<0)throw\
    \ std::invalid_argument(\"brush\");reach[p.r][p.c]=std::max(reach[p.r][p.c],x);}\n\
    \    for(auto& row:reach){for(int j=1;j<w;++j)row[j]=std::max(row[j],row[j-1]-1);for(int\
    \ j=w-1;j>0;--j)row[j-1]=std::max(row[j-1],row[j]-1);}\n    for(int j=0;j<w;++j){\n\
    \        for(int i=1;i<h;++i)reach[i][j]=std::max(reach[i][j],reach[i-1][j]-1);\n\
    \        for(int i=h-1;i>0;--i)reach[i-1][j]=std::max(reach[i-1][j],reach[i][j]-1);\n\
    \    }\n    for(int i=0;i<h;++i)for(int j=0;j<w;++j){if(g[i][j]!='.'&&g[i][j]!='#')throw\
    \ std::invalid_argument(\"floor\");if(reach[i][j]>=0)g[i][j]='.';}\n    return\
    \ g;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DiamondWallErasure.hpp
  requiredBy:
  - tests/sequence_grid2_03_samples.cpp
  - tests/sequence_grid2_03.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiamondWallErasure.hpp
layout: document
title: "\u8907\u6570\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u7403\u306B\u3088\
  \u308B\u30BB\u30EB\u306E\u4E00\u62EC\u524A\u9664"
---

壁と床の盤で、指定中心からマンハッタン半径以内の壁をすべて消す。複数の消去を重ねた最終盤面を求める。既存の壁は消去を遮らない。

## API

`diamond_wall_erasure(g,brushes)`。盤は床 `.`・壁 `#`、各 `DiamondBrush{center,radius}` の半径は非負 int。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DiamondWallErasure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((diamond_wall_erasure({"###","###"},{{{0,1},1}})==Bits{"...","#.#"}));
}
~~~
{% endraw %}

## 正当性

各中心の影響を $r-|i-x|-|j-y|$ と置く。全中心の最大値を計算すれば、非負のセルが消去対象。横を左右に、続いて縦を上下に一歩につき1を引いて伝播すると、マンハッタン距離の分離性により正確な最大値が得られる。

## 計算量・制約

中心数 $B$ として時間 $O(HW+B)$、領域 $O(HW)$（幅0は形状検査 $O(H)$）。
