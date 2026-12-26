---
title: 各壁を独立に1個だけ開いたときその位置から届く広さを求める
documentation_of: ../../daily/algorithm/SingleWallOpeningSizes.hpp
---

二値盤の各壁について、その壁だけを空きセルに変えた盤を考える。元の壁位置を含めて4近傍で到達可能なセル数をすべての壁について求める。

## API

`single_wall_opening_sizes(g)`。1=壁、0=空き。返す個数は剰余をとらない。各壁の変更は他の位置の答えに残らない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleWallOpeningSizes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto m=single_wall_opening_sizes({"000","010","000"});
    assert(m[1][1]==9 && m[0][0]==0);
}
~~~
{% endraw %}

## 正当性

元の空き成分にIDと面積を与える。壁を開けると、その周囲に接する空き成分の合併と壁セル自身だけが新しい成分になる。同じ成分が複数方向で接する場合にはIDを一度だけ加算する。

## 計算量・制約

時間・領域 $O(HW)$。
