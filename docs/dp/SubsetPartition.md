---
title: 部分集合の最小費用分割
documentation_of: ../../daily/dp/SubsetPartition.hpp
---

各非空部分集合の費用が与えられる。全要素を重複のないブロックに分け、費用総和が最小となる分割を求める。

## API

- `subset_partition(n, block_cost)`：要素 $i$ をマスクの第 $i$ ビットで表す。`block_cost(mask)` は `optional<long long>` の費用を返し、`std::nullopt` でブロックを禁止できる。
  この関数は空でないマスクごとに1回だけ呼ばれ、空マスクでは呼ばれない。
- 結果の `cost` は最小費用、`blocks` はブロックのマスク。分割不能なら `nullopt`。空集合の費用は $0$ で `blocks` は空。

## 制約（適用条件）

- $0\leq N\leq20$。範囲外なら `std::invalid_argument`。負の費用を許す。
  最適解に選ばれない候補でも、計算した部分和が `long long` の範囲を超えれば `std::overflow_error`。計算量のため、全ブロックが許されるときは $N$ が小さい場合に限る。
- 費用関数が $O(1)$ なら時間 $O(3^N)$、空間 $O(2^N)$。
