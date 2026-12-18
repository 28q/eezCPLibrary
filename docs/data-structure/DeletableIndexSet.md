---
title: 削除だけの集合の前後探索と範囲スキップ
documentation_of: ../../daily/data-structure/DeletableIndexSet.hpp
---

初めに全て存在する添字を削除しながら、指定境界の前後に残る添字や、指定区間で新たに削除される添字を求める。

## API

- `DeletableIndexSet(n)`：添字 $0,\ldots,N-1$ がすべて存在する状態を作る。
- `erase(i)`：削除。`contains(i)`：現在存在するか。`remaining()`：残っている個数。
- `next(i)`：$i$ 以上の最初の生存添字。なければ $N$。`previous(r)`：$r$ より前の最後の生存添字。なければ `nullopt`。
- `erase_range(l,r)` / `erase_each(l,r,visit)`：$[l,r)$ 内の残存添字を削除し、新たな削除数を返す。
  `visit` は削除された位置に昇順で呼ばれる。コールバック中にこの集合を更新しないこと。

一度削除した位置は戻せない。前後探索は経路圧縮を行うので非 `const`。

## 計算量

構築・領域 $O(N)$。削除と前後探索は償却 $O(\alpha(N))$。新たに $K$ 個削除する範囲操作は償却 $O((K+1)\alpha(N))$。
