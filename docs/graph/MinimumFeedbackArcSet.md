---
title: 有向グラフを非巡回にする最小重み辺集合
documentation_of: ../../daily/graph/MinimumFeedbackArcSet.hpp
---

非負の削除費用が付いた有向グラフに対し、残りを有向非巡回にする削除辺集合の最小費用と、そのときのトポロジカル順序を求める。

頂点数は $0$ 以上 $22$ 以下（範囲外は `std::invalid_argument`）。全辺の削除費用の和は符号なし64ビットに収まること。自己ループは費用 0 でも必ず削除し、平行辺は入力 ID ごとに扱う。
範囲外の頂点は `std::out_of_range`、費用の総和が表現範囲を超えれば `std::overflow_error`。総和が `UINT64_MAX` と等しい入力も有効。

## 問題例

再構成費用が付いた依存関係から、循環参照がなくなるように最小費用で依存辺を取り除き、残りの実行順を出力する。

## API

`minimum_feedback_arc_set(n, edges)` に `FeedbackArcEdge{from,to,cost}` の列を渡す。結果の `cost` は最小費用、`order` は残るグラフのトポロジカル順序。`removed` はその順序で後ろ向きの辺とループの入力 ID（入力順）。
最小化するのは費用であり、同じ費用の解の中で削除本数を最小化するとは限らない。頂点 0 個なら費用 0・両列空。

## 計算量

時間 $O(N2^N+M)$、出力を除く領域 $O(2^N)$。平行辺を重み行列にまとめる $O(N^2+M)$ の時間はこの上界に含む。配置済み頂点集合に次の頂点を追加する集合 DP を行う。連続するビットマスクの反転総数は $O(2^N)$ なので、後ろ向き辺の重み和の更新も全体で $O(N2^N)$。

```cpp
#include "daily/graph/MinimumFeedbackArcSet.hpp"
int main() {
    std::vector<eez::daily::FeedbackArcEdge> e={ {0,1,4},{1,0,2} };
    auto a=eez::daily::minimum_feedback_arc_set(2,e);
    return !(a.cost==2 && a.order==std::vector<int>{0,1});
}
```
