---
title: 二つの手を衝突させず円周の指定位置へ順に到達させる
documentation_of: ../../daily/algorithm/TwoHandRingInstructions.hpp
---

## 問題

円周上で異なる位置にある左右の手を隣接位置に動かす。指定された手を順に指定位置へ置く最少総手数。

## API

`two_hand_ring_instructions(n, left, right, orders)`。$N\ge3$。命令は `(0=左 または 1=右, 到達位置)` の列。手を交差・重複させず、指定外の手も動かせる。返り値は `uint64_t`。

## 計算量

$N$ 個の位置、$Q$ 個の命令に対して時間 $O(NQ+N)$、空間 $O(N)$。

## なぜ正しいか

命令直後は指定の手の位置が固定なので、もう一方の位置だけを状態にする。指定の手が向かう二方向を試す。進路上に相手がいれば、目標のすぐ先まで同じ向きに退かせる最少距離を払う。相手をさらに余分に動かす手は命令達成後に繰り越せる。円を直線に展開すると二手の順序は変わらず、指定の手の折り返しや一周以上の余分な移動を省いても、上記の終了位置から元の位置への差だけで追随できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoHandRingInstructions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(two_hand_ring_instructions(4,0,1,{{0,1},{1,3}})==3);
}
~~~
{% endraw %}
