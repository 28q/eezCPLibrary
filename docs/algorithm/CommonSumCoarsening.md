---
title: 両列の隣接和をまとめて最大長の同一列にする
documentation_of: ../../daily/algorithm/CommonSumCoarsening.hpp
---

二本の非負整数列で、連続した要素をまとめて和一つにできる。両方を一致させられる最大の長さと、そのまとめ方を求める。

## API

`eez::daily::common_sum_coarsening(a,b)`

共通列と各列のブロック右端。不能なら nullopt。 零要素も許す。両方空なら空列同士、一方のみ空なら不能。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/CommonSumCoarsening.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=common_sum_coarsening({1,0,2,3},{1,2,0,3}); assert(p && p->values==std::vector<std::int64_t>({1,2,3}));
}
~~~

## 成立する理由

最大長は、同じ累積和を持つ内部境界を順序を保っていくつ対応づけられるかで決まる。累積和は非減少なので小さい側を進め、一致時は両方を採ってよい。終点だけは最後に必ず揃える。

**関連問題：** [CF1036D](https://codeforces.com/contest/1036/problem/D)
