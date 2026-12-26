---
title: 一点を減らすか既存値をコピーして総和を上限以下にする
documentation_of: ../../daily/algorithm/CopyOrDecrementSum.hpp
---

一手で一点を 1 減らすか、その値を別要素の現在値に置き換える。初期値は非負だが操作後の値に下限はない。 総和を指定上限以下にする最少手数を求める。

## API

`minimum_copy_decrement_sum(values, ceiling)` は64ビット手数を返す。空列または達成済みなら 0。個数・各値は32ビット、上限は非負64ビット。

~~~cpp
#include "daily/algorithm/CopyOrDecrementSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{8,8,8};
    assert(minimum_copy_decrement_sum(a,7)==8);
}
~~~

## 正当性と計算量

コピーされた位置が異なる $j$ 個、減算が $d$ 回の手順を考える。各点の祖先値は初期最小以上。減算一回の影響は、その子孫（元位置とコピー先）高々 $j+1$ 個にしか残らない。最小の初期値をコピーし、初期の大きい方から $j$ 点を置換すればコピーによる減少を最大化できる。最小点を先に $d$ 回下げてその $j$ 点に配れば減算効果も上限 $(j+1)d$ に達する。$N-1$ 個を超える異なるコピー先は全位置を更新するが、最小元点を下げて残りに配る構成以上にはならない。

長さ $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
