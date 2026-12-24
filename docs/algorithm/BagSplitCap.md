---
title: 分割回数を制限して最大の山を小さくする
documentation_of: ../../daily/algorithm/BagSplitCap.hpp
---

非負整数の各山は、1 手で任意の正整数 2 山に分けられる。操作回数に上限 $B$ がある。 達成可能な最大山サイズの最小値を求める。

## API

名前空間は `eez::daily`。`minimum_split_peak(piles,budget)`。0 の山は無視する。正の山が一つもなければ 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BagSplitCap.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_split_peak(A{9,1},2)==3);
}
~~~

## 正当性と計算量

上限 $h$ を固定するとサイズ $x>0$ には少なくとも $\lceil x/h\rceil$ 個の分割先が必要。$h$ 個ずつまとめてこの個数は達成でき、二分割の手数は分割先数から 1 を引いた値。他の山とは相互作用しないため総和を予算と比較し、単調性で二分探索する。

山数 $N$、最大値 $M$ として時間 $O(N\log M)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
