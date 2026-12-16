---
title: 最小カットの束
documentation_of: ../../daily/graph/MinimumCutLattice.hpp
---

固定した始点 s・終点 t と最大流から、全ての最小カットの共通部分・和集合や、
頂点をどちら側に置くか固定した場合の実現可能性を求めます。

## API

- `MinimumCutLattice(n,s,t,edges)`：`Edge{u,v,capacity,flow}` を入力順に指定。
  容量と流量は符号なし64ビットです。流量保存則と残余グラフを確認し、
  最大流でない入力は例外です。並列辺・自己ループも許します。
- `value()`：符号付き128ビットの最大流値。
  `component(v)`：残余グラフの強連結成分ID。
  `side(v)`：最小カット全体で常に始点側、常に終点側、両方あり、のいずれかです。
- `crossing(edge_id)`：元の有向辺が始点側から終点側へ横切るかを分類します。
  正容量なら `never`、`always`、`maybe` のいずれか。容量0は分類対象外で
  `nullopt` です（横切れないという意味ではありません）。
- `pinned_extremes(in,out)`：始点側・終点側に固定する頂点列を渡します。
  条件を満たす最小カットがなければ `nullopt`、あれば頂点順の0/1マスク
  `minimum`・`maximum` を返します。大小は始点側集合の包含関係です。
- `is_minimum_cut(mask)`：始点側マスクが最小カットか判定します。非零は始点側です。

最小カットの始点側は、正の残余容量の辺をたどって閉じた集合です。
残余強連結成分を縮約し、固定した始点側から順方向、終点側から逆方向に閉包します。
構築と領域は O(n+m)、頂点・辺分類は O(1)。
カット判定は O(n+m)、固定つきの問い合わせは固定件数を k として O(n+m+k) です。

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
