---
title: 最小費用の有向閉路解消
documentation_of: ../../daily/graph/MinimumFeedbackArcSet.hpp
---

非負の削除費用が付いた有向グラフに対し、残りを有向非巡回にする削除辺集合の最小費用と、そのときのトポロジカル順序を求める。

頂点数は 22 以下、全辺の削除費用の和は符号なし64ビットに収まること。自己ループは必ず削除する。並行辺は個別に扱う。

## 問題例

再構成費用が付いた依存関係から、循環参照がなくなるように最小費用で依存辺を取り除き、残りの実行順を出力する。

## API

`minimum_feedback_arc_set(n, edges)` に `FeedbackArcEdge{from,to,cost}` の列を渡す。結果の `cost` は最少費用、`removed` は削除する入力辺番号、`order` は残るグラフのトポロジカル順序。

## 計算量

時間 $O(N2^N+N^2+M)$、出力を除く領域 $O(2^N+N^2)$。配置済み頂点集合に次の頂点を追加する集合 DP を行う。後ろ向き辺の重み和はビット反転に合わせて更新する。

```cpp
#include "daily/graph/MinimumFeedbackArcSet.hpp"
int main() {
    std::vector<eez::daily::FeedbackArcEdge> e={ {0,1,4},{1,0,2} };
    auto a=eez::daily::minimum_feedback_arc_set(2,e);
    return !(a.cost==2 && a.order==std::vector<int>{0,1});
}
```
