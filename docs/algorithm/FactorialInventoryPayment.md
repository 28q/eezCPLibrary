---
title: 階乗額面の券の総額が指定した階乗の倍数かを判定する
documentation_of: ../../daily/algorithm/FactorialInventoryPayment.hpp
---

券一枚の額面は、券に書かれた非負整数 $a$ の階乗。全券の総額が目標 $X!$ の倍数かを判定する。 判定結果を、大きな階乗を展開せず返す。

## API

`factorial_inventory_payment(labels,target)`。目標100万以下、ラベルは非負。$0!=1$ も扱う。

~~~cpp
#include "daily/algorithm/FactorialInventoryPayment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,2,2}; assert(factorial_inventory_payment(a,3));
}
~~~

## 正当性と計算量

額面 $j!$ の券を $j+1$ 枚ずつ次の額面に交換する。$j<X$ の段で余りがあるなら、それより大きい全券が $(j+1)!$ の倍数なので消せない。全段を余り0で進めれば $X!$ の整数枚分だけが残る。

時間 $O(N+X)$、空間 $O(X)$。
