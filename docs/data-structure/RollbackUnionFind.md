---
title: 巻き戻し付き Union-Find
documentation_of: ../../daily/data-structure/RollbackUnionFind.hpp
---

## 与えられるもの

頂点 $N$ 個からなる空の無向グラフに、辺の追加、状態の記録、過去の記録への巻き戻しが与えられます。

## 求めるもの

現在の二頂点の連結性、指定成分の大きさ、成分数を求めます。

## 制約（適用条件）

履歴はスタックです。記録値は成功した併合の件数であり、版番号ではありません。
同じ深さに別の併合が入ったあとで記録値を渡しても、元の分岐は復元できません。分岐を残すなら `PersistentUnionFind` を使います。
すでに連結だった二頂点に対する `merge` は、履歴に追加しません。

## API

- `RollbackUnionFind(n)`：$0$ 始まりの $n$ 頂点をすべて孤立させて構築します。負の頂点数は `std::invalid_argument`、範囲外の頂点 ID は `std::out_of_range`。
- `merge(u,v)`：併合できた場合だけ `true`。`same`、`leader`、`size`、`component_count`：通常の照会。
- `snapshot()`：現在の履歴の深さ。`rollback(token)`：その深さまで成功した併合を取り消します。現在の深さを超える値は `std::out_of_range`。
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
- 併合は償却 $O(\log N)$（履歴の動的配列が再確保される場合があるため）。連結性・代表元・サイズの照会は最悪 $O(\log N)$。
  $N=1$ の有効な操作は定数時間。$N=0$ の場合、頂点を指定しない操作だけが有効です。
- 成分数・状態記録・一回の取り消し：$O(1)$。巻き戻しは成功した併合の取り消し回数に比例します。
