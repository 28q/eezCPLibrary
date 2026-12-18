---
title: 辺の追加に対応するトポロジカル順序 (IncrementalTopologicalOrder)
documentation_of: ../../daily/graph/IncrementalTopologicalOrder.hpp
---

有向非巡回グラフと、順番に試す辺追加が与えられる。閉路を作らない辺だけを追加し、各時点のトポロジカル順序を求める。拒否された追加には、その辺を含む閉路を返す。

## 問題例

処理の依存関係を順に追加する。既存の作業順序を必要な箇所だけ修正し、循環する依存関係を提案された場合は循環を示して拒否する。

## API

- `IncrementalTopologicalOrder(n,initial={})`: 初期の有向非巡回グラフを渡す。初期入力に閉路がある場合は例外。
- `insert(u,v)`: 追加できれば `accepted` が真。閉路ができる場合は順序・辺集合を変えず、`cycle` に `u,v,...,u` の頂点列を返す。自己ループは `u,u`。同じ辺の複数追加は許す。
- `rank(v)` は現在の順位、`order()` は現在の頂点列を参照する。変更前の順序を残すにはコピーする。辞書順最小の順序は保証しない。

## 計算量

構築 $O(N+M)$、前向き追加 $O(1)$、逆向き追加 $O(E_A+A\log(A+2))$、領域 $O(N+M)$。
$N$ は頂点数、$M$ は現在の辺数、$A$ は探索で到達した頂点数、$E_A$ はその操作で走査した辺数。前向き追加の時間は配列拡張について償却。順序の参照と順位取得は定数時間。 C++20、AVX2 不要です。

前向きの辺はそのまま追加する。逆向きの辺では、両端の間の順位に探索を絞り、終点から出る道と始点へ入る道を調べる。閉路がなければ探索で見つかった頂点だけを置き換える。[Pearce–Kelly の手法](https://www.doc.ic.ac.uk/~phjk/Publications/DynamicTopoSortAlg-JEA-07.pdf)。

```cpp
#include "daily/graph/IncrementalTopologicalOrder.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        IncrementalTopologicalOrder x(3);
        assert(x.insert(2,0).accepted && x.insert(0,1).accepted);
        const auto a = x.insert(1,2);
        assert(!a.accepted && a.cycle.front() == 1 && a.cycle.back() == 1);
}
```
