---
title: 点代入を含むオフライン区間第k要素
documentation_of: ../../daily/data-structure/OfflineDynamicRangeKth.hpp
---

数列への点代入と、半開区間の $k$ 番目に小さい要素を求める操作を時系列で与える。各照会時点の答えを求める。

## API

たとえば、成績が更新される列のうち、指定された学籍番号区間の中央値を各時点で求める。

- `RangeKthSet<T>{i,key}`：位置への代入。`RangeKthQuery{l,r,k}`：区間 $[l,r)$ の $0$ 始まりの第 $k$ 要素。
- `offline_dynamic_range_kth(a,operations,less)`：最初の値列と、上記二種類からなる `vector<RangeKthOperation<T>>` を渡す。
- 比較上同じ値は重複込みで数え、同じ比較クラス内の代表を返す。答えの順序は照会入力順。

全操作が先に必要。区間は非空で、$k<r-l$ とする。

## 計算量

$N$ は列長、$E$ は列長と総操作数の和、$V$ は初期値・代入値の異なる値の数。
全体 $O(E\log N\log V+E\log E)$ 時間・$O(E)$ 領域（対数は最低 1）。
