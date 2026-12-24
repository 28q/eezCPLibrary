---
title: 一文字一個の種から文字別の長方形領域を敷き詰める
documentation_of: ../../daily/algorithm/SeededAlphabetRectangles.hpp
---

互いに異なる英大文字と未記入セルからなる盤で、各文字が元の種を含む一つの軸平行長方形を占めるように全セルを埋める。

## API

`seeded_alphabet_rectangles(P)`（名前空間 `eez::daily::board`）

未記入は `?`、一文字一種かつ種が最低一個必要。入力の既存文字は変えない。長方形の面積を均等化するものではない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SeededAlphabetRectangles.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=seeded_alphabet_rectangles({"A?B","???"}); assert(r==Bits({"AAB","AAB"}));
}
~~~
{% endraw %}

## 判定の根拠

種を持つ各行を横に区切って埋める。空の行には最寄りの完成済み行を丸ごと複製する。文字の種は一個ずつなので、ある文字が現れる全行は同じ水平区間の連続した複製になる。

## 計算量と契約

時間 $O(HW)$、返値を除く追加領域 $O(1)$（固定 alphabet）。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
