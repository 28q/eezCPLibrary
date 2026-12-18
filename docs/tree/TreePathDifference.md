---
title: 木のパス一括加算（木イモス）
documentation_of: ../../daily/tree/TreePathDifference.hpp
---

木と重みつきパスの列に対し、各パスの重みを通過したすべての頂点または辺に加算し、最終値を求める。

頂点・辺番号は 0 始まり。入力は根を指定した一つの無向木です。空木なら辺なし・根 $0$ で構築でき、頂点と辺の集計はともに空です。
頂点の値と辺の値は独立に管理します。

## API

- `TreePathDifference<T>(n,edges,root=0,zero=T{})`: 初期値は加法単位元 `zero`。型 `T` はコピー可能で `+=`、`-=` を持つ加法可換群。
- `add_vertices(u,v,x)`: パス上の頂点すべてに $x$ を加算。両端も含む。
- `add_edges(u,v,x)`: パス上の辺すべてに加算。$u=v$ なら辺はない。
- `vertex_values()`、`edge_values()`: 頂点番号順・入力辺順の列を返す。呼び出しても更新を消費しません。その後にさらに更新を加えられます。

範囲外の端点は `std::out_of_range`。同じ頂点への辺加算も先に端点を検査する。
固定幅整数では、差分の中間値と集計値がその型に収まる必要がある。

## 計算量

非空の木の頂点数を $N$ とする。構築・領域・全値集計は $O(N)$、更新は最小共通祖先を求めるため $O(1+\log N)$。空木の構築と全値集計は定数時間。
`T` の加減算とコピーを定数時間とした計算量。

```cpp
#include "daily/tree/TreePathDifference.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1}, {0,2} };
    eez::daily::TreePathDifference<long long> d(3,e);
    d.add_vertices(1,2,5);
    d.add_edges(0,2,2);
    return !(d.vertex_values()==std::vector<long long>{5,5,5} && d.edge_values()==std::vector<long long>{0,2});
}
```
