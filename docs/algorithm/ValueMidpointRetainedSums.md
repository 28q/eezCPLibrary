---
title: 値域の中点で袋を二分し、片側だけを残して作れる総和を求める
documentation_of: ../../daily/algorithm/ValueMidpointRetainedSums.hpp
---

空でない多重集合で、最小値と最大値が異なる間はその中点を切り捨てた値以下の側、またはそれより大きい側だけを残せる。いつでも停止できる。 残る要素の総和として取り得る値を昇順・重複なしで返す。

## API

`value_midpoint_retained_sums(v)`。任意の符号付き32ビット値100万件まで。初期袋が空なら答えは空。個数の中央値で分ける問題ではない。

~~~cpp
#include "daily/algorithm/ValueMidpointRetainedSums.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{-4,-3,5}; assert((value_midpoint_retained_sums(a)==std::vector<std::int64_t>{-7,-4,-3,-2,5}));
}
~~~

## 正当性と計算量

値を昇順にするとどの袋も連続区間。中点の直後を二分探索して両側へ再帰し、接頭和で各袋の総和を得る。異なる値が $D$ 種なら葉は $D$ 個で、分岐は両側非空なので訪問する袋は $2D-1$ 個。

時間 $O(N\log N)$、空間 $O(N)$。
