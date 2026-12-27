---
title: 円周上で反射するアリの個体別位置を求める
documentation_of: ../../daily/algorithm/CircularBouncingAnts.hpp
---

## 問題

円周上の相異なる位置にラベルつきのアリがいて、速さ1で進む。衝突すると両者が同時に反転する。時刻 $T$ での全ての個体の位置を求める。

## API

`circular_bouncing_ants(circumference,p,clockwise,time)` は入力番号順の到着座標を返す。

座標は 0 以上、周長未満。clockwise は0/1、時刻は uint64_t。ちょうど衝突時なら両者に同一座標を返す。直線の両端から落ちるモデルとは異なる。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

身元を無視した位置は衝突せずにすれ違った場合と同じ。実際の円順は保たれるが、原点をまたいだ正味人数だけラベルと整列後座標の対応がずれる。各直進軌道が原点を通った符号付き回数を人数で割った余りだけ求めるため、非常に長い時間でも追跡できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularBouncingAnts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> x{1,9};std::vector<int> right{1,1};
    auto p=circular_bouncing_ants(10,x,right,2);assert(p[0]==3 && p[1]==1);
}
~~~
{% endraw %}
