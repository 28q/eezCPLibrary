---
title: 辺追加に対応する二部最大マッチング (IncrementalBipartiteMatching)
documentation_of: ../../daily/graph/IncrementalBipartiteMatching.hpp
---

辺のない二部グラフに左頂点と右頂点を結ぶ辺を順に追加する。各追加の後、最大マッチングと最小頂点被覆を求める。

## 問題例

作業と担当者の割り当て候補が順に増える。現在の候補で同時に割り当てられる作業数の最大値と、その割り当てを確認する。

## API

- `IncrementalBipartiteMatching(left,right)`: 左右の頂点数を指定する。それぞれ 0 始まり。辺は最初はない。負の頂点数は `std::invalid_argument`、照会・挿入で頂点が範囲外なら `std::out_of_range`。
- `insert(u,v)`: 左 `u` と右 `v` を結ぶ辺を追加する。`edge_id` は追加順の $0$ 始まり ID。マッチングが増えない場合も辺は追加され、ID が割り当てられる。`grew` は最大サイズが 1 増えたか。多重辺を許す。
- `size()` は最大マッチングの辺数。`mate_left(u)` と `mate_right(v)` は相手頂点（未対応なら -1）、`matched_edge(u)` は選ばれた元の辺 ID（未対応なら `nullopt`）。`matched_edge` の引数は左頂点。平行辺も ID で区別する。
- `minimum_vertex_cover()` は最小頂点被覆を `left`・`right` の頂点番号列として返す。各列は昇順で、要素数の和は `size()` に等しい。過去の証拠は後続挿入で有効とは限らない。辺の削除・重み付けは扱わない。

## 計算量

全追加の時間 $O((N+M)(F+1))$、最小被覆 $O(N+1)$、領域 $O(1+N+M)$。左右とも頂点がない場合の初期化・空被覆の取得は定数時間。
$N$ は左右あわせた頂点数、$M$ は辺追加数、$F$ は最終的な最大マッチングの辺数。サイズ・マッチ相手の取得は定数時間。 C++20、AVX2 不要です。

未マッチの左頂点から、交互パスで到達できる頂点を記憶する。辺を追加しても増加パスが見つからなければ探索結果を使い回し、見つかれば一度だけ反転して探索状態を作り直す。

```cpp
#include "daily/graph/IncrementalBipartiteMatching.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        IncrementalBipartiteMatching a(2,2);
        a.insert(0,0);
        a.insert(0,1);
        assert(a.insert(1,0).grew);
        assert(a.size()==2 && a.mate_left(0)==1);
}
```
