---
title: 全ての部分木を最小の座標幅で区間表示する
documentation_of: ../../daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp
---

## 問題

根付き木の祖先子孫には包含、異なる枝には交わらない整数区間を割り当てる。使う最大整数を最小化した区間を構成する。

## API

`assign(parent)`。各頂点について 1 始まり整数の閉区間を返す。長さ1の鎖部では親子の区間が等しくてもよい。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

互いに異なる葉は必ず互いに素な区間を必要とするので、少なくとも葉数個の座標が必要。DFS 順の葉に連番を付けると、各部分木の葉は連続する。最小と最大をその区間にすれば下限を達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=MinimumWidthLeafSubtreeIntervals::assign({-1,0,0,1});
    assert(a[0].first==1 && a[0].second==2 && a[1]==a[3]);
}
~~~
{% endraw %}
