---
title: 右隣が自分以上なら一増加できる列の最高到達点を復元する
documentation_of: ../../daily/algorithm/RightSupportPeakRaises.hpp
---

末尾以外で、現在値が右隣以下の位置だけを一増やせる。手数予算内で列の最大値を最大化し、手順を同位置の連続回数で圧縮して求める。

## API

`eez::daily::right_support_peak_raises(a,budget)`

到達する最大高さ、添字、実行順の (位置,回数) リスト。 空列と負予算は無効。値は任意の int。回数と目標高は int64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RightSupportPeakRaises.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=right_support_peak_raises({1,2,3},3); assert(p.height==4);
}
~~~

## 成立する理由

位置 $i$ に高さ $h$ を作るには元値が十分な点に会うまで右へ一ずつ低い坂が必要。$A_j+j\ge h+i$ が最初に成立する点で止め、足りない量を累積和で求める。基準 $h+i$ が左から右へ単調増加なので、全始点を二ポインタで調べられる。

**関連問題：** [CF1856C](https://codeforces.com/contest/1856/problem/C)
