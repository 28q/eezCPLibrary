---
title: 大きい山から順に注文量を1ずつ増やして取り、停止時の両山を求める
documentation_of: ../../daily/algorithm/IncreasingTwoPileOrders.hpp
---

左右の山に非負整数個の品がある。第 $i$ 回には現在多い山（同数なら左）だけから $i$ 個を取り、足りなければ停止する。 成功した回数と残った左右の個数を返す。

## API

`increasing_two_pile_orders(left,right)`。各山は $10^{18}$ 個以下。

~~~cpp
#include "daily/algorithm/IncreasingTwoPileOrders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=increasing_two_pile_orders(4,4); assert(a.orders==3 && a.left==0 && a.right==2);
}
~~~

## 正当性と計算量

まず差以下の最大三角数ぶんを多い山から連続して取る。差は次の注文量より小さくなり、ここからは多い方、少ない方の順が交互になる。同数なら一回目は左。初項 $a$ から2ずつ増す注文を $c$ 回受ける総量は $c(a+c-1)$。両山の累計が枚数内という単調条件で残りの回数を二分探索する。

最大初期量 $V$ に対し時間 $O(\log V)$、空間 $O(1)$。
