---
title: 最小カットの束
documentation_of: ../../daily/graph/MinimumCutLattice.hpp
---

相異なる始点・終点を持つ有向ネットワークと最大流の証明が与えられる。
最小カットすべてでの頂点・辺の分類と、頂点の所属側を固定した場合の最小・最大の始点側集合を求める。

## API

- `MinimumCutLattice(n,s,t,edges)`：`Edge{u,v,capacity,flow}` を入力順に指定。
  辺ごとの容量と流量は符号なし64ビット。容量制約・流量保存・残余グラフを検査する。
  容量・保存則の違反、最大流でない入力、無効な始点・終点は `std::invalid_argument`。辺端点の範囲外は `std::out_of_range`。最大流そのものを再計算する API ではない。平行辺・自己ループ・容量 0 を許す。
- `value()`：符号付き128ビットの最大流値。
  `component(v)`：残余グラフの強連結成分ID。
  `side(v)`：最小カット全体で常に始点側 `always_source`、常に終点側 `always_sink`、または両方が可能な `free`。
- `crossing(edge_id)`：元の有向辺が始点側から終点側へ横切るかを分類します。
  正容量なら `never`、`always`、`maybe` のいずれか。容量0は分類対象外で
  `nullopt` です（横切れないという意味ではありません）。
- `pinned_extremes(in,out)`：始点側・終点側に固定する頂点列を渡します。
  固定を満たすために元の最小カット値を増やすことはない。固定頂点の重複は可。範囲外の固定頂点は `std::out_of_range`。同じ頂点を両側に固定するなど、条件を満たす最小カットがなければ `nullopt`、あれば頂点順の0/1マスク
  `minimum`・`maximum` を返します。大小は始点側集合の包含関係です。
- `is_minimum_cut(mask)`：長さ $N$ のバイト列で、非零は始点側。長さ違いは `std::invalid_argument`、始点が含まれない場合や終点を含む場合は `false`。

最小カットの始点側は、正の残余容量の辺をたどって閉じた集合です。
残余強連結成分を縮約し、固定した始点側から順方向、終点側から逆方向に閉包します。
構築と領域は O(n+m)、頂点・辺分類は O(1)。
頂点数 $N$、元の辺数 $M$、縮約後に保持する残余弧数 $D$（重複を含む）とする。構築は $O(N+M)$。カット判定は $O(N+D)$、固定件数 $P$（重複込み）の問い合わせは $O(N+D+P)$。どちらの照会も入力辺ごとの流量を再計算しない。

```cpp
#include <cassert>
#include "daily/graph/MinimumCutLattice.hpp"

int main() {
    using L=eez::daily::MinimumCutLattice;
    const L::Edge edges[] = { {0,1,1,1}, {1,2,1,1} };
    const L lattice(3,0,2,edges);
    const auto cuts = lattice.pinned_extremes();
    assert(cuts && !cuts->minimum[1] && cuts->maximum[1]);
    assert(lattice.crossing(0) == L::Crossing::maybe);
}
```

参考: [Picard–Queyranne, On the structure of all minimum cuts in a network and applications](https://publications.polymtl.ca/5993/)。
