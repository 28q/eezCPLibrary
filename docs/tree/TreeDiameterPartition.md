---
title: 直径上限を満たす最少辺切断
documentation_of: ../../daily/tree/TreeDiameterPartition.hpp
---

非負辺長付きの森と直径上限に対し、残る全ての連結成分の直径が上限以下になる最少本数の切断辺を求める。

辺長は 0 を許す。長さは符号付き64ビット、上限は非負。残す枝同士の距離の判定は、和を作らずに差で比較する。

## 問題例

木状の通信網を分割し、同じ分割内のどの二地点間の距離も上限以下にしながら、切断する回線数を最小化する。

## API

`partition_tree_diameter(n, edges, max_diameter)` に `TreeLengthEdge` の列を渡す。結果は成分数 `components`、入力順の切断辺番号 `cut_edges`、頂点ごとの成分番号 `component`。

## 計算量

時間 $O(N\log(N+2))$、領域 $O(N)$。子部分木の処理後に、頂点から残す枝のうち高さが最大の二本の和を調べる。許容されない間は、最も高い枝を切る。

```cpp
#include "daily/tree/TreeDiameterPartition.hpp"
int main() {
    std::vector<eez::daily::TreeLengthEdge> e={ {0,1,3},{1,2,3} };
    auto a=eez::daily::partition_tree_diameter(3,e,4);
    return !(a.cut_edges.size()==1 && a.components==2);
}
```
