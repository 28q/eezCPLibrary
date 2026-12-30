---
title: 二列の 0 を正整数に置換して総和を一致させる最小値
documentation_of: ../../daily/algorithm/PositiveBlankSum.hpp
---

0 は空欄、他の正整数は変更不可とする。各袋の空欄すべてを個別に任意の正整数に置き換える。 両袋で一致させられる最小の総和を求める。

## API

`minimum_positive_blank_sum(a,b)` は最小共通総和または `nullopt`。非負32ビット要素、各袋の長さは32ビット範囲。充填値は正整数で、入力型の最大値には制限しない。

~~~cpp
#include "daily/algorithm/PositiveBlankSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{0,2},b{5};
    assert(minimum_positive_blank_sum(a,b)==5);
}
~~~

## 正当性と計算量

空欄を 1 にした総和が最小値。空欄が一つ以上あればその一つの値だけ増やして、それ以上の任意の総和にできる。二つの可達範囲の共通部分の最小を返す。

両袋の合計個数 $N$ に対して時間 $O(N)$、追加空間 $O(1)$。
