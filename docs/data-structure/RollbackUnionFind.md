---
title: 巻き戻し付き Union-Find
documentation_of: ../../daily/data-structure/RollbackUnionFind.hpp
---

## 与えられるもの

頂点 $N$ 個からなる空の無向グラフに、辺の追加、状態の記録、過去の記録への巻き戻しが与えられます。

## 求めるもの

現在の二頂点の連結性、指定成分の大きさ、成分数を求めます。

## 制約（適用条件）

履歴はスタックです。途中から別の操作を始めたとき、以前の分岐に属する番号を再利用することはできません。
併合に失敗した操作は記録しません。

## API

- `merge(u,v)`：併合できた場合だけ `true`。`same`、`leader`、`size`、`component_count`：通常の照会。
- `snapshot()`：現在の履歴の深さ。`rollback(token)`：その深さまで成功した併合を取り消します。
- `undo()`：直近の成功した併合を一つ取り消します。履歴が空なら `false`。

```cpp
#include "daily/data-structure/RollbackUnionFind.hpp"
#include <cassert>
int main() {
    eez::daily::RollbackUnionFind d(3);
    d.merge(0,1);
    const auto mark=d.snapshot();
    d.merge(1,2);
    d.rollback(mark);
    assert(d.same(0,1) && !d.same(0,2));
}
```

## 計算量

- 構築と領域：$O(N)$。
- 併合・連結性・代表元・サイズ：$O(\log N)$（併合の履歴確保は償却）。
- 成分数・状態記録・一回の取り消し：$O(1)$。巻き戻しは成功した併合の取り消し回数に比例します。
