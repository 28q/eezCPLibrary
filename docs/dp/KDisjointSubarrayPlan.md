---
title: 長さと間隔の制約付きK個の部分配列の最大和
documentation_of: ../../daily/dp/KDisjointSubarrayPlan.hpp
---

符号付き整数列と区間数に対して、互いに重ならない非空区間をちょうど指定数だけ選び、選択要素の和を最大にする。各区間の長さと区間同士の距離を制限できる。

## API

- `k_disjoint_subarray_plan(a,count,min_length=1,max_length=SIZE_MAX,gap=0)`： `score` が最大和、`intervals` が位置順の0始まりの半開区間列。ちょうど指定数を選ぶので、最大和が負になることもある。
- 連続する区間の間に少なくとも `gap` 個の未選択要素を置く。列の両端に余白は不要。区間数 $0$ なら空の選択、実現不能なら `nullopt`。

## 制約（適用条件）

- $N\leq2^{31}-1$、要素の絶対値 $10^9$ 以下。最小長は正、最大長は最小長以上。違反は長さ指定なら `std::invalid_argument`、列長なら `std::length_error`。
  実際に最適化へ進む場合、要素が範囲外なら `std::out_of_range`。個数0や長さ・間隔だけで不可能と分かる場合は要素を検査しない。
- 区間数を1つ増やすとき、可能な左端の最大値を単調キューで維持する。列長 $N$ と区間数 $K$ に対し時間 $O(KN)$、復元込みの空間 $O(KN)$（$K\geq1$）。

検索例：長さ制限付きでK区間を抜き出す、部分配列和を足して最大化、exact K disjoint maximum subarrays with gaps.
