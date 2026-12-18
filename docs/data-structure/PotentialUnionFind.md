---
title: 重み付き Union-Find（差・相対関係と矛盾判定）
documentation_of: ../../daily/data-structure/PotentialUnionFind.hpp
---

## 与えられるもの

未知の群要素 $A_v$ に対し、相対関係 $A_u=A_v\cdot x$ が一つずつ与えられます。

## 求めるもの

新しい制約が既知の制約と両立するか判定し、関係が決まる二頂点では $A_v^{-1}A_u$ を求めます。

## 制約（適用条件）

- 結合演算、両側単位元、両側逆元、等値判定が必要です。群は非可換でも構いません。
- 矛盾した制約は採用しません。制約の削除・巻き戻しは扱いません。

## API

- `PotentialUnionFind(n,id,op,inv)`：必要なら最後に等値判定を指定します。負の頂点数は `std::invalid_argument`、範囲外の頂点 ID は `std::out_of_range`。
- `impose(u,v,x)`：両立すれば `true`。すでに同じ関係が分かっている場合も `true`。
- `relation(u,v)`：$A_v^{-1}A_u$。引数の順を逆にすると逆元になります。
  加法群であれば $A_u-A_v$。別成分なら `nullopt`、同じ頂点なら単位元。群要素 $A_v$ 自体は返しません。
- `same`、`leader`、`size`、`component_count`：関係制約が結んだ成分を照会します。
  `component_count` 以外は探索時に経路を短縮するため、非 `const` です。

```cpp
#include "daily/data-structure/PotentialUnionFind.hpp"
#include <cassert>
#include <functional>
int main() {
    eez::daily::PotentialUnionFind uf(3,0LL,std::plus<>{},std::negate<>{});
    assert(uf.impose(1,0,4) && uf.impose(2,1,3));
    assert(uf.relation(2,0) == 7);
    assert(!uf.impose(2,0,6));
}
```

## 計算量

- 構築と領域：$O(N)$。
- 照会・制約追加は償却 $O(\alpha(N))$ 回の群演算。成分数の取得は $O(1)$。
