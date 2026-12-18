---
title: 直径上限を満たす最少辺切断
documentation_of: ../../daily/tree/TreeDiameterPartition.hpp
---

非負辺長付きの森と直径上限に対し、残る全ての連結成分の直径が上限以下になる最少本数の切断辺を求める。

辺長・上限は非負の `int64_t` で、$0$ を許します。
元の森の直径が `INT64_MAX` を超える場合も、枝を残せるかは和を作らず差で判定します。

## 問題例

木状の通信網を分割し、同じ分割内のどの二地点間の距離も上限以下にしながら、切断する回線数を最小化する。

## API

`partition_tree_diameter(n, edges, max_diameter)` に `TreeLengthEdge` の列を渡す。結果は切断後の成分数 `components`、入力の $0$ 始まりの辺番号を昇順に並べた `cut_edges`、頂点ごとの $0$ 始まりの成分番号 `component`。成分番号の具体的な並びは規定しない。
初めから非連結なら各木を独立に分割します。空の森では成分数 $0$、両方の列は空です。
範囲外の端点は `std::out_of_range`。自己ループ、平行辺、閉路、負の頂点数・辺長・上限は `std::invalid_argument`。最小本数で同着の切断集合のうち、どれを返すかは規定しない。

## 計算量

頂点数 $N$、根付き森にしたとき頂点 $v$ で整列する候補の枝数 $D_v$ とすると、時間 $O(1+N+\sum_v D_v\log(D_v+1))$、領域 $O(N+1)$。最悪時間は $O(1+N\log(N+1))$、すべての頂点の子が高々一つなら線形時間。子部分木の処理後に、頂点から残す枝のうち高さが最大の二本の和を調べる。許容されない間は、最も高い枝を切る。

```cpp
#include "daily/tree/TreeDiameterPartition.hpp"
int main() {
    std::vector<eez::daily::TreeLengthEdge> e={ {0,1,3},{1,2,3} };
    auto a=eez::daily::partition_tree_diameter(3,e,4);
    return !(a.cut_edges.size()==1 && a.components==2);
}
```
