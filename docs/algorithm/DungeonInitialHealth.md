---
title: 単調路上の累積和を常に正にする最小初期値
documentation_of: ../../daily/algorithm/DungeonInitialHealth.hpp
---

各セルに符号付き整数がある。左上から右下へ右・下の単調路を選択し、初期値に経路上の値を順に加えた値を常に正にする。 必要な最小正整数初期値を求める。

## API

`dungeon_initial_health(delta)`。非空の32ビット整数表。最初のマスの効果も適用する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DungeonInitialHealth.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(dungeon_initial_health({{-2,-3,3},{-5,-10,1},{10,30,-5}})==7);
}
~~~
{% endraw %}

## 正当性

セルを出た後で必要な体力は、次に進めるセルのうち最も小さい必要量。現在セルの増減を差し引き、入場前にも正であるため1との最大を取る。終点の通過後は1が必要。

## 計算量・制約

時間 $O(HW)$、領域 $O(W)$。結果は符号付き64ビット。
