---
title: 正方形一括0上書き後に全0となる行・列数の最大化
documentation_of: ../../daily/algorithm/WhiteSquareLineGain.hpp
---

二値盤面の盤内に $K\times K$ の白い正方形を一枚置き、覆ったセルをすべて 0 にする。全セルが 0 の行数と列数の和の最大値を求める。

## API

`white_square_line_gain(p,k)`（名前空間 `eez::daily::board`）

`optional<WhiteSquarePlan>` は `white_lines` と `top_left`。盤面に入りきらなければ `nullopt`、$K\le0$ は不正。元から真白な線も数える。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WhiteSquareLineGain.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=white_square_line_gain({"100","000","001"},1);
    assert(p && p->white_lines==4);
}
~~~
{% endraw %}

## 判定の根拠

ある非白行が白になる条件は、その行が縦の塗り範囲に入り、最左・最右の 1 がともに横の塗り範囲に入ること。これは配置左上の集合上の長方形になる。列も同様。各長方形へ一ずつ二次元差分加算し、最大の点を読む。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
