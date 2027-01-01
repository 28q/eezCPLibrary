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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FreeWalkSquareWarp.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FreeWalkSquareWarp.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FreeWalkSquareWarp.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FreeWalkSquareWarp.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FreeWalkSquareWarp.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"detail/board_maze_cells.inc\"\
    \n#include <deque>\nnamespace eez::daily::board {\ninline int free_walk_square_warp(const\
    \ Bits& g,Cell start,Cell goal){\n    detail::MazeCells m(g);int s=m.open(start),t=m.open(goal);\n\
    \    std::vector<int> dist(m.cells.size(),-1);std::vector<char> done(m.cells.size());\n\
    \    std::deque<int> q(1,s);dist[s]=0;\n    while(!q.empty()){\n        int v=q.front();q.pop_front();if(done[v])continue;done[v]=1;if(v==t)break;\n\
    \        auto relax=[&](int u,int c){if(u>=0&&(dist[u]==-1||dist[u]>dist[v]+c)){\n\
    \            dist[u]=dist[v]+c;if(c)q.push_back(u);else q.push_front(u);\n   \
    \     }};\n        for(int u:m.to[v])relax(u,0);\n        auto [r,c]=m.cells[v];\n\
    \        for(int i=std::max(0,r-2);i<=std::min<std::int64_t>(m.h-1,std::int64_t(r)+2);++i)\n\
    \            for(int j=std::max(0,c-2);j<=std::min<std::int64_t>(m.w-1,std::int64_t(c)+2);++j)relax(m.index[i*m.w+j],1);\n\
    \    }\n    return dist[t];\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FreeWalkSquareWarp.hpp
  requiredBy:
  - tests/sequence_grid2_01.cpp
  - tests/sequence_grid2_01_samples.cpp
  timestamp: '2026-12-27 01:46:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FreeWalkSquareWarp.hpp
layout: document
title: "\u56DB\u8FD1\u508D\u8CBB\u7528 0\u30FB\u5468\u56F2 5\xD75 \u3078\u306E\u79FB\
  \u52D5\u8CBB\u7528 1 \u306E\u683C\u5B50\u6700\u77ED\u8DEF"
---

壁付き格子の床で四近傍は無料、縦横の座標差がともに2以内の任意の床へは壁を飛び越えて1回でワープできる。終点までの最小ワープ回数を求める。

## API

`free_walk_square_warp(g,start,goal)`。床 `.`、壁 `#`、両端は床。経路の歩数ではなくワープ回数だけを最小化。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FreeWalkSquareWarp.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(free_walk_square_warp({".#.#."},{0,0},{0,4})==2);
}
~~~
{% endraw %}

## 正当性

通常移動とワープを0辺と1辺に対応させる。0-1 BFSは現在の最小距離の次として距離の同じ候補を先頭に、1大きい候補を末尾に置くので、確定距離が単調になる。

## 計算量・制約

時間・領域 $O(HW)$。1セルからの移動候補は定数個。
