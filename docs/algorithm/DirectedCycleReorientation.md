---
title: 有向閉路だけを反転して辺向きを合わせる
documentation_of: ../../daily/algorithm/DirectedCycleReorientation.hpp
---

## 問題

向き付きグラフと反転したい辺の0/1列が与えられる。その時点の有向単純閉路の全辺を一度に反転する操作で、目標の辺向きを作る手順を求める。

## API

`directed_cycle_reorient(n,arcs,reverse)` は可否・実行可能な有向閉路の辺番号列（本数最小とは限らない）を返す。

各出力行の辺は順に閉路をなす。平行辺でできる長さ2の閉路も許し、自己辺は許さない。返す手順では指定された各辺を丁度1回反転する。

## 計算量

$N$ は頂点数、$M$ は辺数。 時間 $O(N+M)$、領域 $O(N+M)$。

## なぜ正しいか

1回の閉路反転は各頂点の入次数・出次数を変えない。したがって、反転対象辺だけを初期方向に取ると全頂点で入次数と出次数が等しくなければならない。逆にこの条件なら走査中に再び現れた頂点から有向閉路を切り出せて、全辺を辺素な閉路に分解できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DirectedCycleReorientation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{ {0,1},{1,2},{2,0}}; std::vector<int> flip{1,1,1};
    auto s=directed_cycle_reorient(3,e,flip);assert(s && s->size()==1);
}
~~~
{% endraw %}
