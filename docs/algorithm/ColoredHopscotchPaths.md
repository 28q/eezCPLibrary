---
title: 行・列がともに増加し隣接値が異なる格子経路数
documentation_of: ../../daily/algorithm/ColoredHopscotchPaths.hpp
---

色付き格子で行・列がともに大きく色が異なるマスへ跳ぶとき、左上から右下へ至る跳び方の数を求める。

## API

`colored_hopscotch_paths(colors, mod)`。色は任意の int32。空盤では0、1マスでは1を指定法で返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColoredHopscotchPaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(colored_hopscotch_paths({{1,2},{1,3}},100)==1);
}
~~~
{% endraw %}

## 正当性

前の各行の全経路数から同色の経路数を引く。どちらも現在列未満の接頭和で、同一行の更新は行末まで遅延する。

## 計算量・制約

$S=HW$ として時間 $O(S\log S)$、空間 $O(S)$。各色の列を個別に圧縮する。
