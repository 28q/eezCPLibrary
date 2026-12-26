---
title: 縦・横・対角の和が全て等しい最大の正方形を選ぶ
documentation_of: ../../daily/algorithm/LargestMagicPatch.hpp
---

整数盤の連続した正方部分のうち、各行・各列と2本の対角線の和がすべて等しいものの最大辺長・位置・共通和を求める。値の重複や負数も許す。

## API

`largest_magic_patch(a)`。空なら辺長0。各辺長について左上座標は行優先で調べる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LargestMagicPatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=largest_magic_patch({{2,7,6},{9,5,1},{4,3,8}});
    assert(v.side==3 && v.sum==15);
}
~~~
{% endraw %}

## 正当性

辺長 k を固定する。横向き長さ k の和が下へ連続一致する区間長、縦向き長さ k の和が右へ連続一致する区間長を計算する。双方が k 以上で先頭の和が一致し、さらに対角の2和も一致すれば必要十分。全長・全位置を調べる。

## 計算量・制約

$K=\min(H,W)$、時間 $O(HWK)$、領域 $O(HW)$。
