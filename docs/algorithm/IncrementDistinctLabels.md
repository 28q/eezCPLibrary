---
title: 値を増やしてすべて異なる整数にする
documentation_of: ../../daily/algorithm/IncrementDistinctLabels.hpp
---

非負整数の多重集合に対して、各手で 1 要素を 1 増やす。 すべての値を相異ならせる最小手数を求める。

## API

名前空間は `eez::daily`。`distinct_label_increment_cost(values)`。操作後の値は 32 bit を超えてよい。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/IncrementDistinctLabels.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(distinct_label_increment_cost(A{1,1,1,3})==4);
}
~~~

## 正当性と計算量

元の値を昇順に並べると、最終値も同じ順に対応できる。交差した対応を交換しても各最終値は元の値以上のままであり、総増分は変わらない。順に元値と直前の最終値に 1 を加えた値の大きい方を選ぶと、全成分が可能な最小値になる。

要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
