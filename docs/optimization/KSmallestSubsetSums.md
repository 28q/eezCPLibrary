---
title: 部分集合和の小さい方からK個
documentation_of: ../../daily/optimization/KSmallestSubsetSums.hpp
---

符号付き整数列と個数Kに対して、添字の部分集合の和を小さい順にK個求める。

## API

- `k_smallest_subset_sums(a,k)`：入力は `vector<int64_t>`。空集合を含む添字の部分集合を数える。和が同じでも異なる部分集合なら重複して出力する。
- 結果は昇順。部分集合の総数が $K$ 未満なら、存在するすべての和を返す。空入力では $K>0$ なら `[0]`。

## 使用例

2つの値2は別の添字なので、それぞれを −1 と組み合わせた和1が2回現れる。

~~~cpp
#include "daily/optimization/KSmallestSubsetSums.hpp"
#include <cassert>
#include <cstdint>
#include <vector>

int main() {
    using namespace eez::daily;
    const auto r = k_smallest_subset_sums({-1,2,2}, 4);
    assert(r == (std::vector<std::int64_t>{-1,0,1,1}));
}
~~~

## 制約（適用条件）

- すべての部分集合和が符号付き64ビットに収まる必要がある。$K>0$ で収まらないときは `std::overflow_error`。
- 実際の出力数を $H$ として、$N,H\geq2$ で時間 $O(N\log N+H\log H)$、空間 $O(N+H)$。$K=0$ なら定数時間、$K=1$ なら列を1回走査して、負の要素の総和を返す（時間・補助領域ともに $O(N)$）。
  この場合も、正負それぞれの総和を使ってすべての部分集合和が表現可能か検査する。
