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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairedMazeCommands.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedMazeCommands.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedMazeCommands.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairedMazeCommands.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"detail/board_maze_cells.inc\"\
    \nnamespace eez::daily::board {\n// Both walkers receive the SAME compass command;\
    \ each blocked walker stays individually.\ninline MazePlan paired_maze_commands(const\
    \ Bits& field,Cell first,Cell second,std::size_t max_states=500000){\n    detail::MazeCells\
    \ g(field);int a=g.open(first),b=g.open(second);if(a==b)return {MazeVerdict::solved,{}};\n\
    \    if(!max_states)return {MazeVerdict::state_limit,{}};\n    if(a>b)std::swap(a,b);\n\
    \    struct Node{int a,b;std::size_t parent;int d;};std::vector<Node> q{{a,b,0,-1}};std::map<std::pair<int,int>,std::size_t>\
    \ seen{{{a,b},0}};\n    for(std::size_t i=0;i<q.size();++i){auto n=q[i];for(int\
    \ d=0;d<4;++d){\n        int x=g.to[n.a][d],y=g.to[n.b][d];if(x<0)x=n.a;if(y<0)y=n.b;\n\
    \        if(x==y){std::string s(1,\"URDL\"[d]);for(auto k=i;q[k].d>=0;k=q[k].parent)s.push_back(\"\
    URDL\"[q[k].d]);std::reverse(s.begin(),s.end());return {MazeVerdict::solved,std::move(s)};}\n\
    \        if(x>y)std::swap(x,y);\n        auto key=std::pair{x,y};if(seen.contains(key))continue;if(q.size()==max_states)return\
    \ {MazeVerdict::state_limit,{}};\n        seen.emplace(key,q.size());q.push_back({x,y,i,d});\n\
    \    }}\n    return {MazeVerdict::impossible,{}};\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairedMazeCommands.hpp
  requiredBy:
  - tests/sequence_grid_03.cpp
  timestamp: '2026-12-25 01:57:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairedMazeCommands.hpp
layout: document
title: "\u540C\u65B9\u5411\u547D\u4EE4\u306B\u5BFE\u3059\u308B\u4E8C\u3064\u306E\u683C\
  \u5B50\u72B6\u614B\u306E\u6700\u77ED\u5408\u6D41\u547D\u4EE4\u5217"
---

壁付き格子の二点に対し、二人に毎回同じ上下左右の命令を出し、同じセルに到達させる最短命令列を求める。移動先が壁か盤外の人だけがその場に残る。

## API

`paired_maze_commands(field,first,second,max_states=500000)`（名前空間 `eez::daily::board`）

`MazePlan`。`commands` は最短の `URDL` 文字列。到達不能 `impossible` と状態数上限による未判定 `state_limit` を区別する。初期位置の順を入れ替えても同じ問題。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PairedMazeCommands.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=paired_maze_commands({"..."},{0,0},{0,2});
    assert(p.verdict==MazeVerdict::solved && p.commands.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

二人の床セルの非順序対を一状態とする。各命令の結果が一意なので四遷移を幅優先探索すれば、初めて一致する位置に入る経路が最短。二人を交換しても移動規則は不変なので非順序の記録で候補を失わない。

## 計算量と契約

訪問状態数 $S$ は床数 $F$ に対して $O(F^2)$。順序付き辞書を用い、$S\ge2$ で時間 $O(HW+S\log S)$、空間 $O(HW+S)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
