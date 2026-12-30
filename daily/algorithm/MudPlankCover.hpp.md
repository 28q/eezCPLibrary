---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MudPlankCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MudPlankCover.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MudPlankCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MudPlankCover.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\n#include \"../graph/BipartiteMatching.hpp\"\
    \nnamespace eez::daily::board {\nstruct MudPlank{Cell from,to;}; // inclusive\
    \ endpoints\n// Cover precisely all '1' cells by horizontal or vertical full segments.\
    \ Crossings are allowed.\ninline std::vector<MudPlank> mud_plank_cover(const Bits&\
    \ mud){\n    auto [h,w]=detail::bits(mud);std::vector<MudPlank> hr,vc;std::vector<int>\
    \ horizontal(h*w,-1);\n    for(int i=0;i<h;++i)for(int j=0;j<w;){if(mud[i][j]=='0'){++j;continue;}int\
    \ k=j,id=static_cast<int>(hr.size());while(j<w&&mud[i][j]=='1')horizontal[i*w+j++]=id;hr.push_back({{i,k},{i,j-1}});}\n\
    \    std::vector<std::pair<int,int>> e;for(int j=0;j<w;++j)for(int i=0;i<h;){if(mud[i][j]=='0'){++i;continue;}int\
    \ k=i,id=static_cast<int>(vc.size());while(i<h&&mud[i][j]=='1'){e.emplace_back(horizontal[i*w+j],id);++i;}vc.push_back({{k,j},{i-1,j}});}\n\
    \    auto m=eez::daily::bipartite_matching(static_cast<int>(hr.size()),static_cast<int>(vc.size()),e);std::vector<MudPlank>\
    \ r;\n    for(int i:m.left_cover)r.push_back(hr[i]);\n    for(int j:m.right_cover)r.push_back(vc[j]);\n\
    \    return r;\n}\n}\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: daily/algorithm/MudPlankCover.hpp
  requiredBy:
  - tests/sequence_grid_03.cpp
  timestamp: '2026-12-25 01:57:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MudPlankCover.hpp
layout: document
title: "\u4E8C\u50241\u30BB\u30EB\u3092\u8986\u3046\u6700\u5C11\u6C34\u5E73\u30FB\u5782\
  \u76F4\u533A\u9593\u6570"
---

二値盤面に対し、1 のセルだけを通る水平または垂直な直線状の板を置き、すべての 1 を覆う最少枚数を求める。板同士は交差してよい。

## API

`mud_plank_cover(mud)`（名前空間 `eez::daily::board`）

`vector<MudPlank>` で最小解を返す。各板の `from,to` は**両端を含む**セル座標。0 のセルや盤外には出ない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MudPlankCover.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=mud_plank_cover({"010","111","010"});
    assert(p.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

どの板も同一直線上の 1 の最大連続区間まで延ばしてよい。横区間と縦区間を二部グラフの頂点、各 1 セルに対応する交差を辺とすると、板集合が全セルを覆うことと頂点被覆であることが同値。最小頂点被覆から選んだ実区間を復元する。

## 計算量と契約

1 の数 $M$、最大連続区間の総数 $V$ として時間 $O(HW+M\sqrt V)$、空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
