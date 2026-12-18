---
title: 辺追加に対応する全点対最短経路 (IncrementalShortestPaths)
documentation_of: ../../daily/graph/IncrementalShortestPaths.hpp
---

非負重みの有向グラフに辺を追加しながら、任意の始点・終点間の最短距離を求める。同じ最短距離なら、辺数が最小の経路を復元する。

## 問題例

道路を追加するたびに全ての地点間の距離を更新し、その時点の通行経路を問い合わせる。長さ 0 の辺や多重辺も含められる。

## API

- `IncrementalShortestPaths(n,initial={})`: 有向グラフを構築する。辺は `IncrementalShortestArc{from,to,weight}`、重みは非負の `uint64_t`。
- `insert(u,v,w)`: 有向辺を追加し、辺 ID を返す。初期辺と追加辺の入力順で ID を振り、距離を改善しない辺にも ID を振る。
- `metric(u,v)` は `distance,hops`、`walk(u,v)` はさらに辺 ID 列を返す。到達不能または最短距離が `uint64_t` に収まらない場合は `nullopt`。
- 辺の削除や重みの増加は扱わない。辺を重複して追加でき、以前の辺を残す。

## 計算量

初期化（辺なし） $O(N^2)$、初期化（辺あり） $O(N^3+M)$、追加 $O(N^2)$、距離取得 $O(1)$、復元 $O(L)$、領域 $O(N^2)$。
$N$ は頂点数、$M$ は初期辺数、$L$ は復元する経路の辺数。 C++20、AVX2 不要です。

新しい最短経路は追加辺を高々一度使う。旧距離の始点側の列と終点側の行を保存し、その組を比較して全点対を更新する。距離が同じときは辺数を比較する。

```cpp
#include "daily/graph/IncrementalShortestPaths.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<IncrementalShortestArc> arcs{ {0,1,7}, {1,2,8} };
        IncrementalShortestPaths x(3,arcs);
        assert(x.metric(0,2)->distance == 15);
        const auto id = x.insert(0,2,15);
        assert(x.metric(0,2)->hops == 1);
        assert(x.walk(0,2)->edge_ids[0] == id);
}
```
