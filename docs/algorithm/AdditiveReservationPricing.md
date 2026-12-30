---
title: 値 c 加算後の閾値 B[i]+c を持つ価格別収益の最大化
documentation_of: ../../daily/algorithm/AdditiveReservationPricing.hpp
---

各整数 B[i] と加算量 c が与えられる。価格 p を一つ選び、B[i]+c≥p となる要素の個数に p を掛けた値を最大化する。各 c について最大値と価格・選択数を求める。

## API

`eez::daily::AdditiveReservationPricing(motivation)`

offer(item) は revenue, price, buyers を返す。 意欲・商品価値は非負の int。在庫制限はない。買い手が 0 人なら全て 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$ 時間・$O(N)$ 空間、商品ごとに $O(\log N)$ 時間。

## 使用例

~~~cpp
#include "daily/algorithm/AdditiveReservationPricing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    AdditiveReservationPricing q({1,3,8}); auto p=q.offer(3); assert(p.revenue==12 && p.price*p.buyers==12);
}
~~~

## 成立する理由

購入上限のいずれかに価格を合わせれば最大を達成できる。客を降順にして同じ意欲をまとめると、候補売上は人数 $j$ の一次式 $jc+jB_j$。傾き順に包絡線を作り、整数 $c$ での切替点を二分探索する。

**関連問題：** [ABC289G](https://atcoder.jp/contests/abc289/tasks/abc289_g)
