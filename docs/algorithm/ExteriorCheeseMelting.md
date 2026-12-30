---
title: 外部の空領域に二辺以上接するセルを反復削除する時刻行列
documentation_of: ../../daily/algorithm/ExteriorCheeseMelting.hpp
---

空洞を含むチーズ盤の外側に無限の空気がある。外気に上下左右の二辺以上が接するチーズセルを毎時同時に融かすとき、全セルの消失時刻を求める。

## API

`exterior_cheese_melting(g)`。1がチーズ。外周に直接チーズがあってもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExteriorCheeseMelting.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((exterior_cheese_melting({"111","111","111"})==Matrix{{1,2,1},{2,3,2},{1,2,1}}));
}
~~~
{% endraw %}

## 正当性

一層の空気で盤を囲み、外部からの洪水探索で外気と内部空洞を区別する。新たに外気になったセルからチーズへの各辺を一度だけ数え、接触が2になったセルを次の時刻の融解待ちにする。一ラウンド分をまとめて融かしてから空洞への探索を再開する。

## 計算量・制約

時間・領域 $O(HW)$。縦横正。外枠込みのセル数は int に収まること。
