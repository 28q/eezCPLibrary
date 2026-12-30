---
title: 木の下降辺と各頂点から根への辺の重み更新・最短路
documentation_of: ../../daily/algorithm/EditableDownwardAndDepotRoads.hpp
---

## 問題

木の辺は親から子へ一方通行で、各非根駅から根に戻る専用道路もある。運賃の変更と任意二駅間の最短旅費を処理する。

## API

`EditableDownwardAndDepotRoads(parent,down,back)`。親から子への料金は `set_down(child,cost)`、子から根への直通料金は `set_back(child,cost)` で変更する。`fare(s,t)` は 64 bit 非負費用。根自身の料金は無視する。

## 計算量

構築時間・空間 $O(N)$、更新・問い合わせ各 $O(\log N)$。

## なぜ正しいか

下るだけで目的地に着く場合は親からの根距離の差。根に戻る場合は、出発駅 $s$ の子孫 $z$ まで下り、専用路で根へ戻り、目的地まで下れば十分である。$d(z)+back(z)$ の部分木最小値を保持する。親辺の更新は部分木の根距離一括加算、帰還路の更新は一点更新になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EditableDownwardAndDepotRoads.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    EditableDownwardAndDepotRoads q({-1,0,0},{0,3,7},{0,2,4});
    assert(q.fare(1,2)==9);q.set_back(1,1);assert(q.fare(1,2)==8);
}
~~~
{% endraw %}
