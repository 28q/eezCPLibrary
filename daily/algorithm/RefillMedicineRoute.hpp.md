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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RefillMedicineRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RefillMedicineRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RefillMedicineRoute.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RefillMedicineRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RefillMedicineRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"detail/board_maze_cells.inc\"\
    \nnamespace eez::daily::board {\nstruct BoardMedicine {Cell cell;int energy;};\n\
    inline bool refill_medicine_route(const Bits& g,Cell start,Cell goal,const std::vector<BoardMedicine>&\
    \ drugs){\n    detail::MazeCells m(g);int s=m.open(start),t=m.open(goal);\n  \
    \  int n=static_cast<int>(m.cells.size());\n    std::vector<int> energy(n,-1);\n\
    \    for(auto [c,e]:drugs){\n        int v=m.open(c);if(e<0)throw std::invalid_argument(\"\
    negative medicine\");energy[v]=std::max(energy[v],e);\n    }\n    std::vector<int>\
    \ active(1,s),visited(n,-1),dist(n),q;\n    std::vector<char> used(n);used[s]=1;\n\
    \    for(std::size_t a=0;a<active.size();++a){\n        int x=active[a];q.assign(1,x);visited[x]=x;dist[x]=0;\n\
    \        for(std::size_t i=0;i<q.size();++i){\n            int v=q[i];if(v==t)return\
    \ true;\n            if(!used[v]&&energy[v]>=0){used[v]=1;active.push_back(v);}\n\
    \            if(dist[v]>=energy[x])continue;\n            for(int u:m.to[v])if(u>=0&&visited[u]!=x){visited[u]=x;dist[u]=dist[v]+1;q.push_back(u);}\n\
    \        }\n    }\n    return false;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RefillMedicineRoute.hpp
  requiredBy:
  - tests/sequence_grid2_01_samples.cpp
  - tests/sequence_grid2_01.cpp
  timestamp: '2026-12-27 01:46:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RefillMedicineRoute.hpp
layout: document
title: "\u5730\u70B9\u3054\u3068\u306E\u6B8B\u79FB\u52D5\u6570\u306E\u4E00\u5EA6\u9650\
  \u308A\u306E\u7F6E\u63DB\u306B\u3088\u308B\u683C\u5B50\u5230\u9054\u5224\u5B9A"
---

障害物付き格子と、指定セルで高々一度ずつ残量を指定値に置換できる操作群が与えられる。初期残量は 0、隣接移動の費用は 1。同じセルに複数の操作があってよい。 指定終点への到達可否を返す。

## API

`refill_medicine_route(g,start,goal,drugs)`。各薬は `BoardMedicine{cell,energy}`。床 `.`、壁 `#`。始終点一致なら真。同じ床に複数の薬を置いてもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RefillMedicineRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(refill_medicine_route({"...."},{0,0},{0,3},{{{0,0},1},{{0,1},2}}));
}
~~~
{% endraw %}

## 正当性

各薬を頂点とし、回復後のエネルギーで次の薬に歩ければ有向辺を張る。実際の移動はこの道になる。逆に歩道から閉路を除いた単純路を使えば各薬は一度しか使わない。同一地点では最大量への補充で常に支配できる。

## 計算量・制約

薬の置かれた相異なるセル数を $K$、薬の総数を $M$ として時間 $O((K+1)HW+M)$、領域 $O(HW)$。エネルギーは非負の int。
