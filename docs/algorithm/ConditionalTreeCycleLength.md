---
title: 木への一様辺追加で指定二頂点を含む条件付き閉路長期待値
documentation_of: ../../daily/algorithm/ConditionalTreeCycleLength.hpp
---

## 問題

木に異なる二駅を一様に選んで一辺を追加する。指定した二駅が新しい閉路の両方に含まれると分かっているとき、その閉路長の期待値を求める。

## API

`ConditionalTreeCycleLength(parent)` で構築。`expected(u,v)` は相異なる二駅についての `long double` の平均。追加辺は元の辺と平行でも可（長さ二の閉路と数える）。

## 計算量

構築時間・空間 $O(N\log N)$、一照会 $O(\log N)$。

## なぜ正しいか

$u,v$ が同時に閉路上にあるには、新辺の両端が $u\to v$ パスの両端の外側に一つずつあることが必要十分。条件付きでは両側の候補は独立一様。閉路長は $1+d(u,v)$ と両端から候補までの距離の和になる。部分木サイズ・距離和と全方向の距離和を前計算し、最初の一辺側を引いて両側の平均を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ConditionalTreeCycleLength.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1};ConditionalTreeCycleLength t(p);
    assert(t.expected(0,2)==3.0L && t.expected(0,1)==2.5L);
}
~~~
{% endraw %}
