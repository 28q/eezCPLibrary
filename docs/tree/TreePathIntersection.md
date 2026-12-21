---
title: 木の二つのパスの共通部分
documentation_of: ../../daily/tree/TreePathIntersection.hpp
---

根付き森上の二つの単純パスに対し、共通部分の両端の頂点を求める。

共通部分が 1 頂点なら両端に同じ頂点を返します。辺を共有しない場合でも、その一点を共有していれば共通部分です。
端点が同じパスはその頂点一つからなる。四端点が同じ連結成分にない、または二つのパスに共通頂点がない場合は `nullopt`。

## API

`tree_path_intersection(tree, a, b, c, d)` に構築済みの `TreePathLift` と端点を渡す。結果は `optional<pair<int,int>>` で、第一のパスを $a$ から $b$ に辿る順に返す。辺に付いたモノイド値は使わず、辺数でパス上の位置を判定する。四つの頂点番号はすべて有効であること。連結成分の不一致で早く返るため、後ろの頂点番号まで必ず検査する API ではない。

## 計算量

構築済みの索引に対する1回の照会は時間 $O(\log N)$（$N\ge1$）、追加領域 $O(1)$。連結成分が異なる場合は定数時間。4 端点とその各対の LCA から候補を列挙し、両パスに乗るもののうち第一のパスで最初と最後の頂点を選ぶ。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。

```cpp
#include "daily/tree/TreePathIntersection.hpp"
int main() {
    auto op = [](int,int){return 0;};
    using T = eez::daily::TreePathLift<int,decltype(op)>;
    std::vector<T::Edge> e = { {0,1,0,0},{1,2,0,0},{1,3,0,0}};
    T t(4,e,0,op);
    return eez::daily::tree_path_intersection(t,2,0,3,2) != std::pair{2,1};
}
```
