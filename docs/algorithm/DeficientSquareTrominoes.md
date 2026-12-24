---
title: 一マス欠けた正方形を L トロミノで敷き詰める
documentation_of: ../../daily/algorithm/DeficientSquareTrominoes.hpp
---

一辺が二の冪で一セルだけ欠けた正方形盤面に対し、L 字型三マスタイルの重なりのない完全な敷き詰めを一つ求める。

## API

`deficient_square_trominoes(n,hole)`（名前空間 `eez::daily::board`）

各要素が `array<Cell,3>` の配置列。任意の欠損位置に対して常に可能。一辺が正の二の冪でない、または欠損位置が範囲外なら `invalid_argument`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DeficientSquareTrominoes.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=deficient_square_trominoes(4,{1,2});
    assert(p.size()==5);
}
~~~
{% endraw %}

## 判定の根拠

盤面を四等分する。欠損を含まない三つの象限の中央に最も近いセルを一個ずつ、合わせて一枚の L で埋める。どの象限も未使用領域からは一セル欠けた同じ小問題となる。辺長一を基底として再帰すれば重なりも空きもない。

## 計算量と契約

出力枚数は $(N^2-1)/3$。時間 $O(N^2)$、出力を除いた追加空間 $O(\log N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
