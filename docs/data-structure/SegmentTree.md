---
title: セグメント木（点更新・区間積・境界探索）
documentation_of: ../../daily/data-structure/SegmentTree.hpp
---

## 与えられるもの

長さ $N$ の列、単位元付きの結合演算、点代入と区間照会が与えられます。

## 求めるもの

指定区間 $[l,r)$ の値を左から順に結合します。条件を満たす区間の右端・左端も探索できます。

## 制約（適用条件）

- 結合則と両側単位元が必要です。可換である必要はありません。
  `fold`・境界探索は `const` なので、演算オブジェクトも `const` で呼び出せること。
- 境界探索の述語は単位元に対して真。区間を片側に広げ、一度偽になったら再び真にならないことが必要です。単位元に対して偽なら `std::invalid_argument`。
- 区間は $0$ 始まりの半開区間です。範囲外・逆順の端点は `std::out_of_range`。

## API

- `SegmentTree(a, identity, op)`：列から構築。`SegmentTree(n, identity, op)` なら単位元で初期化。
- `set(i,x)` / `get(i)`：点代入 / 点取得。
- `fold(l,r)` / `all_fold()`：区間積 / 全体積。空区間は単位元です。空列でも `fold(0,0)` と `all_fold()` を照会できます。
- `max_right(l,pred)`：`pred(fold(l,r))` が真になる最大の $r$。$r$ の候補は $l$ から $N$。
- `min_left(r,pred)`：`pred(fold(l,r))` が真になる最小の $l$。$l$ の候補は $0$ から $r$。

```cpp
#include "daily/data-structure/SegmentTree.hpp"
#include <cassert>
#include <functional>
int main() {
    eez::daily::SegmentTree a(std::vector<int>{2,3,1,6},0,std::plus<>{});
    assert(a.max_right(0, [](int sum){ return sum <= 5; }) == 2);
    a.set(2, 4);
    assert(a.fold(1,3) == 7);
}
```

## 計算量

- 構築・領域：$O(N)$。
- `set`・`fold`・境界探索：$O(\log N)$ 回の演算・述語評価。
- `get`・`all_fold`：$O(1)$（値のコピー費用を除く）。
  $N\le1$ なら、有効な操作での演算回数は定数です。
