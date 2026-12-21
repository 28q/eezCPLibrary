---
title: 最近傍の異なるラベルを k 個求める (NearestSourceLabels)
documentation_of: ../../daily/graph/NearestSourceLabels.hpp
---

各始点にラベルが付いている有向グラフで、頂点ごとに、
始点からその頂点への有向距離が近い異なるラベルを最大 $k$ 個求める。逆向きの距離ではない。
同じラベルに複数の始点があるときは、そのうち最も近い始点の距離を使います。
例えば頂点ごとに禁止ラベルが 1 個なら、上位 2 個から禁止されていないものを選べます。

```cpp
#include "daily/graph/NearestSourceLabels.hpp"

int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::pair<int, long long>>> g(3);
    g[0].emplace_back(2, 3);
    g[1].emplace_back(2, 1);
    std::vector<LabelledSource> sources;
    sources.push_back({0, 7, 0});
    sources.push_back({1, 4, 2});
    auto best = nearest_source_labels(g, sources, 2);
    // 頂点 2 は両ラベルまで距離 3。同着はラベル 4 が先。
    return best[2] != std::vector<std::pair<long long, int>>{ {3, 4}, {3, 7} };
}
```

## API

名前空間は `eez::daily` です。

- `LabelledSource{int vertex, int label, long long distance = 0}`:
  始点、ラベル、初期距離。ラベルは負の整数でも構いません。
- `nearest_source_labels(graph, sources, k)`:
  `graph` は `std::vector<std::vector<std::pair<int, long long>>>`。
  各辺を「終点、重み」の順で渡します。
  `sources` は `std::span<const LabelledSource>` です。
  戻り値は、頂点ごとに「距離、ラベル」を昇順に並べた配列です。

頂点は 0 始まりで、頂点数は `int` の範囲内、`k >= 0` とします。
辺の重みと初期距離は 0 以上です。多重辺、自己ループ、重み 0 の辺を許します。
候補が足りなければ実際に届くラベルだけを返す。`k = 0` なら始点列も辺も走査せず、各頂点の結果は空。
返すのは始点 ID や経路ではなく、初期距離を加えた距離とラベル。端点・重み・$k$ の正当性は前提です。一部は `assert` で確認しますが、到達しない辺まで実行時に検査するわけではありません。
`LLONG_MAX` までの距離は返し、それを超える経路は候補に含めません。

## 仕組みと計算量

多始点 Dijkstra を使い、距離が同じ候補はラベル順に処理します。
頂点に同じラベルが確定済みなら、その候補の探索を止めます。
異なる k 個のラベルが確定済みの場合も、探索を続ける必要はありません。
どの辺列を続けても、先に到着した k 個のラベルも同じ辺列を進めば
距離・ラベル順で元の候補以下になり、その候補は上位 k 個に入りません。

頂点数 $N$、辺数 $M$、初期候補数 $S$、$H=S+kM$ とする。
時間は $O(N+H\log H)$、結果を含む追加領域は $O(N+H)$。優先度付きキューへの登録数が $1$ 以下なら時間 $O(N)$。
$k=0$ では時間・領域とも $O(N)$（$N=0$ なら定数）。
C++20 で動作し、AVX2 は不要です。
