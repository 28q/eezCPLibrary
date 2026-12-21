---
title: 辺追加に対応する全点対最短経路 (IncrementalShortestPaths)
documentation_of: ../../daily/graph/IncrementalShortestPaths.hpp
---

非負重みの有向グラフに辺を追加しながら、任意の始点・終点間の最短距離を求める。同じ最短距離なら、辺数が最小の経路を復元する。

## 問題例

道路を追加するたびに全ての地点間の距離を更新し、その時点の通行経路を問い合わせる。長さ 0 の辺や多重辺も含められる。

## API

- `IncrementalShortestPaths(n,initial={})`: 有向グラフを構築する。辺は `IncrementalShortestArc{from,to,weight}`、重みは非負の `uint64_t`。
- `insert(u,v,w)`: 有向辺を追加し、辺 ID を返す。初期辺と追加辺の入力順で ID を振り、点対の $(距離,辺数)$ を改善しない辺にも ID を振り、その場合は行列を更新しない。
- `metric(u,v)` は `distance,hops`、`walk(u,v)` はさらに辺 ID 列を返す。到達不能または最短距離が `uint64_t` に収まらない場合は `nullopt`。最短距離が `UINT64_MAX` ちょうどなら有効。$u=v$ は距離・辺数とも $0$、辺列は空。頂点が範囲外なら `std::out_of_range`。
- 辺の削除や重みの増加は扱わない。辺を重複して追加でき、以前の辺も候補とした結果を保つ。ただし入力辺の一覧を保存する API はなく、必要なら呼び出し側で辺 ID と対応づける。

## 計算量

初期化（辺なし） $O(N^2)$、初期化（辺あり） $O(N^3+M)$。追加は最悪 $O(N^2)$、追加辺が両端間の最適値を改善しなければ $O(1)$。距離取得 $O(1)$、復元 $O(L)$、保持領域 $O(N^2)$。辺を含まない経路の復元と、経路なしの判定は定数時間。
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
