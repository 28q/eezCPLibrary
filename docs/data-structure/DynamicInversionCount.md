---
title: 点代入ありの全転倒数
documentation_of: ../../daily/data-structure/DynamicInversionCount.hpp
---

初期数列と各位置で代入され得る値の候補が与えられる。点代入のたびに全体の転倒数を求める。

## API

- `DynamicInversionCount(initial,candidates,less)`：初期配列と `{index,key}` の追加候補列を渡す。初期値は各位置に自動登録する。
- `set(i,x)`：位置 $i$ に $x$ を代入する。未登録なら変更なしで `false`。
- `count()`：全転倒数。`incident(i)`：端点が $i$ の転倒数。
- `get(i)`：比較上同じキーをまとめた代表。添字は $0$ 始まり。

比較順で厳密に大きい値が前に来る組だけを転倒とする。同値は数えない。
更新・照会を到着順で処理する。入力の初期値数と候補数の合計が `INT_MAX` 以下で使う。

## 計算量

初期値と候補の総数を $P$ とする。構築 $O(P\log^2 P)$、点代入と寄与の取得 $O(\log^2 P)$、
全体と点取得 $O(1)$、領域 $O(P\log P)$（各対数は最低 $1$）。
