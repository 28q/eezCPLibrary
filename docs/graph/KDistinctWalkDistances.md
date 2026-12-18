---
title: 相異なる歩道長の小さい方から K 個 (KDistinctWalkDistances)
documentation_of: ../../daily/graph/KDistinctWalkDistances.hpp
---

非負長の有向辺を持つグラフ、始点、整数 $K$ が与えられる。各頂点へ到達する歩道の長さを重複なしで並べ、小さい方から高々 $K$ 個求める。

## 問題例

最短距離と、それより厳密に長い次の距離を求める。最短経路が複数あっても、同じ距離は一度だけ数える。長さ 0 の閉路があっても、距離の順位は変わらない。

## API

- `KDistinctWalkDistances(n,arcs,source,k)`: 長さは非負の `uint64_t`。頂点や辺を繰り返し使用可。$K>0$ なら始点の第 0 位は長さ 0 の空歩道。$K=0$ なら全頂点で結果は空。
- `count(v)` は得られた異なる長さの個数。`distance(v,rank)` と `walk(v,rank)` は 0 始まりの順位で、長さまたはその実現例の入力順辺 ID 列。順位範囲外なら `nullopt`。頂点番号が範囲外なら `std::out_of_range`（$K=0$ でも始点と辺の端点を検査）。
- `uint64_t` に収まる長さだけを対象とする。同じ長さの歩道が複数ある場合は一つを返すが、同長の候補間で辺 ID 順などの優先順位は保証しない。歩道そのものを重複込みで列挙する用途とは異なる。

## 計算量

時間 $O(N+M+KM\log(KM+2))$、構築領域 $O(N+M+KN+KM)$、保持領域 $O(N+KN)$、復元 $O(L)$。
$N$ は頂点数、$M$ は辺数、$K$ は希望個数、$L$ は復元する歩道の辺数。長さ・個数の取得は定数時間。 C++20、AVX2 不要です。

Dijkstra 法を拡張し、各頂点で異なる距離を高々 $K$ 個確定する。ある接頭歩道に異なる短い長さが既に $K$ 個あれば、同じ接尾歩道を付けた結果も順位の対象外になる。

```cpp
#include "daily/graph/KDistinctWalkDistances.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<DistinctWalkArc> edges{ {0,0,0}, {0,1,3}, {0,1,3}, {1,1,2} };
        const KDistinctWalkDistances x(2,edges,0,3);
        assert(x.distance(1,0)==3 && x.distance(1,1)==5 && x.distance(1,2)==7);
}
```
