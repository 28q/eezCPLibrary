---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_02.cpp
    title: tests/sequence_grid_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OthelloOneMove.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OthelloOneMove.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OthelloOneMove.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OthelloOneMove.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ OthelloMove{Cell placed;std::vector<Cell> flips;};\n// '.' empty, 'B' black,\
    \ 'W' white. Exactly one legal Reversi placement; pass not counted.\ninline std::optional<OthelloMove>\
    \ othello_one_move(const Bits& p,const Bits& q,char player){\n    if(player!='B'&&player!='W')throw\
    \ std::invalid_argument(\"invalid player\");\n    auto [h,w]=detail::shape(p);if(detail::shape(q)!=detail::Shape{h,w})return\
    \ {};\n    char other=player=='B'?'W':'B';int changed=0;Cell pos{-1,-1};int placed=0;\n\
    \    for(int i=0;i<h;++i)for(int j=0;j<w;++j){char a=p[i][j],b=q[i][j];auto valid=[](char\
    \ c){return c=='.'||c=='B'||c=='W';};if(!valid(a)||!valid(b))throw std::invalid_argument(\"\
    invalid disc\");}\n    for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(p[i][j]!=q[i][j]){\n\
    \        if(q[i][j]!=player)return {};\n        if(p[i][j]=='.'){pos={i,j};++placed;}else\
    \ ++changed;}\n    if(placed!=1)return {};\n    OthelloMove out{pos,{}};\n   \
    \ for(int di=-1;di<=1;++di)for(int dj=-1;dj<=1;++dj)if(di||dj){\n        int i=pos.r+di,j=pos.c+dj;std::vector<Cell>\
    \ ray;auto in=[&](){return i>=0&&j>=0&&i<h&&j<w;};\n        while(in()&&p[i][j]==other){ray.push_back({i,j});i+=di;j+=dj;}\n\
    \        if(!in()||p[i][j]!=player)continue;\n        for(auto c:ray){if(q[c.r][c.c]!=player)return\
    \ {};out.flips.push_back(c);}\n    }\n    if(out.flips.empty()||static_cast<int>(out.flips.size())!=changed)return\
    \ {};\n    return out;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OthelloOneMove.hpp
  requiredBy:
  - tests/sequence_grid_02.cpp
  timestamp: '2026-12-25 01:52:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OthelloOneMove.hpp
layout: document
title: "\u30AA\u30BB\u30ED\u306E\u4E00\u624B\u3067\u76EE\u6A19\u76E4\u9762\u3092\u4F5C\
  \u308C\u308B\u304B\u5224\u5B9A\u3059\u308B"
---

空白・黒石・白石からなる長方形盤面 $P,Q$ と手番に対し、オセロの合法な着手ちょうど一回で $P$ が $Q$ になるかを判定する。

## API

`othello_one_move(p,q,player)`（名前空間 `eez::daily::board`）

`p,q` は文字列の配列。`.` は空白、`B,W` は黒・白。`player` は `B` または `W`。`optional<OthelloMove>` の `placed` と `flips` が着手と返る全石。パスは含まず、反転が一つもない着手は不可能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OthelloOneMove.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=othello_one_move({"BWW."},{"BBBB"},'B');
    assert(p && p->placed.c==3 && p->flips.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

新たに埋まる空白が一つでなければならず、ここが着点に決まる。そこから八方向に、相手石の非空連続列が自石で閉じる射線にある石だけがすべて返る。必要な差分がこの集合とちょうど一致することを確認する。

## 計算量と契約

時間 $O(HW)$、着点からの八射線をまとめた追加空間 $O(H+W)$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
