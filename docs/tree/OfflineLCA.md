---
title: オフライン LCA（最近共通祖先）の一括計算
documentation_of: ../../daily/tree/OfflineLCA.hpp
---

根付き森と頂点対の一覧に対し、各頂点対の最近共通祖先（LCA）を一括で求める。

親の値は頂点番号（$0$ 始まり）または根を表す `-1`。親の番号順に制約はありません。
異なる木の対には `-1`、同じ頂点の対にはその頂点を返します。

## API

`offline_lca(parent, queries)` に整数の親配列と `(a,b)` の列を渡し、`vector<int>` を得ます。
親の循環は `std::invalid_argument`、範囲外の親や照会頂点は `std::out_of_range`。
空の森では照会も空の場合だけ有効です。照会を解くにはすべての頂点対が事前に必要です。

## 計算量

頂点数 $N$、質問数 $Q$ として時間 $O((N+Q)\alpha(N))$、領域 $O(N+Q)$。Tarjan の木走査と Union–Find を用いる。深さに比例する再帰は使わない。

```cpp
#include "daily/tree/OfflineLCA.hpp"
int main() {
    std::vector<int> p = {-1,0,0,1,-1};
    std::vector<std::pair<int,int>> q = { {3,2},{1,3},{2,4}};
    return eez::daily::offline_lca(p,q) != std::vector<int>{0,1,-1};
}
```
