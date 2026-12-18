---
title: 分割グラフへの最小辺編集 (SplitGraphEditing)
documentation_of: ../../daily/graph/SplitGraphEditing.hpp
---

無向グラフが与えられる。頂点をクリークと独立集合に分けられるようにするための、辺追加・削除の合計回数の最小値と、その頂点分割を求める。

## 問題例

クリーク側では欠けた辺を追加し、独立集合側では存在する辺を削除する。二つの集合をまたぐ辺は変更しない。

## API

- `minimum_split_graph_editing(n,edges)`: 頂点は `0..n-1`。自己ループを無視し、重複辺と逆順の同じ辺はまとめる。頂点数が負なら `std::invalid_argument`、範囲外の辺端点は `std::out_of_range`（自己ループの端点も検査）。
- `clique`、`independent` は編集後の二つの頂点集合。`add` はクリーク側の欠けた辺数、`remove` は独立集合側に存在する辺数。
- `edit_count()` は最小編集回数。`is_split()` は編集なしで分割グラフなら真。追加・削除する辺の一覧は作らない。入力のループ・重複辺を整理した単純グラフに対する答えであり、それらを消す回数は数えない。

## 計算量

時間 $O(N+M)$、領域 $O(N+M)$。
$N$ は頂点数、$M$ は重複を含む入力辺数。次数列の並べ替えにはバケットを使います。 C++20、AVX2 不要です。

[Hammer–Simeone の定理](https://doi.org/10.1007/BF02579333) により、次数降順の頂点列のうち、第 $i$ 位の次数が $i-1$ 以上である最大の位置までをクリーク側にすると最小になる。

```cpp
#include "daily/graph/SplitGraphEditing.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,3}, {3,0} };
        const auto a = minimum_split_graph_editing(4,edges);
        assert(!a.is_split() && a.edit_count() == 1);
}
```
