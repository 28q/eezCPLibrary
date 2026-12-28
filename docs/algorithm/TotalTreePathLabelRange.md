---
title: 木上の全経路の最大値と最小値の差の総和
documentation_of: ../../daily/algorithm/TotalTreePathLabelRange.hpp
---

## 問題

整数ラベル付き木に対し、異なる二頂点を結ぶ道の最大値と最小値の差を全頂点対について合計する。

## API

`sum(parent,labels)` は符号付き32ビット列を取る。答えが64ビット符号なし整数に収まらなければ `overflow_error`。

## 計算量

時間 \(O(N\log N)\)、空間 \(O(N)\)。

## なぜ正しいか

相異なるラベルの連続二値 \(x<y\) の間を道が跨ぐなら、その道は \(y-x\) だけ寄与する。全頂点対から、全ラベルが低い道と高い道を引けば跨ぐ対の数。これらはそれぞれ昇順・降順の頂点追加で得る誘導森の連結頂点対数である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TotalTreePathLabelRange.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(TotalTreePathLabelRange::sum({-1,0,0},{0,2,4})==10);
}
~~~
{% endraw %}
