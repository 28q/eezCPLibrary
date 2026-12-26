---
title: 最大の一品を直下の既存値に下げ続けて全品をそろえる
documentation_of: ../../daily/algorithm/NextLowerExistingLevel.hpp
---

各手で現在最大値の品を一つ選び、最大値より小さい既存値のうち最も大きいものまで下げる。 全ての値が一致するまでに必要な操作回数を求める。

## API

`next_lower_equalization_steps(values)` は64ビットの回数。空・全て同値は0。符号付き32ビット値。回数の64ビット超過は `overflow_error`。

~~~cpp
#include "daily/algorithm/NextLowerExistingLevel.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{5,1,3}; assert(next_lower_equalization_steps(a)==3);
}
~~~

## 正当性と計算量

初期値の相異なる順位を下から $0,1,\ldots$ とする。ある順位の品を一つでも処理するのは、それより高い順位を全てその順位へ統合した後。まだ低い順位は一つも消えていないので、一手は対象の順位を必ずちょうど 1 減らす。順位合計が 0 になるまでの手数は初期の順位合計そのものである。

異種数 $D$ として時間 $O(N\log(D+2))$、空間 $O(D)$。
