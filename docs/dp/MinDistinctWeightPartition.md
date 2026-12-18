---
title: 異なる種類の重み和を最小にする区間分割
documentation_of: ../../daily/dp/MinDistinctWeightPartition.hpp
---

種類番号を持つ列と種類ごとの重みに対して、各区間に現れる種類の重みを一度ずつ数え、その総和が最小となる連続区間分割を求める。

## API

- `min_distinct_weight_partition(category,weight,groups,min_length=1,max_length=SIZE_MAX)`：各種類番号は `weight` の添字。
- `cost` は最小値、`cuts` は列の両端を含む区切り位置。非空区間をちょうど `groups` 個使う。分割不能なら `nullopt`。
- 空列を0区間に分ける費用は0。

## 制約（適用条件）

- 列長は $2^{31}-1$ 以下。重みの絶対値は $10^9$ 以下。最小長は正、最大長は最小長以上。
- 直前に同じ種類が現れた位置より右から始まる候補だけに重みを加える。列長 $N$、種類数 $C$、区間数 $K$ で、時間 $O(C+KN\log(N+1))$、空間 $O(C+(K+1)N)$。

検索例：区間ごとの異種数を最小化、種類の重みを区間内で重複計上しない、weighted distinct-count partition.
