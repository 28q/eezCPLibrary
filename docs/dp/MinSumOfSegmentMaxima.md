---
title: 各ブロックの最大値の和が最小となる区間分割
documentation_of: ../../daily/dp/MinSumOfSegmentMaxima.hpp
---

整数列と分割数・区間長の上下限に対して、各区間の最大値の総和が最小となる連続区間分割を求める。

## API

- `min_sum_of_segment_maxima(a, groups, min_length=1, max_length=SIZE_MAX)`：結果の `cost` に最小値、`cuts` に $0,N$ を含む昇順の区切り位置を返す。隣接する区切りは左閉右開区間で、各区間長は指定の閉範囲内。
- 非空区間をちょうど指定数だけ使う。分割できなければ `std::nullopt`。空列を0区間に分けると `cost=0,cuts={0}` を返す。負の要素を使えるので結果の費用が負でもよい。

## 制約（適用条件）

- 各要素の絶対値は $10^9$ 以下、列長は $2^{31}-1$ 以下。入力は `std::span<const std::int64_t>`。上限違反は要素が `std::out_of_range`、長さが `std::length_error`。最小長は正、最大長は最小長以上（違反は `std::invalid_argument`）。
- DP の新区間の最大値が変わる候補を単調スタックで束ね、遅延セグメント木で費用を加算する。有効な入力で実行可能な $N\ge2$・$K\ge1$ の場合、時間 $O(KN\log N)$、復元用の表を含む空間 $O(KN)$。実現不能でも入力は検査する。

検索例：K区間に分けて各区間の最大値の総和を最小化、bounded segment maxima partition DP.
