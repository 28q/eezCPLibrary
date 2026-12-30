---
title: 全頂点対正距離行列を実現する最小重みグラフ
documentation_of: ../../daily/algorithm/IrredundantPositiveRoadMetric.hpp
---

## 問題

対称な整数距離表が与えられる。正の長さの無向道路で表の全距離を実現できるか判定し、可能なら道路の総延長が最小となる網を求める。

## API

`realize(distance)`。正方 64 ビット符号なし行列を渡す。対角が 0、非対角が正、対称で三角不等式を満たす場合に `{edges,total}` を返す。非正方は入力エラー、距離表として実現できない場合は `nullopt`。最小網の辺重みの総和が収まらなければ `overflow_error`。

## 計算量

時間 $O(N^3)$、出力辺数を $E$ として補助空間 $O(1)$、出力空間 $O(E)$。

## なぜ正しいか

三角不等式に違反すれば実現不能。それ以外で、$i$ と $j$ の間に等号を与える別駅がなければ直接辺は不可欠である。等号を与える駅があれば、正の距離なので二つの区間は元より短く、短い距離から帰納して不可欠辺のみで元の最短距離を実現できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IrredundantPositiveRoadMetric.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=IrredundantPositiveRoadMetric;std::vector<std::vector<P::U>> a{{0,3,8},{3,0,5},{8,5,0}};
    auto v=P::realize(a);assert(v && v->edges.size()==2 && v->total==8);
}
~~~
{% endraw %}
