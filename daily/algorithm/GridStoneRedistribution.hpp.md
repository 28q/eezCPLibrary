---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/optimization/RectangularAssignment.hpp
    title: "\u9577\u65B9\u5F62\u306E\u6700\u5C0F\u8CBB\u7528\u5272\u5F53"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GridStoneRedistribution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GridStoneRedistribution.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GridStoneRedistribution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GridStoneRedistribution.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"../optimization/RectangularAssignment.hpp\"\
    \nnamespace eez::daily::board {\nenum class StoneVerdict{solved,impossible,unit_limit};\n\
    struct StonePlan{StoneVerdict verdict;std::int64_t steps;std::vector<std::pair<Cell,Cell>>\
    \ routes;};\n// Move one available stone to a 4-neighbour. Costs are unit and\
    \ there are no walls.\ninline StonePlan grid_stone_redistribution(const Matrix&\
    \ p,const Matrix& q,int unit_limit=128){\n    if(unit_limit<0||unit_limit>2000)throw\
    \ std::invalid_argument(\"unit_limit outside [0,2000]\");\n    auto [h,w]=detail::shape(p);if(detail::shape(q)!=detail::Shape{h,w})return\
    \ {StoneVerdict::impossible,0,{}};\n    std::int64_t plus=0,minus=0;for(int i=0;i<h;++i)for(int\
    \ j=0;j<w;++j){if(p[i][j]<0||q[i][j]<0)throw std::invalid_argument(\"negative\
    \ stock\");\n        auto d=std::int64_t(p[i][j])-q[i][j];if(d>0)plus+=d;else\
    \ minus-=d;}\n    if(plus!=minus)return {StoneVerdict::impossible,0,{}};\n   \
    \ if(plus>unit_limit)return {StoneVerdict::unit_limit,0,{}};\n    int k=static_cast<int>(plus);std::vector<Cell>a,b;for(int\
    \ i=0;i<h;++i)for(int j=0;j<w;++j){int d=p[i][j]-q[i][j];if(d>0)a.insert(a.end(),d,Cell{i,j});else\
    \ b.insert(b.end(),-d,Cell{i,j});}\n    std::vector<std::vector<std::int64_t>>\
    \ cost(k,std::vector<std::int64_t>(k));\n    for(int i=0;i<k;++i)for(int j=0;j<k;++j)cost[i][j]=std::int64_t(std::abs(a[i].r-b[j].r))+std::abs(a[i].c-b[j].c);\n\
    \    auto x=eez::daily::rectangular_assignment(cost);StonePlan plan{StoneVerdict::solved,x.cost,{}};\n\
    \    for(int i=0;i<k;++i)plan.routes.emplace_back(a[i],b[x.column[i]]);\n    return\
    \ plan;\n}\n}\n"
  dependsOn:
  - daily/optimization/RectangularAssignment.hpp
  isVerificationFile: false
  path: daily/algorithm/GridStoneRedistribution.hpp
  requiredBy:
  - tests/sequence_grid_03.cpp
  timestamp: '2026-12-25 01:57:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GridStoneRedistribution.hpp
layout: document
title: "\u96A3\u63A5\u30BB\u30EB\u9593\u306E\u5358\u4F4D\u79FB\u9001\u306B\u3088\u308B\
  \u4E8C\u975E\u8CA0\u6574\u6570\u884C\u5217\u4E00\u81F4\u306E\u6700\u5C0F\u8CBB\u7528"
---

非負整数盤面 $P,Q$ に対し、一回に一個の石を上下左右の隣接セルへ運んで $P$ を $Q$ にする最少移動回数を求める。壁や容量制限はない。

## API

`grid_stone_redistribution(p,q,unit_limit=128)`（名前空間 `eez::daily::board`）

`StonePlan` の `verdict,steps,routes`。`routes` の一対は一個の余った石を対応する不足セルまで任意のマンハッタン最短路で運ぶ意味。総数不一致は `impossible`、余剰個数が上限を超えると `unit_limit`（到達自体は可能）。`unit_limit` は $0$～$2000$。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GridStoneRedistribution.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=grid_stone_redistribution({{2,0},{0,0}},{{0,0},{0,2}});
    assert(p.verdict==StoneVerdict::solved && p.steps==4);
}
~~~
{% endraw %}

## 判定の根拠

どんな移送も余剰から不足への経路群と循環に分解でき、循環は捨ててよい。一個を運ぶ距離の下界はマンハッタン距離。余剰・不足を個数分並べて最小費用割当を解き、割当ごとに最短路を使えば下界を達成する。途中セルの在庫にかかわらず、運搬中の一個をそのまま次へ送れる。

## 計算量と契約

余剰個数を $K$ として時間 $O(HW+K^3)$、追加空間 $O(K^2)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
