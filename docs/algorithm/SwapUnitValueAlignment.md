---
title: 隣接交換と一点の単位増減を用いる最小変換費用
documentation_of: ../../daily/algorithm/SwapUnitValueAlignment.hpp
---

隣接交換と各要素の単位増減に別々の費用があるとき、元列を目標列にする。 最小費用と、目標の各位置に運ぶ元要素 ID。

## API

`eez::daily::swap_unit_value_alignment(p,q,unit_price,swap_price)`

N≤20 の部分集合 DP。単価は非負。長さ違い・不正単価は `std::nullopt`。対応が得られたら元要素を順に左詰めし、各値を目標まで動かす。

**計算量：** $O(N2^N)$ 時間、$O(2^N)$ 空間。最適費用が int64_t の範囲を外れた場合は overflow_error。

## 使用例

~~~cpp
#include "daily/algorithm/SwapUnitValueAlignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{4,1},q{1,5};
    auto a=swap_unit_value_alignment(p,q,3,2);
    assert(a && a->cost==5 && a->source_for_target.front()==1);
}
~~~

## 成立する理由

どの手順も最終的な要素の対応（重複も ID で区別）を決める。固定対応では値の移動は絶対差、順序の移動は転倒数だけ必須で、実際に両者の和で達成できる。左から目標位置を決め、選んだ元 ID の前に残る未使用 ID の数を交換費用に加算する。値変更のタイミングは交換数を変えない。

**関連問題：** [AtCoder ABC232 F: Simple Operations on Sequence](https://atcoder.jp/contests/abc232/tasks/abc232_f)
