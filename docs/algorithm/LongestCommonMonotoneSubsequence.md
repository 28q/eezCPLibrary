---
title: 最長共通単調部分列
documentation_of: ../../daily/algorithm/LongestCommonMonotoneSubsequence.hpp
---

二つの列 $A,B$ が与えられる。
両方に部分列として現れ、値が単調に並ぶ最長の列を求める。

最長長だけでなく、実際に採用する位置の組や、最長となる位置の選び方の個数も求められる。

## API

- `lcms_length(a,b,order,less)`：最長長。
- `lcms_witness(a,b,order,less)`：最長となる一例を、 $A,B$ それぞれの $0$ 始まり添字の組の列として返す。
- `lcms_count(a,b,order,less)`： `{length,count}`。最長となる添字列の**対**の個数を返す。同じ値列でも位置が異なれば別に数える。個数が `uint64_t` に収まらなければ `nullopt`。
- `lcms_count_with(a,b,one,add,order,less)`：同じ個数を指定の演算で数える。 `one` は一通りを表す値。 `add(x,y)` で二つの個数を足す。剰余を取りながら数える場合に使える。

`CommonMonotoneOrder::strict`（既定）は狭義単調、 `weak` は等しい値の連続も認める。
比較の既定値は `std::less<>`。 `std::greater<>` に替えると減少方向になり、比較上の同値は照合で同じ値として扱う。
空部分列だけが最適なら、長さ $0$、個数 $1$、復元結果は空。

## 計算量

列長が $N,M$ のとき、すべての API が時間 $O(NM)$。
長さ・個数の照会の追加領域は $O(M)$。二番目に短い列を渡すと作業領域を抑えられる。
復元の領域は $O(M+R)$、 $R$ は各終着位置で最長長が増えた回数の合計（高々一致する添字対の個数）。

$A$ を一つ読み進め、 $B$ の各位置を末尾とする最長長を更新する。
同値を許す場合は、直前の列までの状態だけを続く候補に使う。同じ $A$ の位置を一つの部分列で二度使わないため。

[Codeforces 10D: LCIS](https://codeforces.com/problemset/problem/10/D) は、狭義増加の最長共通部分列を実際に復元する場合に対応する。
