---
title: 木パスの k 番目の頂点を一括取得
documentation_of: ../../daily/tree/OfflineTreePathPositions.hpp
---

親配列で表した根付き森と頂点対・移動距離の質問列に対し、パス上で指定距離だけ進んだ頂点を求める。

距離は辺の本数で、0 は始点を表す。負の距離、パスの長さ超過、別の木をまたぐ質問は `-1`。

## API

`offline_tree_path_positions(parent, queries)`。親は $0$ 始まりの頂点番号または根を表す `-1`。質問型は `TreePathPositionQuery{from,to,k}`。
`vector<int>` を照会の入力順に返します。質問の端点が範囲外なら、$k$ の値にかかわらず例外です。親の番号が範囲外なら `std::out_of_range`、親に循環があれば `std::invalid_argument`。照会が空でも親配列は検査・走査する。
この一括 API の負の $k$ は $-1$ ですが、`TreePathLift` の負の $k$ は例外です。

## 計算量

頂点数 $N\ge1$、照会数 $Q$ として時間 $O((N+Q)\alpha(N))$、領域 $O(N+Q)$。空の森に有効な照会はなく、両入力とも空なら定数時間。一括 LCA で折り返し点を知り、各質問を片端点の祖先位置に変換する。DFS で保持する現在の根からの経路を添字で直接読む。

```cpp
#include "daily/tree/OfflineTreePathPositions.hpp"
int main() {
    std::vector<int> p={-1,0,0,1};
    std::vector<eez::daily::TreePathPositionQuery> q={ {3,2,2},{2,3,3} };
    return eez::daily::offline_tree_path_positions(p,q) != std::vector<int>{0,3};
}
```
