---
title: 三文字の指定 L 字パターンを少なくとも一つ含む補完数
documentation_of: ../../daily/algorithm/CornerMotifFlagCompletions.hpp
---

J・O・I と空欄でできた旗を三文字で埋める。J の右が O、同じ J の下が I となる位置を一つ以上持つ補完数を求める。

## API

`corner_motif_flag_completions(board,mod)`。? は未指定。短辺20以下。法は合成数でもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerMotifFlagCompletions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(corner_motif_flag_completions({"JO","I?"},100000)==3);
}
~~~
{% endraw %}

## 正当性

全補完数から、模様を一度も完成させない補完数を引く。行ごとに JO の開始列を保存し、その真下で I を置く遷移を禁止する。同時に直前の文字が J かを記録して新しい JO を確定する。転置時に O と I を入れ替えれば同じ模様になる。

## 計算量・制約

$W$ を短辺として、一般の上界は期待時間 $O(HW2^W)$、空間 $O(2^W+HW)$。実際のJO開始位置は隣接せず、到達したマスクだけを保持する。
