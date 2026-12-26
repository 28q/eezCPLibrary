---
title: 指示リストの部分列だけを使い目的地へ到達する最安の辺列
documentation_of: ../../daily/algorithm/ScheduledRoadSubsequence.hpp
---

## 問題

有向辺の時系列の利用権から任意の部分列を選んで歩き、指定の終点への最小費用と採用時刻の証拠を返す。

## API

`scheduled_road_subsequence(n, edges, permits, source, target)`。`ScheduledRoad{from,to,cost}` の費用は符号付き 32 bit、許可列は 0 始まりの辺 ID。`optional<ScheduledSubpath>` の `.cost` と `.positions` を返す。負辺を許す。

## 計算量

$N$ 都市、$M$ 辺、$K$ 個の利用機会に対して時間・空間 $O(N+M+K)$（入力を含む）。

## なぜ正しいか

先頭から $i$ 個の機会までに各都市へ着く最安値を持つ。次の辺 $(u,v)$ を使うなら、直前の $u$ の値に費用を足して $v$ を緩和する。使わない状態はそのまま。許可列の一要素を重ねて使うことはなく、負辺や自己ループでも成立する。改善ごとに前の証拠への永続リンクを一件作り、後の更新で証拠が上書きされないようにする。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ScheduledRoadSubsequence.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=scheduled_road_subsequence(3,{{0,1,4},{1,2,-6}}, {1,0,1},0,2);
    assert(r && r->cost==-2 && r->positions==std::vector<int>({1,2}));
}
~~~
{% endraw %}
