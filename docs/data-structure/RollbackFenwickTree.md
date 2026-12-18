---
title: ロールバック可能な Fenwick 木
documentation_of: ../../daily/data-structure/RollbackFenwickTree.hpp
---

ゼロ列に対する点加算と区間和の照会が与えられる。
途中の状態を記録し、それ以降の加算を取り消して同じ列を別の更新に再利用できる。

## API

- `RollbackFenwickTree<T>(n)`：長さ $N$ のゼロ列。
- `add(i,x)`：点 $i$ に加算。`prefix_sum(r)` / `sum(l,r)`：$[0,r)$ / $[l,r)$ の和。
- `snapshot()`：現在の更新回数。木をコピーせずに記録します。
- `rollback(snapshot)`：今の履歴の指定位置まで戻る。取り消した枝のスナップショットは再利用できません。

`T{}` はゼロで、加減算とその中間値を表せる型を使用。履歴には変更前の値を記録するため、取り消しに加算値の符号反転は不要です。

## 計算量

構築 $O(N)$。更新・照会 $O(\log(N+1))$、記録 $O(1)$、$K$ 件の取り消し $O(1+K\log(N+1))$。
未取消更新のピークを $Q$ として領域 $O(N+Q\log(N+1))$。
