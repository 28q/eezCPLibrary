---
title: 距離区間内の木の頂点対数 (TreeDistanceRangePairs)
documentation_of: ../../daily/tree/TreeDistanceRangePairs.hpp
---

無重みの森と距離の下限・上限が与えられる。辺数で測った距離がその区間内にある、相異なる頂点の組数を求める。

## 問題例

長さが $L$ 以上 $R$ 以下の単純パスを数える。始点と終点を逆にしたものは同じパスとみなす。[CSES Fixed-Length Paths II](https://cses.fi/problemset/task/2081/) の形式。

## API

- `tree_distance_range_pairs(n,edges,lo,hi)`: 両端を含む区間 `[lo,hi]` 内に距離がある、順序を区別しない異なる頂点対の数を返す。
- 無向森を渡す。異なる連結成分の組は数えない。距離 0 の組は含まず、下限が上限より大きい区間は、森を検査してから 0 を返す。下限が負でも、正の距離だけを数える。
- 自己ループ、多重辺、閉路を含む入力は `std::invalid_argument`。範囲外の辺端点は `std::out_of_range`。すべての距離の個数が必要な場合は `TreeDistanceConvolution` を使う。

## 計算量

時間 $O(N)$、領域 $O(N)$。
$N$ は妥当な入力の頂点数。妥当な森では辺数は頂点数以下です。 C++20、AVX2 不要です。

各部分木の深さ別の累積個数を持つ。最も長い配列を再利用して他の子の配列だけを走査し、LCA ごとに区間内の組を数える。短い配列の走査長の総和は頂点数以下になる。

```cpp
#include "daily/tree/TreeDistanceRangePairs.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,3}, {2,4} };
        assert(tree_distance_range_pairs(5,edges,2,3) == 6);
}
```
