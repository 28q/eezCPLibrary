---
title: 点置換付き区間の出現頻度分布
documentation_of: ../../daily/algorithm/OfflineRangeFrequencyProfile.hpp
---

長さ $N$ の列とその後の点置換列が与えられる。
各照会では、先頭から $t$ 個の置換を適用した後の区間 $[l,r)$ に対して値ごとの出現回数を考える。

種類数、ちょうど一度現れる値の種類数、出現回数が指定範囲に入る値の種類数などを一括で求める。
区間に現れない値は数えない。

## API

- `offline_range_frequency_profile<T>(initial,changes,queries,less)`：全照会の結果を元の順で返す。比較は既定で `std::less<>`。比較上の同値を同じ種類とする。
- `MoPointAssignment<T>{index,value}`：指定位置の値を置き換える。
- `RangeFrequencyQuery{range,min_frequency,max_frequency,kth_rank}`： `range` は `TimedRange{l,r,t}`。頻度範囲は両端を含み、既定は正の頻度すべて。 `kth_rank` は省略可能で、出現回数が大きい順の $0$ 始まり順位。
- `RangeFrequencyProfile`： `distinct`、`singleton`、`in_band` はそれぞれ全種類、頻度 $1$ の種類、指定範囲内の種類の数。
- `mode_frequency` は最頻値の出現回数。 `h_index` は「出現回数が $h$ 以上の種類が少なくとも $h$ 個ある」最大の $h$。
- `equal_pairs` は値が等しい二位置の非順序対の数。 `kth_frequency` は指定順位の頻度。順位の指定がない場合や範囲外の場合は `nullopt`。

頻度順位は種類ごとに一つ数えるため、等しい頻度も重複する。
最頻値のキーそのものは返さない。
空区間の統計は $0$、順位の結果は `nullopt`。
$N\le 2^{31}-1$。範囲外の添字・時刻は `std::out_of_range`。頻度帯の下限が $0$、または上下限が逆順なら `std::invalid_argument`。

## 計算量

置換数を $U$、照会数を $Q$ とする。照会がない場合は置換位置の検査に $O(U)$ 時間だけを使い、圧縮や Mo の処理は行いません。 置換もなければ定数時間。
値の圧縮は $O((N+U)\log(N+U))$、照会の整列は $O(Q\log Q)$。領域は $O(N+U+Q)$。 圧縮する要素数または整列する照会数が $1$ 以下なら、その作業は定数時間。

Mo の端点移動一回、および置換一回の適用・取り消しは $O(1)$。
各照会の結果取得は、頻度順位を指定しないとき $O(1)$、指定するとき $O(\log N)$（$N\le1$ では定数）。
置換なしでは二次元の走査順を使う。置換ありでは時刻を含む三次元の走査順を使い、$N,U,Q$ が同程度で $N$ が大きい場合の端点・時刻移動は $O(N^{5/3})$。

## 仕組み

頻度の累積分布を「頻度が $f$ 以上の種類数」として持つ。
一位置の出入りで種類の頻度が一つ変わっても、通過したしきい値の値しか変わらない。
最頻度・H 指数も一つずつしか動かないため、各状態更新に木構造を使わず定数時間で処理できる。

[Library Checker: Static Range Count Distinct](https://judge.yosupo.jp/problem/static_range_count_distinct) は、置換なしで `distinct` だけを照会する場合に対応する。
種類数しか必要ない場合は、種類数専用のオフライン解法の方が速い場合がある。
