---
title: 既知の13回のダイス結果を役に一度ずつ当てはめ、上段ボーナス込みの最大得点を求める
documentation_of: ../../daily/algorithm/YahtzeeCategoryScorecard.hpp
---

各回の五個の出目はすべて既知。六つの出目別合計、任意合計、同数3・4・5個、4・5連番、フルハウスの13枠に各回を一度ずつ割り当てる。 上段合計63以上の35点ボーナスも含む最大得点と、その役別の割当を求める。

## API

`yahtzee_scorecard(rolls,five_is_full_house=true)` は役順の回番号、点数、bonus、totalを返す。短順25、長順35、五つ同じ50、フルハウス40。フルハウスに同目5個を含めるかは指定できる。

~~~cpp
#include "daily/algorithm/YahtzeeCategoryScorecard.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::array<unsigned,5>,13> a; for(auto& row:a)row={1,2,3,4,5}; auto s=yahtzee_scorecard(a); assert(s.total==90);
}
~~~

## 正当性と計算量

役を上記の順で決め、どの回を既に使ったかを状態とする。最初の6役を使い切るタイミングで、それまでの合計点が63以上ならボーナスを加える。それ以前の状態では上段得点が大きいほどボーナス判定も有利、それ以降は追加効果がない。各状態で最大合計ひとつを持てば十分。

役・回数を定数 $R=13$ として時間 $O(R2^R)$、空間 $O(2^R)$。
