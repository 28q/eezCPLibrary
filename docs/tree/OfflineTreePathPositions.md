---
title: 木パスの k 番目の頂点を一括取得
documentation_of: ../../daily/tree/OfflineTreePathPositions.hpp
---

親配列で表した根付き森と頂点対・移動距離の質問列に対し、パス上で指定距離だけ進んだ頂点を求める。

距離は辺の本数で、0 は始点を表す。負の距離、パスの長さ超過、別の木をまたぐ質問は `-1`。

## API

`offline_tree_path_positions(parent, queries)`。親は頂点番号または根を表す `-1`、質問型は `TreePathPositionQuery{from,to,k}`。答えは入力順。親配列、質問頂点の検証は `offline_lca` に従う。

## 計算量

時間 $O((N+Q)\alpha(N))$、領域 $O(N+Q)$。一括 LCA で折り返し点を知り、各質問を片端点の祖先位置に変換する。DFS で保持する現在の根からの経路を添字で直接読む。

```cpp
#include "daily/tree/OfflineTreePathPositions.hpp"
int main() {
    std::vector<int> p={-1,0,0,1};
    std::vector<eez::daily::TreePathPositionQuery> q={ {3,2,2},{2,3,3} };
    return eez::daily::offline_tree_path_positions(p,q) != std::vector<int>{0,3};
}
```
