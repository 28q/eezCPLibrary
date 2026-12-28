---
title: 数字ごとの費用をちょうど使い切る最大の整数を作る
documentation_of: ../../daily/algorithm/ExactCostLargestNumeral.hpp
---

1から9の各数字の費用と使用可能性が与えられる。ちょうど指定予算を使う非空の正整数のうち、最大のものを作る。

## API

`eez::daily::exact_cost_largest_numeral(cost,budget)`

十進の数字列。実現できなければ nullopt。 cost[d−1] が0なら数字 d は不可、正なら何度でも可。負値不可。

**計算量：** 予算 $B$ に対して $O(B)$ 時間・空間（数字9種類）。

## 使用例

~~~cpp
#include "daily/algorithm/ExactCostLargestNumeral.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<int,9> c{}; c[0]=2; c[6]=3; assert(exact_cost_largest_numeral(c,6).value()=="111");
}
~~~

## 成立する理由

費用が正なので予算の小さい順に最大桁数を決められる。同じ桁数の正整数では辞書順が大きい方が大きい。残り予算で必要な桁数を維持できる最大数字を順に採る。

**関連問題：** [ABC118D](https://atcoder.jp/contests/abc118/tasks/abc118_d)
