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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleBoxPushMaze.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleBoxPushMaze.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleBoxPushMaze.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleBoxPushMaze.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"detail/board_maze_cells.inc\"\
    \nnamespace eez::daily::board {\n// Minimize box pushes; free player walking is\
    \ implicit between printed push directions.\ninline MazePlan single_box_push_maze(const\
    \ Bits& field,Cell player,Cell box,Cell goal,std::size_t max_states=200000){\n\
    \    detail::MazeCells g(field);int a=g.open(player),b=g.open(box),t=g.open(goal);if(a==b)throw\
    \ std::invalid_argument(\"player overlaps box\");\n    if(b==t)return {MazeVerdict::solved,{}};\n\
    \    if(!max_states)return {MazeVerdict::state_limit,{}};\n    struct Node{int\
    \ p,b;std::size_t parent;int d;};std::vector<Node> q{{a,b,0,-1}};std::map<std::pair<int,int>,std::size_t>\
    \ seen{{{a,b},0}};\n    for(std::size_t k=0;k<q.size();++k){auto cur=q[k];std::vector<char>\
    \ reach(g.cells.size());std::vector<int> walk{cur.p};reach[cur.p]=1;\n       \
    \ for(std::size_t i=0;i<walk.size();++i)for(int y:g.to[walk[i]])if(y>=0&&y!=cur.b&&!reach[y]){reach[y]=1;walk.push_back(y);}\n\
    \        for(int d=0;d<4;++d){int front=g.to[cur.b][d],back=g.to[cur.b][d^2];if(front<0||back<0||!reach[back])continue;\n\
    \            if(front==t){std::string s(1,\"URDL\"[d]);for(std::size_t u=k;q[u].d>=0;u=q[u].parent)s.push_back(\"\
    URDL\"[q[u].d]);std::reverse(s.begin(),s.end());return {MazeVerdict::solved,std::move(s)};}\n\
    \            auto key=std::pair{cur.b,front};if(seen.contains(key))continue;if(q.size()==max_states)return\
    \ {MazeVerdict::state_limit,{}};\n            seen.emplace(key,q.size());q.push_back({cur.b,front,k,d});}\n\
    \    }\n    return {MazeVerdict::impossible,{}};\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleBoxPushMaze.hpp
  requiredBy:
  - tests/sequence_grid_03.cpp
  timestamp: '2026-12-25 01:57:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleBoxPushMaze.hpp
layout: document
title: "\u79FB\u52D5\u4E3B\u4F53\u306B\u3088\u308B\u4E00\u70B9\u306E\u62BC\u3057\u64CD\
  \u4F5C\u306E\u6700\u5C11\u56DE\u6570\uFF08\u5009\u5EAB\u756A\uFF09"
---

壁付き格子で作業者と箱一個の初期位置、および箱の目的地が与えられる。作業者は隣接セルへ歩き、箱の先が空いているときだけ直線に一マス押せる。必要な最小押下回数を求める。

## API

`single_box_push_maze(field,player,box,goal,max_states=200000)`（名前空間 `eez::daily::board`）

盤面は `.` が床、`#` が壁。`MazePlan{verdict,commands}` の `commands` は最短の**箱を押す方向**（`URDL`）で、間に入る歩行は含まない。`solved,impossible,state_limit` を区別。空き床以外の座標や初期の重なりは不正。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleBoxPushMaze.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=single_box_push_maze({"...."},{0,0},{0,1},{0,3});
    assert(p.verdict==MazeVerdict::solved && p.commands=="RR");
}
~~~
{% endraw %}

## 判定の根拠

現在の箱を壁とみなして作業者が歩ける全セルを求める。背後に立てて箱の前が床なら、その向きへの一押しを次の状態とする。押した直後の作業者位置は箱の旧位置。箱位置と作業者位置の組ごとにこの遷移を幅優先探索するため、無料歩行を数えず押下回数だけが最小になる。

## 計算量と契約

床数 $F$ に対し、押し後は作業者が箱の隣なので状態数 $S\le 4F+1$。時間 $O(HW+SF)$、空間 $O(HW+S)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
