---
title: 単品と二品セットで必要個数を最小費用で買う
documentation_of: ../../daily/algorithm/SingleOrJointOrders.hpp
---

商品 A・B にそれぞれ必要個数と単価がある。A と B が 1 個ずつ入ったセットも定価で何個でも購入できる。余った品を捨ててもよい。 両商品の必要数を満たす最小費用と、単品・セットの購入数を求める。

## API

`single_or_joint_orders(a,b,price_a,price_b,price_pair)`。各値は非負32ビット、結果の `a,b,pairs` は購入個数、`cost` は64ビット。最小額が表現不能なら `overflow_error`。ABC095C の AB ピザ 2 枚を 1 セットとみなす。

~~~cpp
#include "daily/algorithm/SingleOrJointOrders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=single_or_joint_orders(3,2,1500,2000,3200); assert(p.cost==7900 && p.pairs==2);
}
~~~

## 正当性と計算量

セット数 $x$ が決まれば必要な単品は $\max(0,A-x),\max(0,B-x)$。費用は $0,\min(A,B),\max(A,B)$ を境に一次式であり、そのいずれかで最小になる。非負価格なのでこれ以上セットを買う必要はない。

時間・追加空間とも $O(1)$。
