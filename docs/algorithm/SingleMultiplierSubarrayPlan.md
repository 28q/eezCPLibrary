---
title: 一区間だけ定数乗算した後の最大部分列和を復元する
documentation_of: ../../daily/algorithm/SingleMultiplierSubarrayPlan.hpp
---

符号付き列の高々一つの連続区間に整数 $X$ を掛ける。操作後の連続部分列和を最大化し、採用した部分列と乗算範囲を求める。

## API

`eez::daily::single_multiplier_subarray_plan(a,x)`

最大和、採用区間とその中の乗算区間（半開）。空区間も可。 安全のため $\max(1,\lvert X\rvert)\sum\lvert A_i\rvert$ が INT64_MAX 以下の入力を扱う。超えれば overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SingleMultiplierSubarrayPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=single_multiplier_subarray_plan({2,-5,1},-2); assert(q.score==13 && q.mul_l==1 && q.mul_r==2);
}
~~~

## 成立する理由

選ぶ部分列の外にある乗算は得点に影響しない。固定した右端で乗算前・乗算中・乗算後の三状態を作り、一つ左から延ばすかここで開始する。各状態の最適候補に始点と乗算境界を持たせれば復元も定数空間。

**関連問題：** [CF1155D](https://codeforces.com/contest/1155/problem/D)
