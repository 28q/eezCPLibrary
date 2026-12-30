---
title: パスグラフに一辺追加後の全頂点対距離分布
documentation_of: ../../daily/algorithm/LineShortcutDistanceHistogram.hpp
---

## 問題

$N$ 駅の一本道に二駅を結ぶ無向の近道を一本追加する。各距離 $d$ について最短距離が $d$ の順序なし駅対数を求める。

## API

`solve(n,x,y)` は 0 始まりの駅 `x,y` に近道を付け、長さ $N$ の頻度列を返す。`a[0]=0`。自己ループ・既存辺に平行な近道でも可。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

近道の両端の間は閉路、それより左右は二本の腕になる。駅対を同じ腕、閉路内、腕と閉路、異なる腕の四群に分ける。腕の各駅から閉路へは、距離の連続区間に各二駅（始点と偶数閉路の対蹠点だけ一駅）が入る。反対の腕へも近道を経由して距離は一ずつ増えるので、どちらも差分配列で区間加算できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LineShortcutDistanceHistogram.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=LineShortcutDistanceHistogram::solve(5,1,3);
    assert(a[1]==5 && a[2]==4 && a[3]==1);
}
~~~
{% endraw %}
