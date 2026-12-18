---
title: 有向辺追加とオンライン到達可能性 (IncrementalReachability)
documentation_of: ../../daily/graph/IncrementalReachability.hpp
---

初期有向グラフと有向辺の追加列が与えられる。追加のたびに、任意の頂点対の到達可能性や、新しく到達可能になった頂点対の数を求める。

## 問題例

依存関係を一つずつ追加するとき、新たに間接依存へ入った組の数を求めながら、任意の二点間の到達を判定する。

## API

- `IncrementalReachability(n, initial = {})`: 頂点数と初期有向辺を渡す。長さ $0$ の道を含め、頂点は最初から自身へ到達できる。
- `add_edge(u,v)`: 有向辺を追加して、新たに到達可能になった順序付き対の数を `uint64_t` で返す。閉路・平行辺・自己ループを許す。追加前から到達可能なら、新しく到達可能になる対はなく差分は 0。初期辺と追加辺の実体は保持しません。
- `reachable(u,v)`、`reachable_count_from(u)`、`reachable_pairs()`: 到達判定、始点からの到達頂点数、全順序付き対の数。
- `reachable_vertices(u)`: 到達頂点の ID を昇順に返す。列挙や全対数には自分自身も含む。辺の削除・実経路の復元は対象外。

負の頂点数は std::invalid_argument、範囲外の頂点は std::out_of_range。空グラフの全対数は 0 で、有効な頂点照会・追加はない。

## 計算量

空からの構築 $O(NB)$、初期辺付き構築 $O(M+N^2 B)$、追加 $O(N+PB)$、到達・個数クエリ $O(1)$、列挙 $O(B+L)$、領域 $O(1+NB)$。
$N$ は頂点数、$M$ は初期辺数、$B=\lceil N/64\rceil$、$P$ は追加前に追加辺の始点へ到達できた頂点数、$L$ は列挙の出力長です。初期辺列を渡しても空なら、全点対の推移閉包のループを省きます。すでに到達可能な辺の追加は $O(1)$。到達行列を保持するため、中規模頂点数向けです。 C++20、AVX2 不要です。

追加辺の始点に既に到達できた頂点のビット列に、追加辺の終点が既に到達できた頂点のビット列を OR する。新しい単純路は追加辺を高々一度通る。

```cpp
#include "daily/graph/IncrementalReachability.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    IncrementalReachability graph(4);
    assert(graph.add_edge(0, 1) == 1);
    assert(graph.add_edge(1, 2) == 2);
    assert(graph.reachable(0, 2) && graph.reachable_count_from(0) == 3);
}
```
