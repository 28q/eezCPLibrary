---
title: 辺重みを更新できる木の最大重みマッチング (DynamicTreeMatching)
documentation_of: ../../daily/tree/DynamicTreeMatching.hpp
---

固定された木と辺の重みが与えられる。辺一本の重みを更新しながら、端点を共有しない辺集合の最大重みを求める。

## 問題例

木状のネットワークで互いに端点を共有しない接続を選ぶ。接続ごとの利益が変化するたびに利益の最大値を答える。辺を選ばないこともできる。

## API

- `DynamicTreeMatching(n,edges,root=0)`: 固定した無向木を構築する。`DynamicMatchingEdge{u,v,weight}` の重みは負でもよい。$N>0$ は有効な根を持つ一つの木に限る。$N=0$ は辺なし・根 $0$ に限り、最大重みは $0$。
- `set_edge(id,w)`: 入力順の $0$ 始まり辺 ID の重みを置き換える。範囲外の ID は `std::out_of_range`（空木では全 ID が無効）。`maximum()` は現在の最大重みで、辺集合そのものは返さない。
- 空マッチングも許す。全辺の重みの絶対値合計は `LLONG_MAX` 以下で、初期重みと更新の両方で検査し、超過は `std::overflow_error`。上限を超える更新では状態を変えない。

## 計算量

非空木の構築 $O(N\log N)$、更新 $O(\log^2 N)$、取得 $O(1)$、領域 $O(N)$。空木の構築・保持領域は定数。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。
$N$ は頂点数。辺の追加・削除は扱いません。 C++20、AVX2 不要です。

子への辺を使わない場合と、使ってもよい場合を DP の二状態とする。軽い子の候補から得られる最大増分を管理し、重い鎖では二状態の遷移を max-plus 行列で合成する。

```cpp
#include "daily/tree/DynamicTreeMatching.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<DynamicMatchingEdge> edges{ {0,1,4}, {1,2,3}, {2,3,5} };
        DynamicTreeMatching x(4,edges);
        assert(x.maximum()==9);
        x.set_edge(1,10);
        assert(x.maximum()==10);
}
```
