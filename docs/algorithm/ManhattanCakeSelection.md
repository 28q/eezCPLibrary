---
title: 三つの属性の合計ベクトルの絶対値和を最大にする
documentation_of: ../../daily/algorithm/ManhattanCakeSelection.hpp
---

符号つきの属性を三つ持つ品から、ちょうど $K$ 個を選ぶ。属性ごとに選択品の値を足してから各合計の絶対値を取る。 三属性の絶対値和の最大値を求める。

## API

`maximum_three_attribute_norm(values,k)`。各品は `array<int64_t,3>` または `array<int32_t,3>`。$K>N$ は `nullopt`、$K=0$ は 0。全入力座標の絶対値合計は符号付き64ビット以内とする（超過は `overflow_error`）。

~~~cpp
#include "daily/algorithm/ManhattanCakeSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::int32_t,3>> v{ {1,-4,2}, {-2,0,3} };
    assert(maximum_three_attribute_norm(v,1)==7);
}
~~~

## 正当性と計算量

絶対値和は三成分の符号を独立に選んだ 8 本の線形形式の最大。符号を固定すれば線形評価が大きい $K$ 品の選択が最適で、符号についての最大と選択についての最大を交換できる。

品数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
