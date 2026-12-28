---
title: 三袋の異色要素を二個ずつ組み、積の総和を最大化する
documentation_of: ../../daily/algorithm/TricolorProductPairPacking.hpp
---

三つの袋に非負の値が入っている。別の袋の品を一つずつ組ませると両者の積を得る。未使用品があってよい。 品を再利用せずに達成できる総得点の最大値を返す。

## API

`tricolor_product_pair_packing(bags)`。各袋200個以下、価値 $10^6$ 以下。

~~~cpp
#include "daily/algorithm/TricolorProductPairPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::vector<std::uint32_t>,3>a; a[0]={3};a[1]={5};a[2]={4};assert(tricolor_product_pair_packing(a)==20);
}
~~~

## 正当性と計算量

各袋は降順にし、先頭から選ぶ三通りの組のいずれかでDPする。この正規形は交換で得られる：最大の未使用値 $x$ の相方が別袋の先頭 $y$ でなければ、$y$ と現在の相方を交換する。$y$ の元の相方は $x$ 以下なので積和が減らない。最大値が未使用なら同色の使用品と交換でき、同色が一つも使われないなら残る二袋だけを処理する。

時間・空間 $O((R+1)(G+1)(B+1))$。各袋が空の場合もある。
