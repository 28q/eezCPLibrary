---
title: 二列の絶対差 D 以下の添字対における和の最大値
documentation_of: ../../daily/algorithm/BestNearbyBagTrade.hpp
---

別々の二袋から一つずつ選ぶ。選んだ値の絶対差は $D$ 以下でなければならない。 二品の和が最大となる元の添字とその和を返す。

## API

`best_nearby_bag_trade(a,b,d)` は二つの整数列（絶対値が $2^{62}-1$ 以下）と非負64ビット上限から最適な添字と64ビット和を返す。不可能は `nullopt`。

~~~cpp
#include "daily/algorithm/BestNearbyBagTrade.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t> a{6,13},b{7,10}; auto z=best_nearby_bag_trade(a,b,3); assert(z && z->sum==23 && z->left==1);
}
~~~

## 正当性と計算量

左の候補 $x$ を固定すると、右の値は $[x-D,x+D]$ に限られる。そのうち最大の値が最適である。右の袋を整列し上端以下の最後の候補を調べ、下端も満たせば比較する。

長さ $N,M$ に対して時間 $O((M+N)\log(M+2))$、空間 $O(M)$。
