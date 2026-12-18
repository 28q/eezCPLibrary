---
title: マンハッタン距離の最小全域木
documentation_of: ../../daily/geometry/ManhattanMST.hpp
---

整数座標の点列に対して、マンハッタン距離を辺重みとする完全グラフの最小全域木と、その総重みを求める。 完全グラフの全辺は列挙しない。

## API

`eez::daily` 名前空間にあります。

- `ManhattanPoint{x, y}`：各座標は符号付き64ビット整数。同一座標の点も別頂点です。
- `manhattan_mst_candidates(points)`：元の重みを変えない完全グラフの最小全域木を少なくとも1つ含む $O(N)$ 本の候補辺。全辺やすべての最小全域木の列挙ではない。
  各 `ManhattanEdge` は入力順の0始まり頂点番号 `from, to` と重み `weight` を持ちます。
  辺は無向ですが同じ組が複数回現れることがあります。重みの型は `__uint128_t` です。
- `manhattan_mst(points)`：最小全域木の辺列 `edges` と、その重みの合計 `weight` を返します。
  $N\ge1$ なら選ばれた辺数は $N-1$。同じ重みの解が複数ある場合、特定の頂点番号順の木は保証しない。
  空入力と1点では辺なし、重み0。合計も `__uint128_t`。

両方とも `std::span<const ManhattanPoint>` を受け取る。$N\ge2$ で時間 $O(N\log N)$、領域 $O(N)$。$N\le1$ は定数時間・空間。
符号付き128ビットに拡張してから座標を回転・変形するため、64ビット座標の端点も扱えます。
GCC / Clang の128ビット整数拡張を使いますが、SIMDは不要です。

```cpp
#include "daily/geometry/ManhattanMST.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<ManhattanPoint> points{ {0, 0}, {3, 0}, {3, 2}, {0, 0} };
    const auto tree = manhattan_mst(points);
    assert(tree.weight == 5 && tree.edges.size() == 3);
}
```

## アルゴリズム

点ごとに、境界をどちらか一方にだけ含む8個の八分領域から最寄り点を探します。
4回の回転と座標の交換で、各探索を y と x−y の順位による Fenwick 木の最小値取得に帰着します。
同一座標は先に重み0の辺でつなぎ、各座標の代表だけを掃き出しに使います。

同じ半開領域内の異なる2点間の距離は、原点役の点からそれらへの距離の最大値より真に小さくなります。
そのため、完全グラフでカットを横切る最小辺と同じ重みの候補辺が、任意のカットに存在します。
候補辺に Kruskal 法を適用すれば、元の完全グラフの最小全域木が得られます。

参考：[Zhou・Shenoy・Nicholls, Efficient minimum spanning tree construction without Delaunay triangulation](https://users.ece.northwestern.edu/~haizhou/publications/zhou02ipl.pdf)。
検証：[Manhattan MST](https://judge.yosupo.jp/problem/manhattanmst)。
