---
title: 二つの整数列からの絶対差総和が各予算以内の列を数える
documentation_of: ../../daily/algorithm/TwoManhattanBudgetSequences.hpp
---

同じ長さの整数列 $P,Q$ と二つの予算 $A,B$ に対して、$P$ との絶対差総和が $A$ 以下かつ $Q$ との差が $B$ 以下となる整数列の個数を求める。

## API

`eez::daily::two_manhattan_budget_sequences(p,q,a,b)`

格子点数を法 998244353 で返す。2つの予算は別の値でよい。 同じ次元、非負予算。予算はそれぞれ INT_MAX/4 以下で、二次元表を確保できること。

**計算量：** $O(N(A+1)(B+1))$ 時間、$O((A+1)(B+1))$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoManhattanBudgetSequences.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(two_manhattan_budget_sequences({0},{3},5,5)==8);
}
~~~

## 成立する理由

各座標の二つの指定値の間で新値を選ぶと、二距離の組は逆対角線の区間を動く。その外側では通常対角線の二本の半直線を動く。直前のDP表の二方向の累積和を取れば、各新状態への寄与は定数個の差分になる。

**関連問題：** [ABC265F](https://atcoder.jp/contests/abc265/tasks/abc265_f)
