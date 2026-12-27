---
title: 各ジャンルの初購入に加点がある買い物の満足度を最大にする
documentation_of: ../../daily/algorithm/FirstGenreShoppingReward.hpp
---

商品には価格、満足度、ジャンルがあり、予算内で各商品を1回まで買える。購入した各ジャンルについて一度ずつ共通ボーナス $K$ を得る。 得られる最大満足度を求める。

## API

`first_genre_shopping_reward(items,budget,bonus)`。商品は `GenrePurchase{price,value,genre}`。予算100万以下、品数100万以下、価格は正。

~~~cpp
#include "daily/algorithm/FirstGenreShoppingReward.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<GenrePurchase> x{ {2,2,1},{2,3,1},{2,1,2} }; assert(first_genre_shopping_reward(x,4,4)==12);
}
~~~

## 正当性と計算量

同ジャンルをまとめ、ジャンル開始時の表を $D$、このジャンルを既に購入した表を $E$ とする。各商品の採用は初回なら $D$ に価値とボーナス、それ以外は $E$ に価値だけを足す。予算を降順に走査するので同じ商品を2度選ばない。ジャンル終了時に両方の最大を次の表とする。

商品数 $N$・予算 $B$ に対し時間 $O(N\log N+NB)$、空間 $O(N+B)$。
