---
title: 交差する円板集合から露出している同色対を削除する最大個数
documentation_of: ../../daily/algorithm/ExposedDiscPairRemoval.hpp
---

前後順に重なる色付き円板がある。手前の残り円板と内部が重ならない二枚は同色なら同時に消せる。最大何枚を消せるか、その手順を求める。

## API

`exposed_disc_pair_removal(discs)`。先頭が手前、24枚以下、座標と半径の絶対値は1億以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExposedDiscPairRemoval.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=exposed_disc_pair_removal({{0,0,1,3},{2,0,1,3}});assert(z.size()==1);
}
~~~
{% endraw %}

## 正当性

各円を覆う先行円の集合を二乗距離で求める。残存集合から露出・同色の対のみを消し、残集合が同じ局面を同一視して全候補の最大を得る。

## 計算量・制約

訪問状態数 $S$ に対し時間 $O(SN^2)$、空間 $O(2^N+N)$。
