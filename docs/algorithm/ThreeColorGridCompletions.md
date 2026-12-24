---
title: 既知色を保つ三色格子彩色を数える
documentation_of: ../../daily/algorithm/ThreeColorGridCompletions.hpp
---

一部が 0,1,2 で塗られた格子の残りを三色で埋め、上下左右の隣同士が異色になる完成盤面の個数を、指定した正整数の法で求める。

## API

`three_color_grid_completions(p,mod,width_limit=6)`（名前空間 `eez::daily::board`）

`.` が未定セル。`GridColorCount{within_width,count}`。短辺上限は $0$～$8$。上限超過は未計算であり、解なしの意味ではない。空盤面に対する完成は一通り。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeColorGridCompletions.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=three_color_grid_completions({"..",".."},1000);
    assert(r.within_width && r.count==18);
}
~~~
{% endraw %}

## 判定の根拠

短辺の一列について隣り合う相異なる色列だけ列挙する。隣の二列は各位置の色が異なるときに限り接続できる。手掛かりに合う列状態だけで DP を進めれば各完成形はちょうど一度ずつ数えられる。

## 計算量と契約

短辺 $S$、長辺 $L$、列状態数 $P=3\cdot2^{S-1}$、接続対数 $E$。時間 $O(SP^2+L(SP+E))$、空間 $O(SP+E)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
