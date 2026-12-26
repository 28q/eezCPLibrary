---
title: 末尾側の累積和を指定して非減少列を構成する
documentation_of: ../../daily/algorithm/LastPrefixSumsMonotoneFill.hpp
---

長さ $N$ と最後の $K$ 個の累積和に一致する非減少整数列を一つ求める。

## API

`eez::daily::last_prefix_sums_monotone_fill(n,s)`

実現列（64ビット）。不能なら `nullopt`。 $1\le K\le N$。入力の累積和は32ビット符号付き整数。指定個数の範囲外は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LastPrefixSumsMonotoneFill.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=last_prefix_sums_monotone_fill(4,{-3,-2,0});
    assert(x && *x==std::vector<std::int64_t>({-2,-1,1,2}));
}
~~~

## 成立する理由

未知の先頭 $m=N-K+1$ 項の総和は初観測値。残りは累積和の差で決まる。未指定部分には床平均・天井平均をこの順で配ると最大項が最小になり、後続と接続できるならこの構成で必ず接続できる。負数の床除算にも対応する。

**関連問題：** [CF1738B](https://codeforces.com/problemset/problem/1738/B)
