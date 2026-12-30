---
title: (i+j) mod K ごとに異なるラベルを割り当てる最小変更費用
documentation_of: ../../daily/algorithm/DiagonalPaletteAssignment.hpp
---

整数色の盤面、色変換費用、正整数 $K$ に対し、$(i+j)\bmod K$ の等しいセルを同色にし、異なる剰余類には別色を割り当てる最小費用を求める。

## API

`diagonal_palette_assignment(p,k,price)`（名前空間 `eez::daily::board`）

`price[a][b]` は非負 32 bit 費用。元の色は `0..C-1`。空の剰余類にも相異なる色を割り当てるので $K>C$ は `nullopt`。`DiagonalPalettePlan{cost,palette}` が最適値と類ごとの色。対角費用も入力値を使用。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DiagonalPaletteAssignment.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=diagonal_palette_assignment({{0,1},{1,0}},2,{{0,5},{5,0}});
    assert(p && p->cost==0);
}
~~~
{% endraw %}

## 判定の根拠

各剰余類で、一つの新色を選んだときの全セルの変換費用を合算する。異なる色を選ぶ条件は類と新色の二部割当である。各行から最小値を引いてから長方形割当を解き、引いた定数を戻す。

## 計算量と契約

時間 $O(HWC+K^2 C+C^2)$、追加空間 $O(KC)$。既存の長方形割当の 64 bit 安全域を超える費用差は `overflow_error`。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
