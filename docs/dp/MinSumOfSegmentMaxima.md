---
title: 各ブロックの最大値の和が最小となる区間分割
documentation_of: ../../daily/dp/MinSumOfSegmentMaxima.hpp
---

整数列と分割数・区間長の上下限に対して、各区間の最大値の総和が最小となる連続区間分割を求める。

## API

- `min_sum_of_segment_maxima(a, groups, min_length=1, max_length=SIZE_MAX)`：結果の `cost` に最小値、`cuts` に $0,N$ を含む区切り位置を返す。
- 非空区間をちょうど指定数だけ使う。分割できなければ `nullopt`。空列を $0$ 区間に分ける費用は $0$。

## 制約（適用条件）

- 各要素の絶対値は $10^9$ 以下、列長は $2^{31}-1$ 以下。最小長は正、最大長は最小長以上。
- DP の新区間の最大値が変わる候補を単調スタックで束ね、遅延セグメント木で費用を加算する。時間 $O(KN\log(N+1))$、空間 $O((K+1)N)$。

検索例：K区間に分けて各区間の最大値の総和を最小化、bounded segment maxima partition DP.
