---
title: 同色頂点の全後継が同色となる頂点彩色の最大色数
documentation_of: ../../daily/algorithm/UniformSuccessorStationColors.hpp
---

## 問題

有向路線網が与えられる。同じ色の出発駅から一辺で進める全ての駅が同色になるように、色数を最大化して駅を分類する。最大色数のうち辞書順最小の色列を求める。

## API

`classify(n, arcs)` は駅番号順の色列を返す。有向辺の重複・自己辺・出辺なしを許す。「同じ出発色なら全ての行先が同色」という固定規則のみを扱う。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

一つの駅から複数の行先へ出れば、それらの色は必ず一致する。さらに二つの出発色が等しくなったとき、それぞれに行先があれば、その代表行先同士も等しくなる。併合のたびこの一組だけを追加する。他の同色化は行わないため、どの実現にも必要な併合だけで規則を満たす。最初に現れた類から整数を振ると辞書順最小。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformSuccessorStationColors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=UniformSuccessorStationColors;std::vector<P::Arc> e{{0,1},{0,2},{1,3},{2,0}};
    auto a=P::classify(4,e);assert(a[1]==a[2] && a[3]==a[0] && a[1]!=a[0]);
}
~~~
{% endraw %}
