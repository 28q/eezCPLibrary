---
title: 異なる種類の重み和を最小にする区間分割
documentation_of: ../../daily/dp/MinDistinctWeightPartition.hpp
---

種類番号を持つ列と種類ごとの重みに対して、各区間に現れる種類の重みを一度ずつ数え、その総和が最小となる連続区間分割を求める。

## API

- `min_distinct_weight_partition(category,weight,groups,min_length=1,max_length=SIZE_MAX)`：種類列は `std::span<const std::size_t>`、重み列は `std::span<const std::int64_t>`。種類は0始まりの `weight` の添字。使われない種類の重みも検査する。
- `cost` は最小値、`cuts` は列の両端を含む区切り位置。非空区間をちょうど `groups` 個使う。分割不能なら `std::nullopt`。区間をまたいで同じ種類が出た場合は区間ごとに加算する。重みが負でもよく、同じ最小費用の分割は一例だけ返す。
- 空列を0区間に分ける場合は `cost=0,cuts={0}`。

## 制約（適用条件）

- 列長は $2^{31}-1$ 以下。重みの絶対値は $10^9$ 以下。種類番号・重み範囲は `std::out_of_range`、列長超過は `std::length_error`。最小長は正、最大長は最小長以上（違反は `std::invalid_argument`）。
- 直前に同じ種類が現れた位置より右から始まる候補だけに重みを加える。列長 $N$、種類数 $C$、区間数 $K$ で、入力検査は $O(N+C)$。実現可能な $N\ge2$・$K\ge1$ で、時間 $O(C+KN\log N)$、復元用の表を含む領域 $O(C+KN)$。

検索例：区間ごとの異種数を最小化、種類の重みを区間内で重複計上しない、weighted distinct-count partition.
