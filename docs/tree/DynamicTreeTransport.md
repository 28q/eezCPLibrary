---
title: 供給量を更新できる木の最小輸送費 (DynamicTreeTransport)
documentation_of: ../../daily/tree/DynamicTreeTransport.hpp
---

非負の輸送単価を持つ木と、総和が 0 の符号付き頂点供給量が与えられる。二頂点の供給量を反対向きに同量更新しながら、需給を満たす最小輸送費を求める。

## 問題例

複数の倉庫と配送先が木状の道路でつながる。需要や供給の移し替えのたびに、道路ごとの正味輸送量と全体の最小輸送費を求める。

## API

- `DynamicTreeTransport(supply,edges,root=0,block_size=0)`: 正の供給量は送り出し、負は受け取り。全体の和は 0。無向木の各辺には非負の単位輸送費 `TreeLengthEdge::length` を指定する。
- `transfer(u,v,delta)`: `supply[u] += delta`、`supply[v] -= delta`。`cost()` は最小輸送費、`edge_flow(id)` は元の入力辺 `u→v` を正とした正味流量。
- 辺単価の合計を `L` とする。`L <= LLONG_MAX/8`、供給量の絶対値合計は `supply_budget() == (LLONG_MAX/8) / max(1,L)` 以下。上限を超える更新は例外になり、状態を変えない。
- `block_size=0` は概ね頂点数の平方根。辺容量の制約や辺集合の変更は扱わない。

## 計算量

構築 $O(N\log(B+2))$、更新 $O((N/B+B\log(N+2))\log(B+2))$、取得 $O(1)$、領域 $O(N)$。
$N$ は頂点数、$B$ は有効なブロック幅。 C++20、AVX2 不要です。

木では各辺を切った片側の供給量の和が、その辺の正味流量になる。二点の供給変更はパス上の流量の範囲加算なので、heavy-light 分解とブロックで絶対値の重み付き和を保つ。

```cpp
#include "daily/tree/DynamicTreeTransport.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<long long> supply{3,0,-3};
        const std::vector<TreeLengthEdge> edges{ {0,1,2}, {2,1,5} };
        DynamicTreeTransport x(supply,edges);
        assert(x.cost() == 21 && x.edge_flow(1) == -3);
        x.transfer(2,0,1);
        assert(x.cost() == 14 && x.edge_flow(0) == 2);
}
```
