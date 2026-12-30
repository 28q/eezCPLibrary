---
title: 添字が D ずつ増える座標列のマンハッタン距離和クエリ
documentation_of: ../../daily/algorithm/StrideLabelGridDistance.hpp
---

1 から HW を一度ずつ書いた格子と間隔 D に対し、L, L+D, …, R の順にラベル間をマンハッタン距離で移動する。各区間の総距離を求める。

## API

`StrideLabelGridDistance(labels,d)`、`distance(l,r)`。ラベルは1始まり。端点は同じ剰余類の昇順。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StrideLabelGridDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    StrideLabelGridDistance s({{1,4},{3,2}},2); assert(s.distance(1,3)==1);
}
~~~
{% endraw %}

## 正当性

各ラベルの座標を逆引きし、D だけ離れた先行ラベルとの距離を剰余類ごとに累積する。求める区間は同じ累積列の二点の差である。

## 計算量・制約

構築時間・空間 $O(HW)$、問い合わせ $O(1)$。
