---
title: 遅延セグメント木の範囲更新を巻き戻す
documentation_of: ../../daily/data-structure/RollbackLazySegmentTree.hpp
---

区間作用と点代入の途中で状態を保存する操作が与えられる。その時点に巻き戻した後も、指定区間を順序どおり集約する。

## API

- `RollbackLazySegmentTree(a,id,op,map,compose)`：初期列から構築。 `map(f,x,len)` は長さ `len` の集約値への作用。
- `compose(newer,older)`：古い作用の後に新しい作用を行う合成。結合・写像・合成は `const` からも呼び出せること。長さ付きの適切な作用で、任意の集約 $x,y$ とその長さ $a,b$ について
  `map(f,op(x,y),a+b)` が `op(map(f,x,a),map(f,y,b))` と一致すること。
- `apply(l,r,f)` / `set(i,value)`：半開区間への作用と点代入。
- `fold(l,r)` / `all_fold()`：順序どおりの集約。空区間は単位元、照会は `const` で履歴を増やしません。
  `size()` は列長。
- `snapshot()`：戻り先を取得。`rollback(s)`：その時点以降の変更を逆順に戻す。
- `discard_history()`：現在値を保ったまま古い履歴と領域を破棄する。

スナップショットの値は内部の履歴件数で、版番号ではありません。
呼び出し側で数値を組み立てず、現在の枝で得た `snapshot()` の値だけを使います。
巻き戻しで捨てた枝や `discard_history()` より前の状態は、同じ履歴件数になっても復元できません。

## 計算量

長さ $N$ で構築と木の領域は $O(N)$、更新は償却 $O(\log N)$、照会は $O(\log N)$（$N\ge2$）。
履歴の追加領域は最後の破棄以降に保持した最大の履歴件数 $H$ に対して $O(H)$。
巻き戻しは復元した履歴項目数に比例し、確保容量を解放しません。`discard_history` は現在残っている履歴項目を破棄するため、その項目数を $D$ として $O(D)$。 その件数が $0$ の場合は定数時間。
