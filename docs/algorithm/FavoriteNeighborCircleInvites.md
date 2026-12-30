---
title: 機能グラフの後継頂点が円周隣接する最大頂点集合
documentation_of: ../../daily/algorithm/FavoriteNeighborCircleInvites.hpp
---

## 問題

各人が他の一人を指名する。招待された全員が指名相手の隣に座れる一つの円卓の最大人数を求める。

## API

`favorite_neighbor_circle_invites(favorite)`。番号は 0 始まりで自己指名不可。空入力は空列。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

指名を辿ると各成分は一つの閉路に入る。長さ 3 以上の閉路では両隣が使い切られるのでそれだけを招く。相互指名の二人には両端に最長の入枝鎖を 1 本ずつ足せ、この形の組を全て一列につないで円を閉じられる。両形の人数を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FavoriteNeighborCircleInvites.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=favorite_neighbor_circle_invites({2,2,1,2});
    assert(p.size()==3);
}
~~~
{% endraw %}
