---
title: 頂点1つを除いた後の強連結性
documentation_of: ../../daily/graph/DirectedVertexFailureSCC.hpp
---

固定された有向グラフで、ある頂点1つを除いたときの強連結性を問い合わせます。
問い合わせ同士は独立で、削除は蓄積しません。平行辺と自己ループを許します。

## API

- `DirectedVertexFailureSCC(n,edges)`：頂点は `[0,n)`。
  範囲外の辺端点や問い合わせは例外です。
- `label_without(v,failed)`：削除後の強連結成分を表すラベル。
  同じ failed に対してのみ比較できます。v=failed なら −1 です。
- `same_without(u,v,failed)`：削除後も同じ強連結成分にあるか。
  u または v が削除される場合は false。
- `component_root(v)`：元の強連結成分で選ばれた根。
  `loop_parent(v,reversed=false)`：元の成分内でのループ入れ子木の親。
  reversed=true は全辺を反転した向きです。根の親は自身です。

強連結成分ごとに、正向き・逆向きの支配木とループ入れ子木を作ります。
ループ入れ子木は DFS の部分木を下から処理し、最小共通祖先で有効にした辺で
連結成分を後ろ向きに併合して構成します。
前処理は O((n+m)log n)、領域は O(m+n log n)、
削除付きの各問い合わせは O(log n) です。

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
