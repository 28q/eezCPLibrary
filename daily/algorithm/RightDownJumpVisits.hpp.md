---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_02.cpp
    title: tests/sequence_grid2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RightDownJumpVisits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightDownJumpVisits.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RightDownJumpVisits.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RightDownJumpVisits.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightDownJumpVisits.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <functional>\n\
    namespace eez::daily::board {\ninline int right_down_jump_visits(const Matrix&\
    \ g){\n    auto [h,w]=detail::shape(g);if(!h||!w)throw std::invalid_argument(\"\
    empty\");\n    using Hit=std::pair<int,int>;\n    using Queue=std::priority_queue<Hit,std::vector<Hit>,std::greater<Hit>>;\n\
    \    std::vector<Queue> cols(w);int result=-1;\n    for(int r=0;r<h;++r){\n  \
    \      Queue row;\n        for(int c=0;c<w;++c){\n            int step=g[r][c];if(step<0)throw\
    \ std::invalid_argument(\"negative jump\");\n            while(!row.empty()&&row.top().second<c)row.pop();\n\
    \            while(!cols[c].empty()&&cols[c].top().second<r)cols[c].pop();\n \
    \           int d=(!r&&!c)?1:-1;\n            if(!row.empty())d=row.top().first+1;\n\
    \            if(!cols[c].empty())d=d<0?cols[c].top().first+1:std::min(d,cols[c].top().first+1);\n\
    \            if(d>=0&&step){\n                row.emplace(d,c+std::min(step,w-1-c));cols[c].emplace(d,r+std::min(step,h-1-r));\n\
    \            }\n            result=d;\n        }\n    }\n    return result;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RightDownJumpVisits.hpp
  requiredBy:
  - tests/sequence_grid2_02.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RightDownJumpVisits.hpp
layout: document
title: "\u30BB\u30EB\u5024\u4EE5\u4E0B\u306E\u53F3\u30FB\u4E0B\u65B9\u5411\u79FB\u52D5\
  \u306B\u3088\u308B\u6700\u5C11\u8A2A\u554F\u30BB\u30EB\u6570"
---

非負整数の盤で各セルからその値以下の正の距離だけ右または下へ跳べる。左上から右下へ着くまでの最少訪問数を求める。

## API

`right_down_jump_visits(g)`。非空長方形、非負の32ビット整数。開始セルは1回と数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RightDownJumpVisits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(right_down_jump_visits({{2,0,1},{0,0,0}})==3);
}
~~~
{% endraw %}

## 正当性

行優先順では右跳びと下跳びの出発点は必ず先に処理される。行と列の候補を距離優先ヒープに入れ、到達可能な上限を過ぎた先頭を削除する。残る有効な最短候補に1を足せばよい。

## 計算量・制約

セル数 $N=HW$ として時間 $O(N\log N)$、領域 $O(N)$。飛距離に比例する列挙は行わない。
