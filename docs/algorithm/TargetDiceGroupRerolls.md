---
title: 振り直しを選べる公平なサイコロで、最終の出目頻度の指定分割を最小期待回数で作る
documentation_of: ../../daily/algorithm/TargetDiceGroupRerolls.hpp
---

公平な $M$ 面のサイコロを順に振り、出目を確定すると次へ進む。一度の出目を見て捨て、同じサイコロを振り直してもよい。最後に正の出現回数を並べ替えた列を指定分割に一致させる。 最適な採否選択による総ロール数の期待値を返す。

## API

`target_dice_group_rerolls(faces,parts,state_cap)`。面数1..50、指定正部分の和50以下、項数は面数以下。空目標は0。状態数が上限（既定50万）を超えると例外で打ち切る。

~~~cpp
#include "daily/algorithm/TargetDiceGroupRerolls.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(target_dice_group_rerolls(2,{2})==3.L && target_dice_group_rerolls(3,{1})==1.L);
}
~~~

## 正当性と計算量

出目名は無関係なので現在の頻数をソートして状態とする。目標以下に成分ごとに収まる次状態だけが可能。受理する面集合の確率を $p$、その次状態期待値の条件付き平均を $v$ とすると、最初の受理までを含む期待値は $1/p+v$。良い子から並べて接頭辞を試せば最小を得る。なぜなら最適値より低い子を追加すると改善し、高い子は除くと改善するため。確定個数が増す向きだけで再帰できる。

メモ化した状態数 $T$、面数 $M$ に対し時間 $O(TM^2\log(T+2))$、空間 $O(TM)$。
