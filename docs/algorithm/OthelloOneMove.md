---
title: オセロの一手で目標盤面を作れるか判定する
documentation_of: ../../daily/algorithm/OthelloOneMove.hpp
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
