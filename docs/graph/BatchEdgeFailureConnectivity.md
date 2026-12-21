---
title: 複数辺を同時に除いた連結性
documentation_of: ../../daily/graph/BatchEdgeFailureConnectivity.hpp
---

無向多重グラフと、辺の除去集合を指定する独立な質問列に対し、除去後の二頂点の連結性・所属成分サイズ・成分数を求める。

各質問は元のグラフからやり直す。自己ループと平行辺を許し、除去対象は 0 始まりの辺番号で指定する。除去集合で同じ番号が重複しても一回として扱う。

## 問題例

複数の道路を未使用にする事故シナリオごとに、二都市が連結か、何都市の成分に属するかを求める。

## API

`batch_edge_failure_connectivity(n, edges, queries)`。質問型は `BatchEdgeFailureQuery{a,b,removed_edges}`。結果は照会の入力順で、`connected` は二頂点の連結性、`components` はグラフ全体の成分数、
`size_a` と `size_b` は指定した各頂点が属する成分の大きさです。
除去する辺がない照会も使えます。辺番号や頂点番号が範囲外なら `std::out_of_range`。照会が空でも入力辺の端点を検査します。

## 計算量

頂点数 $N$、辺数 $M$、質問数 $Q$、除去リストの総長 $R$、各照会内の重複を除いた総長 $D$ とする。
$Q\geq 1$ の時間は $O(N+M+Q+R+(M+Q+D\log(Q+2))\log(N+2))$、領域は $O(N+M+Q+D\log(Q+2))$。
$Q=0$ なら入力辺の検査だけを行い、時間 $O(M)$、追加領域 $O(1)$。この検査は辺がなければ定数時間。一度も消されない辺を先に併合し、残りの有効質問区間をセグメント木に載せて巻き戻し Union–Find を使う。

```cpp
#include "daily/graph/BatchEdgeFailureConnectivity.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2},{0,2} };
    std::vector<eez::daily::BatchEdgeFailureQuery> q={ {0,2,{0,2} },{0,2,{1} } };
    auto a=eez::daily::batch_edge_failure_connectivity(3,e,q);
    return !(!a[0].connected && a[0].size_a==1 && a[1].connected);
}
```
