---
title: 円環上の隣接点間距離の順位
documentation_of: ../../daily/data-structure/CyclicGapIndex.hpp
---

長さ $P$ の円環上で点を追加・削除する。
現在の点を座標昇順に巡ったとき、隣接点間の弧の長さと端点を求める。

## API

- `CyclicGapIndex(period,seed)`：正の周期 $P$ を持つ空の円環。周期・座標は `uint64_t`。周期 $0$ は `std::invalid_argument`。
  点は $0\le x<P$。座標は自動で剰余化せず、範囲外なら `std::out_of_range`。
- `insert(x)`、`erase(x)`、`contains(x)`：点の追加・削除・存在判定。
  すでに存在する点の追加、存在しない点の削除は偽で、重複を持たない集合です。
- `size()`：点の個数。
- `kth(k)`：$(\mathrm{length},\mathrm{from},\mathrm{to})$ の辞書順で $0$ 始まりの $k$ 番目の弧。範囲外は `nullopt`。
- `minimum()`、`maximum()`：同じ順序の最初、最後の弧。
- `count_shorter(len)`：長さが `len` 未満の弧の個数。

座標の最後から最初へ戻る弧も数える。一点だけなら端点が同じ長さ $P$ の弧が一つ。
点がなければ `kth`・`minimum`・`maximum` は `nullopt`、`count_shorter` は $0$。最大弧が同じ長さなら、始点・終点の辞書順で最後のものを返します。
最長弧を切って残り全点を含む最短の円弧を求める場合、
最長弧が $(d,a,b)$ なら残りの弧は $b$ から $a$ まで、長さは $P-d$。
座標を事前登録する必要はない。

## 計算量

$M$ 点に対して領域 $O(M)$。`size` は $O(1)$、`contains` は最悪 $O(\log M)$。
追加・削除と弧の照会は期待 $O(\log M)$。$M\le1$ での操作は定数時間。
距離順の乱数木が偏った場合は最悪 $O(M)$。
