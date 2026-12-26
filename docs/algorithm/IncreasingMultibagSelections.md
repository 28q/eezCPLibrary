---
title: 各袋から一品ずつ厳密な昇順に選ぶ方法を数える
documentation_of: ../../daily/algorithm/IncreasingMultibagSelections.hpp
---

順に並ぶ複数の袋から元添字を一つずつ選ぶ。選ばれた値が狭義単調増加となることを要求する。袋の中の並び順には制約がない。 条件を満たす添字列の個数を指定の正整数の剰余で求める。

## API

`increasing_multibag_count(bags,mod)`。各袋の値は符号付き32ビット、同値でも異なる添字の品は別に数える。袋が 0 個なら空選択 1 通り。法は任意の正64ビット整数。

~~~cpp
#include "daily/algorithm/IncreasingMultibagSelections.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {1,5},{2,4},{3,6} }; assert(increasing_multibag_count(a,100)==3);
}
~~~

## 正当性と計算量

各層を整列し、それぞれの品で終わる選び方を数える。前層でその値より厳密に小さい品に対する値を足したものが新しい個数。前層のポインタを進めながら累積和を取れば、重複値でも等号を混ぜずに処理できる。

合計 $T$ 品、$K$ 層として時間 $O(T\log(T+2)+K)$、空間は最大層サイズに比例する。
