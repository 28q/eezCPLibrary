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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinesweeperRevealPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinesweeperRevealPlan.hpp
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinesweeperRevealPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinesweeperRevealPlan.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\n//\
    \ Known board: '1' is a mine. Starting entirely hidden, reveal all safe cells\
    \ in minimum clicks.\ninline std::vector<Cell> minesweeper_reveal_plan(const Bits&\
    \ mines){\n    auto [h,w]=detail::bits(mines);std::vector<char> zero(h*w),revealed(h*w);std::vector<Cell>\
    \ clicks;\n    auto around=[&](int r,int c,auto f){for(int i=std::max(0,r-1);i<=std::min(h-1,r+1);++i)for(int\
    \ j=std::max(0,c-1);j<=std::min(w-1,c+1);++j)f(i,j);};\n    for(int i=0;i<h;++i)for(int\
    \ j=0;j<w;++j)if(mines[i][j]=='0'){bool ok=true;around(i,j,[&](int r,int c){if(mines[r][c]=='1')ok=false;});zero[i*w+j]=ok;}\n\
    \    for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(zero[i*w+j]&&!revealed[i*w+j]){clicks.push_back({i,j});std::vector<Cell>\
    \ q{{i,j}};revealed[i*w+j]=1;\n        for(std::size_t k=0;k<q.size();++k)around(q[k].r,q[k].c,[&](int\
    \ r,int c){auto u=r*w+c;if(revealed[u])return;revealed[u]=1;if(zero[u])q.push_back({r,c});});}\n\
    \    for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(mines[i][j]=='0'&&!revealed[i*w+j])clicks.push_back({i,j});\n\
    \    return clicks;\n}\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinesweeperRevealPlan.hpp
  requiredBy:
  - tests/sequence_grid_03.cpp
  timestamp: '2026-12-25 01:57:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinesweeperRevealPlan.hpp
layout: document
title: "\u969C\u5BB3\u7269\u306B\u96A3\u63A5\u3057\u306A\u3044\u30BB\u30EB\u306E\u518D\
  \u5E30\u958B\u793A\u3067\u5168\u5B89\u5168\u30BB\u30EB\u3092\u8986\u3046\u6700\u5C11\
  \u59CB\u70B9\u6570"
---

地雷の位置が既知の盤面に対し、地雷を押さずにすべての安全セルを開く最小クリック列を求める。周囲八マスに地雷がないセルを開くと、その八近傍が再帰的に開く。

## API

`minesweeper_reveal_plan(mines)`（名前空間 `eez::daily::board`）

`1` が地雷、`0` が安全。`vector<Cell>` に開始時に全セルを隠した状態からの最短クリック列を返す。地雷の推測や未知盤面の攻略ではない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MinesweeperRevealPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=minesweeper_reveal_plan({"000","000"});
    assert(p.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

周囲に地雷のないセルの八連結成分は一クリックで全体と境界の数字を開く。離れた零成分は他から自動で開かないので各成分に少なくとも一回必要。いずれの零成分にも接しない安全な数字セルは自身を一度クリックする以外にない。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
