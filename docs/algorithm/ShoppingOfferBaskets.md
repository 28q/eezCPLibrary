---
title: 成分別目標量に一致させる無制限ベクトル選択の最小費用
documentation_of: ../../daily/algorithm/ShoppingOfferBaskets.hpp
---

商品には定価がある。同時に決まった個数ずつをまとめて買える詰め合わせが複数あり、どれも何度でも使える。指定数を超えて買うことはできない。 全商品の必要数ちょうどをそろえる最少費用を求める。

## API

`shopping_offer_baskets(unit,needs,offers,state_limit=2000000)`。価格・個数は非負32ビット。各 `BasketOffer{quantities,price}` の次元は商品数と同一。状態数上限超は `length_error`。

~~~cpp
#include "daily/algorithm/ShoppingOfferBaskets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> price{2,5},need{3,2}; std::vector<BasketOffer> o{ { {3,0},5},{ {1,2},10} }; assert(shopping_offer_baskets(price,need,o)==14);
}
~~~

## 正当性と計算量

購入個数の各成分を基数 $need_i+1$ として一つの添字にまとめる。各状態の定価購入費を初期値とし、どの数量も超さない詰め合わせを一つ引いた状態から緩和する。少なくとも一品を含む詰め合わせなら前状態の添字が小さく、何度使う場合も昇順DPで計算できる。

商品数 $D$、詰め合わせ数 $F$、状態数 $S=\prod_i(need_i+1)$ に対し時間 $O((D+1)(F+1)S)$、補助空間 $O(S+D+F)$。
