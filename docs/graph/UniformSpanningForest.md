---
title: 一様全域森の乱択生成 (UniformSpanningForest)
documentation_of: ../../daily/graph/UniformSpanningForest.hpp
---

無向多重グラフが与えられる。各連結成分の辺 ID 付き全域木を、それぞれ一様に選んで全域森を求める。

## 問題例

平行辺を区別したネットワークから、全域木を偏りなくサンプリングする。連結でなければ各連結成分を別に処理する。

## API

- `sample_uniform_spanning_forest(n,edges,rng)`: `edges[i]` は端点の組。呼び出し側の一様乱数生成器 `rng` を参照で渡す。頂点番号は 0 始まり。負の頂点数は std::invalid_argument、不正な端点は std::out_of_range。
- `roots`: 各連結成分の頂点 ID 最小の根。孤立頂点も根になる。`roots` はその頂点 ID の昇順。
- `parent[v]` と `parent_edge[v]`: 根へ向かう親と辺 ID。根ではそれぞれ `-1` と入力辺数。
- `edges`: 採用された入力辺 ID の列。列の順序は未規定。自己ループはランダムウォークの候補からも除く。平行辺は別の辺 ID として等しく扱う。空グラフなら全配列が空。
- 各頂点で非ループの隣接辺 ID から一様に選ぶ。隣接頂点の集合から一様に選ぶわけではなく、平行辺が多い行き先はその本数だけ選ばれやすい。一様な乱数源を仮定して各全域木が一様になる。乱数シードだけで異なる標準ライブラリ間の出力一致は保証しない。

## 計算量

時間 $O(N+M+S)$、領域 $O(N+M)$。
$N,M$ は入力の頂点数・辺数、$S$ は実行したランダムウォークのステップ数です。枝の一様選択を定数時間とみなす。$S$ は乱数生成器の呼び出し回数ではなく、選んだ非ループ辺を実際に進んだ回数。一回の枝選択で分布変換が乱数生成器を複数回呼ぶ場合がある。$S$ の期待値はグラフに依存し、決定的なステップ上限は設けません。根に達した時点より遅く停止することはないため、ステップ数の期待値は各頂点からその成分の根への期待到達時間の総和以下です。

参考：[Wilson の原論文](https://www.cs.cmu.edu/~15859n/RelatedWork/RandomTrees-Wilson.pdf)。 C++20、AVX2 不要です。

Wilson 法で、すでに張った木に達するまでランダムウォークし、ループを消去した道を木へ加える。非ループ辺だけで既に木になっている成分は一意で、乱数を使わない。ループ付きの孤立点でも同じ。

```cpp
#include "daily/graph/UniformSpanningForest.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    std::mt19937 rng(17);
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2}, {2, 0} };
    const auto forest = sample_uniform_spanning_forest(3, edges, rng);
    assert(forest.edges.size() == 2 && forest.roots == std::vector<int>{0});
}
```
