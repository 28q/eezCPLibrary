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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingAxisMaze.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingAxisMaze.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingAxisMaze.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingAxisMaze.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingAxisMaze.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"detail/board_maze_cells.inc\"\
    \nnamespace eez::daily::board {\ninline std::optional<std::vector<Cell>> alternating_axis_maze(const\
    \ Bits& g,Cell start,Cell goal){\n    detail::MazeCells m(g);int s=m.open(start),t=m.open(goal);\n\
    \    if(m.cells.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()/2))throw\
    \ std::length_error(\"too many states\");\n    int n=static_cast<int>(m.cells.size());std::vector<int>\
    \ prev(2*n,-2),q{s*2,s*2+1};\n    prev[s*2]=prev[s*2+1]=-1;\n    for(std::size_t\
    \ i=0;i<q.size();++i){\n        int state=q[i],v=state/2;\n        if(v==t){std::vector<Cell>\
    \ path;for(int p=state;p>=0;p=prev[p])path.push_back(m.cells[p/2]);\n        \
    \    std::reverse(path.begin(),path.end());return path;}\n        for(int d=(state&1);d<4;d+=2){int\
    \ u=m.to[v][d];if(u<0)continue;int next=2*u+1-(state&1);\n            if(prev[next]==-2){prev[next]=state;q.push_back(next);}}\n\
    \    }\n    return std::nullopt;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingAxisMaze.hpp
  requiredBy:
  - tests/sequence_grid2_03_samples.cpp
  - tests/sequence_grid2_03.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingAxisMaze.hpp
layout: document
title: "\u7E26\u3068\u6A2A\u306E\u79FB\u52D5\u3092\u4EA4\u4E92\u306B\u884C\u3046\u6700\
  \u77ED\u8DEF"
---

壁付き格子で縦移動と横移動を厳密に交互に行う。最初はどちらでもよい場合に、指定点間の最短経路を求める。

## API

`alternating_axis_maze(g,start,goal)`。床 `.`、壁 `#`。始点と終点を含むセル列を返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingAxisMaze.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=alternating_axis_maze({"...","..."},{0,0},{1,2});
    assert(p&&p->size()==4);
}
~~~
{% endraw %}

## 正当性

状態に次に使う軸を加え、実際にその軸で1マス進んだら状態の軸を反転する。合法経路と拡張グラフ上の経路が対応する。両方の初期軸から同時にBFSすると初期の選択も最適化される。

## 計算量・制約

時間・領域 $O(HW)$。床数は $2^{30}-1$ 以下。
