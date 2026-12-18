---
title: 符号付き64ビット全域の疎な区間集約
documentation_of: ../../daily/data-structure/SparseSegmentTree.hpp
---

整数座標へのオンライン点代入・削除が与えられる。指定区間にある値を座標の昇順に畳み込んだ結果を求める。

## API

- `SparseSegmentTree<T,Op>(identity,op)`：空の構造を作る。$op$ は結合的で指定値は両側単位元。
- `set(x,v)` / `erase(x)`：未登録座標にも点代入できる。削除後の値は単位元。
- `get(x)`、`fold(l,r)`、`fold_closed(l,r)`：点、半開区間、閉区間をそれぞれ集約。
- `all_fold()`：全体の集約。`live_nodes()`：再利用待ちを除いたノード数。

演算順は座標の昇順。演算が可換でなくてもよい。
$\mathrm{INT64\_MAX}$ の座標も扱える。最大座標まで含める場合は閉区間 API を使う。

## 計算量

座標ビット数 $W=64$ で更新と照会 $O(W)$、全体集約 $O(1)$。
過去同時に代入されていた座標数の最大値を $P$ として領域 $O(1+PW)$。
