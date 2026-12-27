---
title: 全駅対の総移動距離を最も縮める新設道路を選ぶ
documentation_of: ../../daily/algorithm/TotalRoadDistanceShortcut.hpp
---

## 問題

平面上の駅と既存の道路が与えられる。未接続の二駅を一本の直線道路で結んだとき、駅対間の最短距離の総減少が最大となる候補を求める。

## API

`choose(points, roads, minimum_saving=1, eps=1e-12L)`。整数座標、連結な無向道路網に限る。未接続対から選び `Result{u,v,saving,length}` を返す。有意な短縮（下限を超える）がなければ `nullopt`。絶対誤差 `eps` 内の同率は新道が短い順、次に辞書順。

## 計算量

地点数 $N$ のとき時間 $O(N^4+M)$、空間 $O(N^2)$。

## なぜ正しいか

新道の追加で最短路が短くなるなら、非負長なので新道を一度だけ通る最短路が存在する。各駅対で古い距離と新道を両向きに使う二候補の最小を取り、順不同の全駅対でその改善を足す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TotalRoadDistanceShortcut.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=TotalRoadDistanceShortcut;
    auto r=R::choose({{0,0},{2,3},{4,0}},{{0,1},{1,2}});
    assert(r && r->u==0 && r->v==2 && r->saving>3);
}
~~~
{% endraw %}
