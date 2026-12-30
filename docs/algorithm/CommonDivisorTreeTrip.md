---
title: 頂点値の GCD が1より大きい木パスの最大長
documentation_of: ../../daily/algorithm/CommonDivisorTreeTrip.hpp
---

## 問題

正整数の駅ラベルが与えられる。経路上の全ラベルの最大公約数が1を超える最長単純路の頂点数を求める。

## API

`longest(parent,value)`。値は正の `uint32_t`。最大値まで篩を作るため中程度の値向け。該当なしは 0。

## 計算量

最大値 $A$、一値の異なる素因数数の最大 $R$ に対し時間 $O(A+N(\log A+R))$、空間 $O(A+NR)$。

## なぜ正しいか

条件は全駅を割る共通の素因数の存在と同値。各頂点で出現する素因数別に、子から伸びる最長の鎖を持つ。素因数が一致する二つの枝を結べば、最も浅い頂点を決めた全ての経路を評価できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CommonDivisorTreeTrip.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(CommonDivisorTreeTrip::longest({-1,0,1,2},{6,10,14,15})==3);
}
~~~
{% endraw %}
