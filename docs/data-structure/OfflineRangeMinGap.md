---
title: 区間内の二要素の最小差と位置
documentation_of: ../../daily/data-structure/OfflineRangeMinGap.hpp
---

整数列 $a$ と複数の区間 $[l,r)$ が与えられる。
各区間から異なる二つの位置を選び、絶対差 $\lvert a_i-a_j\rvert$ の最小値と、
その差を達成する位置の組を求める。

## API

- `offline_range_min_gap(a,ranges)`：`std::int64_t` の列と、`pair<int,int>` の区間列を渡します。
  区間は $0\le l\le r\le N$ の半開区間。範囲外や逆順は `std::out_of_range`。配列長が `INT_MAX` を超えると `std::length_error`（照会が空でも検査）。
- 戻り値は照会順の `vector<optional<RangeMinGapAnswer>>`。各答えには差 `gap` と、元の列での昇順の位置 `first`、`second` が入ります。
- 最小差を達成する組が複数なら位置の組の辞書順最小。長さが $2$ 未満なら `nullopt`。

同じ値が異なる位置に現れれば差は $0$。
差には符号なし 64 ビットを用い、入力の最小値と最大値の差も表せる。
入力は静的。Mo の順序で区間を動かし、値順・位置順で隣り合う組だけを管理する。
差が $0$ のとき必要なのは各同値群の先頭二つ。
最小差が正のときは窓内に同値がないので、最適組は値順で隣り合います。

## 計算量

区間の端の追加・削除回数を $M$ とすると
時間 $O(Q\log(Q+1)+M\log(N+1))$、領域 $O(N+Q)$。
$Q\ge1$ なら、窓の端を動かす回数は $M=O(N\sqrt Q)$。照会がないときは配列の長さだけを検査し、定数時間で空列を返す。
