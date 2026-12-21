---
title: 頂点1つを除いた後の強連結性
documentation_of: ../../daily/graph/DirectedVertexFailureSCC.hpp
---

固定された有向グラフと除去する一頂点、照会する二頂点に対して、除去後に二頂点が同じ強連結成分に属するかを求める。
問い合わせ同士は独立で、削除は蓄積しません。平行辺と自己ループを許します。

## API

- `DirectedVertexFailureSCC(n,edges)`：頂点は `[0,n)`。
  範囲外の辺端点・照会頂点は `std::out_of_range`。負の頂点数は `std::invalid_argument`、`INT_MAX` 頂点は `std::length_error`。空グラフの構築は可能だが有効な頂点照会はない。
- `label_without(v,failed)`：削除後の強連結成分を表すラベル。
  同じ `failed` に対してしか比較できません。ラベルは連番の成分番号や、除去後の成分サイズではありません。
  `v=failed` なら $-1$。その場合は同じ頂点同士を比較しても `same_without` は偽です。
- `same_without(u,v,failed)`：削除後も同じ強連結成分にあるか。
  u または v が削除される場合は false。
- `size()`：元の頂点数。
- `component_root(v)`：元の強連結成分で選ばれた根。削除後の根ではありません。
  `loop_parent(v,reversed=false)`：元の成分内でのループ入れ子木の親。
  reversed=true は全辺を反転した向きです。根の親は自身です。

強連結成分ごとに、正向き・逆向きの支配木とループ入れ子木を作ります。
ループ入れ子木は DFS の部分木を下から処理し、最小共通祖先で有効にした辺で
連結成分を後ろ向きに併合して構成します。
頂点数 $N$、辺数 $M$ として、$N\ge2$ の前処理は $O((N+M)\log N)$。構築中のピーク領域は $O(M+N\log N)$、構築後の索引は $O(N\log N)$（元の隣接リストは保持しない）。
削除付きの照会は $N\ge2$ で $O(\log N)$。$N=1$ なら構築時間 $O(M)$（辺がなければ定数時間）で、保持領域と照会時間は定数。空グラフの構築・領域は定数で、有効な照会はない。照会頂点と除去頂点の元の成分が異なれば `label_without` は定数時間。`component_root` と `loop_parent` は $O(1)$。

```cpp
#include <cassert>
#include "daily/graph/DirectedVertexFailureSCC.hpp"
int main(){
    const std::pair<int,int> edges[] = { {0,1}, {1,0}, {1,2}, {2,1} };
    const eez::daily::DirectedVertexFailureSCC scc(3,edges);
    assert(!scc.same_without(0,2,1));
    assert(scc.same_without(0,1,2));
}
```

削除後の成分の特徴づけは
[Georgiadis, Italiano, Parotsidis, Strong Connectivity in Directed Graphs under Failures, Theorem 6.7](https://arxiv.org/abs/1511.02913)
を参照してください。
