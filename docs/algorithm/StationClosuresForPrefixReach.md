---
title: 到達駅を番号の先頭区間と一致させる最少閉鎖数
documentation_of: ../../daily/algorithm/StationClosuresForPrefixReach.hpp
---

## 問題

無向網が与えられる。全ての $k$ に対して、駅 $0$ から到達できる駅集合が先頭 $k$ 駅とちょうど一致するように閉鎖する駅数の最小値を求める。

## API

`minimum(n, roads)` は長さ $N$ の配列を返す。`a[k-1]` は駅 $0$ から到達可能な集合が $[0,k)$ になるための最少閉鎖数。同じ辺の重複や自己辺は許す。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

先頭 $k$ 駅の誘導部分グラフが非連結なら、外部を削除しても指定した集合だけで連結にはできない。連結なら、その外にある直接隣接点を全て削除することが必要十分。駅を番号順に有効にして成分を併合し、未有効の外側頂点を最初に見たときだけ境界数を増やす。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StationClosuresForPrefixReach.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=StationClosuresForPrefixReach;std::vector<P::Edge> e{{0,2},{1,2}};
    auto a=P::minimum(3,e);assert(a[0]==1 && a[1]==-1 && a[2]==0);
}
~~~
{% endraw %}
