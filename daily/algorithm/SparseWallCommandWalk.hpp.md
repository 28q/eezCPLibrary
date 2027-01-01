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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SparseWallCommandWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseWallCommandWalk.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SparseWallCommandWalk.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseWallCommandWalk.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseWallCommandWalk.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <iterator>\n\
    namespace eez::daily::board {\nstruct WallWalkCommand{char direction;int steps;};\n\
    inline std::vector<Cell> sparse_wall_command_walk(int h,int w,const std::vector<Cell>&\
    \ walls,Cell start,const std::vector<WallWalkCommand>& commands){\n    auto valid=[&](Cell\
    \ p){return p.r>=0&&p.r<h&&p.c>=0&&p.c<w;};\n    if(!valid(start))throw std::invalid_argument(\"\
    start\");\n    std::map<int,std::vector<int>> rows,cols;\n    for(auto p:walls){if(!valid(p)||p==start)throw\
    \ std::invalid_argument(\"wall\");rows[p.r].push_back(p.c);cols[p.c].push_back(p.r);}\n\
    \    for(auto& [_,v]:rows)std::sort(v.begin(),v.end());\n    for(auto& [_,v]:cols)std::sort(v.begin(),v.end());\n\
    \    Cell p=start;std::vector<Cell> out;\n    for(auto [d,s]:commands){\n    \
    \    if(s<0||(d!='U'&&d!='D'&&d!='L'&&d!='R'))throw std::invalid_argument(\"command\"\
    );\n        bool horiz=d=='L'||d=='R',next=d=='R'||d=='D';\n        int& x=horiz?p.c:p.r;int\
    \ lim=horiz?w:h;const auto& mp=horiz?rows:cols;auto line=mp.find(horiz?p.r:p.c);\n\
    \        int wall=next?lim:-1;\n        if(line!=mp.end()){\n            auto&\
    \ v=line->second;auto it=std::lower_bound(v.begin(),v.end(),x);\n            if(next&&it!=v.end())wall=*it;\n\
    \            if(!next&&it!=v.begin())wall=*std::prev(it);\n        }\n       \
    \ if(next)x+=std::min(s,wall-x-1);else x-=std::min(s,x-(wall+1));\n        out.push_back(p);\n\
    \    }\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SparseWallCommandWalk.hpp
  requiredBy:
  - tests/sequence_grid2_03_samples.cpp
  - tests/sequence_grid2_03.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SparseWallCommandWalk.hpp
layout: document
title: "\u758E\u306A\u969C\u5BB3\u7269\u4ED8\u304D\u5DE8\u5927\u683C\u5B50\u306E\u65B9\
  \u5411\u6307\u5B9A\u79FB\u52D5\u30AF\u30A8\u30EA"
---

巨大な長方形の盤、壁の座標列、初期位置が与えられる。各コマンドで指定方向に指定歩数まで進み、壁・盤端直前で止まる。各コマンド後の座標を求める。

## API

`sparse_wall_command_walk(h,w,walls,start,commands)`。`WallWalkCommand{direction,steps}` は URDL と非負 int。壁の重複を許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseWallCommandWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=sparse_wall_command_walk(4,9,{{0,6}},{0,1},{{'R',20},{'D',1}});
    assert((p==std::vector<Cell>{{0,5},{1,5}}));
}
~~~
{% endraw %}

## 正当性

横移動では同じ行、縦移動では同じ列の壁しか最初の衝突になれない。整列した壁リストで直前または直後を二分探索し、そこまでの空き距離と指示歩数の小さい方だけ移動する。

## 計算量・制約

壁数 $M$、指示数 $Q$ に対し時間 $O((M+Q)\log(M+2))$、領域 $O(M+Q)$。
