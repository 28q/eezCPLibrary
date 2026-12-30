---
title: 固定半径の一括減算で全点の値を0以下にする最小回数
documentation_of: ../../daily/algorithm/OrderedRadiusAttackPlan.hpp
---

数直線上の各点の正の初期値と定数 R が与えられる。任意の中心から距離 R 以下の全点の値を指定の同じ量だけ減らす操作で、全点を0以下にする最小回数を求める。

## API

`eez::daily::ordered_radius_attack_plan(points,radius,damage)`

最少回数 `attacks` と中心ごとの圧縮攻撃列 `batches`。 各点は `{座標,体力}`。座標の重複可。体力・半径は非負、ダメージは正。違反は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間・$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedRadiusAttackPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=ordered_radius_attack_plan({ {1,3},{3,5},{8,1} },1,2);
    assert(x.attacks==4);
}
~~~

## 成立する理由

最左の生存点 $x$ を倒すのに不足する回数の攻撃は不可欠。その点に届く攻撃を $x+R$ まで右に動かしても右側の効力は減らず、左側には生存点がない。有効範囲の右端の昇順に期限を管理して左から繰り返す。

**関連問題：** [ABC153 F](https://atcoder.jp/contests/abc153/tasks/abc153_f)
