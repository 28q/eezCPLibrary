---
title: 点置換付き区間の全ペア絶対差・中央値
documentation_of: ../../daily/algorithm/OfflineRangeAbsoluteDifferences.hpp
---

長さ $N$ の符号付き整数列と、点置換の列が与えられる。
各照会では、先頭から $t$ 件の置換を適用した後の区間 $[l,r)$ について、位置の組 $i<j$ の絶対差の総和を求める。

同じ区間の下側・上側中央値と、一つの整数にそろえるときの絶対差の最小総和も求める。

## API

- `offline_range_absolute_differences(initial,edits,queries)`：照会の結果を与えられた順に返す。
- `MoPointAssignment<int64_t>{index,value}`：位置への代入。
- `TimedRange{l,r,t}`：最初の $t$ 件の置換後の半開区間。
- `pair_sum`： $\displaystyle\sum_{l\le i<j<r}|A_i-A_j|$。
- `lower_median`、`upper_median`：下側・上側中央値。空区間なら `nullopt`。
- `minimum_l1`： $\displaystyle\min_{x\in\mathbb Z}\sum_{i=l}^{r-1}|A_i-x|$。
- `RangeAbsoluteCost`：結果を厳密な符号なし128ビット相当の `hi,lo` で返す。 `decimal()` で十進文字列にできる。

値は符号付き64ビットの全域を使える。 $N\le 2^{31}-1$。
空区間では二つの総和が $0$。添字・時刻が範囲外なら例外。
オフライン処理なので、すべての点置換・照会をまとめて渡す。

## 計算量

置換数を $U$、照会数を $Q$、初期値・置換値を合わせた種類数を $K$ とする。
値の圧縮に $O((N+U)\log(N+U+1))$、照会の整列に $O(Q\log(Q+1))$ を使う。
領域は $O(N+U+Q)$。

Mo の端点または時刻を一つ動かすたびに $O(\log(K+1))$。
照会結果の取り出しも $O(\log(K+1))$。
置換がなければ二次元の Mo 順、置換があれば時刻を含む三次元の Mo 順で処理する。
$N,U,Q$ が同程度で大きい場合、三次元の移動回数は $O(N^{5/3})$。

新しい値 $x$ と、既存の $x$ 未満の値との絶対差の和は、
$x$ と個数の積から値の総和を引いて求める。 $x$ 以上の側も同様。
個数と値の和を Fenwick 木で持てば、位置を出し入れするたびに全ペアの総和を差分更新できる。

## 対応する問題

- [ABC186 D](https://atcoder.jp/contests/abc186/tasks/abc186_d)：置換なしで全区間の `pair_sum` を一回求める。
- [CSES Sliding Window Cost](https://cses.fi/problemset/task/1077)：置換なしで固定幅の各区間の `minimum_l1` を求める。

これらの静的な場合だけなら、専用のソートやスライド処理の方が簡潔。
