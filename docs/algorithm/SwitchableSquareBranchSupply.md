---
title: 辺比率と任意二乗変換による全葉需要達成の最小根値
documentation_of: ../../daily/algorithm/SwitchableSquareBranchSupply.hpp
---

## 問題

根から枝ごとの比率で液量が分かれる。一部の枝では分流後の量を任意で二乗できる。全末端で必要量を得る根の最小注入量を求める。

## API

`required(parent, percent, square, demand)`。各枝は 1～100 の整数パーセント。同一親の配分合計は 100。需要は非負有限の長倍精度値で、内部点にも下限を指定可能。根の枝指定は無視する。表現範囲を超える結果は例外。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

子で必要な量を $y$ とする。二乗を使える枝で分流直後に必要なのは $\min(y,\sqrt y)$、通常枝は $y$。分流率で割った値を子ごとに求め、その最大値と自身の需要を取れば、どの子の需要も同時に満たす。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SwitchableSquareBranchSupply.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(SwitchableSquareBranchSupply::required({-1,0,0},{0,50,50},{0,0,1},{0,1,9})==6);
}
~~~
{% endraw %}
