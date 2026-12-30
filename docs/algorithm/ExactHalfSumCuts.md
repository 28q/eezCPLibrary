---
title: 要素の半減操作で総和を初期値の半分以下にする最小回数
documentation_of: ../../daily/algorithm/ExactHalfSumCuts.hpp
---

非負整数列の要素を選んで正確に半分にする操作を繰り返す（小数も残る）。 総和を初期値の半分以下にする最少回数と各要素の切断回数を求める。

## API

`exact_half_sum_cuts(a)` の `moves, per_item`。値・要素数は非負32ビット。空・全零は0手。端数は通常の整数型で正確に扱う。

~~~cpp
#include "daily/algorithm/ExactHalfSumCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{5,19,8,1}; auto r=exact_half_sum_cuts(a); assert(r.moves==3 && r.per_item[1]==2);
}
~~~

## 正当性と計算量

一要素の削減量列は $a/2,a/4,\ldots$ と減少する。各列の次候補のうち最大を取ると、全削減量の上位を制約通りに取り出せる。正要素の個数を $m$ とすれば停止前の総和は $m/2$ より大きく、選ぶ最大要素は $1/2$ より大きい。よって32ビット初期値に対する分母は次の半減後でも $2^{33}$ 以下。整数部と固定小数部に分ければ浮動小数は不要。

時間 $O(N\log N)$、空間 $O(N)$。各正要素を一度ずつ半減すれば足りるので最適手数は $N$ 以下。
