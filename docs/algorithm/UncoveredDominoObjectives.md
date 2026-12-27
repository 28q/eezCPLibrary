---
title: ドミノが覆わないマスの総和・排他的論理和を最大化する
documentation_of: ../../daily/algorithm/UncoveredDominoObjectives.hpp
---

整数盤に上下左右の隣接二マスを覆うドミノを重ならないよう任意個置く。覆わなかったセルの総和、または小盤では排他的論理和の最大値を求める。

## API

`uncovered_domino_sum(a)` は2000マス以下、各値の絶対値は $10^{12}$ 以下の int64。`uncovered_domino_xor(a)` は20マス以下の uint64。空の配置も可、同じ被覆規則を一つの項目にまとめている。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UncoveredDominoObjectives.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(uncovered_domino_sum({{-5,-2,4}})==4);
    assert(uncovered_domino_xor({{1,2,7}})==7);
}
~~~
{% endraw %}

## 正当性

総和ではドミノが覆う値の和を最小にする重み付き二部マッチングを使う。個数は自由なので最小費用流の費用曲線の全ての端点から最善を選ぶ。XOR では未処理の先頭セルを残す・右を覆う・下を覆うの三通りを分けて全ての配置を調べる。

## 計算量・制約

$S=HW$ として和版は時間 $O(S^2\log S)$、空間 $O(S)$。XOR 版は時間 $O(3^S)$、スタック $O(S)$。
