---
title: 共通在庫で二種類の料理を合わせて何皿作れるか求める
documentation_of: ../../daily/algorithm/JointStockTwoRecipes.hpp
---

各材料の在庫と、料理 A・B を 1 皿作るための必要量が与えられる。材料は購入・交換できない。 在庫の範囲で二種類合計の皿数が最大となる A と B の皿数を返す。

## API

`two_recipe_stock(stock,a,b)` の結果は `optional<(Aの皿数,Bの皿数)>`。材料不要の料理があれば上限がないので `nullopt`。全配列は同じ長さ、値は非負32ビット。各料理単独の可能数の小さい方が現実的な範囲の入力向け。

~~~cpp
#include "daily/algorithm/JointStockTwoRecipes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> s{9,9},a{4,1},b{1,4}; auto p=two_recipe_stock(s,a,b); assert(p && p->first+p->second==3);
}
~~~

## 正当性と計算量

単独で作れる皿数が少ない側を全列挙する。一方の皿数を固定すると残りの材料量は一意で、もう一方は各必要材料で在庫を割った整数商の最小まで作れる。各場合の最大が全体の最大。

材料数 $D$、単独可能皿数の小さい方を $C$ として時間 $O(D(C+1))$、追加空間 $O(1)$。
