---
title: 短い軸を増やす頻度順ペア整列で指定セルを作る
documentation_of: ../../daily/algorithm/FrequencySortedBoardSteps.hpp
---

正整数と0の初期行列に対し、行数が列数以上なら各行、それ以外なら各列を同時変換する。0以外の値を（値,頻度）ペアにして頻度・値の順に並べるとき、指定セルが目標値になる最初の時刻を求める。

## API

`frequency_sorted_board_steps(a,target,value,limit=100)`。欠けた部分を0埋めし、各軸は100セルで打ち切る。現在の盤の外にある target は値0のセルとはみなさない。全値非負、縦横1〜100。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FrequencySortedBoardSteps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(frequency_sorted_board_steps({{1,1},{2,0}},{0,1},2)==1);
}
~~~
{% endraw %}

## 正当性

一列（または一行）の非零頻度を数え、相異なる値を（頻度,値）の辞書順に並べると次状態は一意。全列（行）の変換結果を用意した後に同時に置き換える。時刻0から順に判定するので最初に一致した時刻が答え。

## 計算量・制約

軸上限 $B=100$、手数制限 $T$。時間 $O(HW+T B^2\log B)$、領域 $O(B^2)$。
