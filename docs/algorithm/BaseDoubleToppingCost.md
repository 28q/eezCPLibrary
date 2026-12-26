---
title: 一つのベースと各二口までのトッピングで目標価格に近づける
documentation_of: ../../daily/algorithm/BaseDoubleToppingCost.hpp
---

一つのベースを選び、各トッピングを0・1・2個から選ぶ。総額と目標価格の絶対差を小さくする。同差なら安い方を優先する。 最良の価格、ベースの元添字、各トッピングの個数を返す。

## API

`base_double_topping_cost(bases,extras,target)`。価格は非負32ビット、目標は非負64ビット、トッピング22種類以下。ベースなしは `nullopt`。

~~~cpp
#include "daily/algorithm/BaseDoubleToppingCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> b{1,7},t{3,4}; auto p=base_double_topping_cost(b,t,10); assert(p && p->cost==10);
}
~~~

## 正当性と計算量

トッピングを二つに分けて各半分の3進選択を列挙する。ベースと前半の選択を固定すると、残りは後半の価格和のうち目標との差が最も小さいものを選べばよい。整列した後半を下限検索し、その位置と直前を比較する。

ベース数 $B$、トッピング数 $T$、$L=3^{\lfloor T/2\rfloor},R=3^{\lceil T/2\rceil}$ として時間 $O((BL+R)\log(R+2))$、空間 $O(L+R)$。
