---
title: 削除だけの集合の前後探索と範囲スキップ
documentation_of: ../../daily/data-structure/DeletableIndexSet.hpp
---

初めに全て存在する添字を削除しながら、指定境界の前後に残る添字や、指定区間で新たに削除される添字を求める。

## API

- `DeletableIndexSet(n)`：添字 $0,\ldots,N-1$ がすべて存在する状態を作る。
- `erase(i)`：新たに削除したときのみ真。二重削除は偽、範囲外なら `std::out_of_range`。
  `contains(i)` は存在判定で、範囲外なら偽。`size()` は当初の長さ、`remaining()` は残存数。
- `next(i)`：$i$ 以上の最初の生存添字。なければ $N$。`previous(r)`：$r$ より前の最後の生存添字。なければ `nullopt`。境界として `next(N)` や `previous(0)` を指定でき、$N$ を超える境界は `std::out_of_range`。
- `erase_range(l,r)` / `erase_each(l,r,visit)`：$[l,r)$ 内の残存添字を削除し、新たな削除数を返す。
  `visit` は各位置を削除した直後に昇順で呼ばれます。コールバックの返り値で停止はできない。コールバック中にこの集合を更新しないこと。逆順や範囲外の区間はコールバックより前に `std::out_of_range`。
  コールバックが例外を送出しても、それまでに済ませた削除は元に戻りません。

一度削除した位置は戻せない。前後探索は経路圧縮を行うので非 `const`。

## 計算量

構築・領域 $O(N+1)$。$N\ge1$ の削除と前後探索は償却 $O(\alpha(N))$。新たに $K$ 個削除する範囲操作は償却 $O((K+1)\alpha(N))$（コールバック自体の費用は別）。空の範囲でも最初の `next(l)` は行う。
