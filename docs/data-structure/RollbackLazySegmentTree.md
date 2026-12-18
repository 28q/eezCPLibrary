---
title: 遅延セグメント木の範囲更新を巻き戻す
documentation_of: ../../daily/data-structure/RollbackLazySegmentTree.hpp
---

区間作用と点代入の途中で状態を保存する操作が与えられる。その時点に巻き戻した後も、指定区間を順序どおり集約する。

## API

- `RollbackLazySegmentTree(a,id,op,map,compose)`：初期列から構築。 `map(f,x,len)` は長さ `len` の集約値への作用。
- `compose(newer,older)`：古い作用の後に新しい作用を行う合成。集合と作用は通常の遅延セグメント木と同じ条件を満たすこと。
- `apply(l,r,f)` / `set(i,value)`：半開区間への作用と点代入。
- `fold(l,r)` / `all_fold()`：順序どおりの集約。照会で履歴は増えない。
- `snapshot()`：戻り先を取得。`rollback(s)`：その時点以降の変更を逆順に戻す。
- `discard_history()`：現在値を保ったまま古い履歴と領域を破棄する。

巻き戻しで捨てた分岐の snapshot、または履歴破棄前の snapshot は再使用できない。
完全永続ではなく、現在の履歴の祖先にだけ戻れる。

## 計算量

長さ $N$ で構築と木の領域は $O(N)$、更新・照会は $O(\log N)$（$N\ge 2$）。
履歴数を $H$ とすると追加領域は $O(H)$。巻き戻しは実際に復元したノード数に比例する。
