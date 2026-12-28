---
title: 各行の右循環と各列の上循環で3×3盤を整列する最短手順を求める
documentation_of: ../../daily/algorithm/ThreeLineRotationPuzzle.hpp
---

1..9が一度ずつ載った3×3盤に対し、任意の行を右に一つ循環するか、任意の列を上に一つ循環する。行優先昇順に整列する最短操作列を求める。

## API

`three_line_rotation_puzzle(state)`。戻り値の0..2は行の右循環、3..5は列の上循環。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeLineRotationPuzzle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::array<int,9>b{3,1,2,4,5,6,7,8,9};assert(three_line_rotation_puzzle(b)->size()==2);
}
~~~
{% endraw %}

## 正当性

整列済み盤から逆操作のみで幅優先探索する。最初の発見で記録した順操作をたどると最短解になり、探索で現れない順列は到達不能。

## 計算量・制約

全順列数 $S=9!$、初回のみ $O(S\cdot9^2)$ 時間、表 $O(S)$、照会は出力長 $L$ に対し $O((L+1)9^2)$。
