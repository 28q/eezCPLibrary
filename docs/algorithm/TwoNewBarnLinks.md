---
title: 頂点番号の差の二乗費用で高々2辺追加する最小連結費用
documentation_of: ../../daily/algorithm/TwoNewBarnLinks.hpp
---

## 問題

無向道路で結ばれた都市を、番号差二乗の費用で二本まで追加接続し、指定二地点を連結する最小費用。

## API

`two_new_barn_links(n,existing,s,t)`。新道路 $(i,j)$ の費用は $(i-j)^2$、既設は移動無料。工事しなくてもよい。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N)$。

## なぜ正しいか

2 本以下の追加辺で結ぶ経路は、始点・中継・終点の最大三つの既設成分を通る。各都市から始点／終点成分の最も近い番号を左右のスキャンで調べる。中継成分ごとに始点側の最小費と終点側の最小費を別々に合算でき、中継を始点成分に選べば 1 本以下の解も含む。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoNewBarnLinks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{1,3}};
    assert(two_new_barn_links(5,e,0,4)==2);
}
~~~
{% endraw %}
