---
title: 局所最大を k 個以上作る最小単位減算回数（全 k）
documentation_of: ../../daily/algorithm/StrictPeakExcavationSpectrum.hpp
---

整数列の任意の要素を1ずつ減らせる。存在する左右隣接要素のすべてより真に大きい位置を少なくとも k 個作る最少回数を、全ての可能な k に対して求める。

## API

`eez::daily::strict_peak_excavation_spectrum(a)`

$k=0$ から $\lceil N/2\rceil$ までの最少掘削量。両端は片隣だけを比較。 入力は任意の int。減算後の高さは負の値も許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/StrictPeakExcavationSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=strict_peak_excavation_spectrum({1,1,1}); assert((v==std::vector<std::int64_t>{0,1,1}));
}
~~~

## 成立する理由

指定した山自身を掘る必要はない。隣り合う山は選べず、二つの山の費用が重なるのは二位置だけ離れて間の谷を共有する場合に限る。直前の山が二つ左の場合と、それより左の最良値を分けて計算する。

**関連問題：** [CF1012C](https://codeforces.com/contest/1012/problem/C)
