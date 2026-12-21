---
title: 半環上の冪和と長さで重み付けした冪和
documentation_of: ../../daily/linear-algebra/SemiringPowerSums.hpp
---

## 問題

半環の要素 \(A\) と非負整数 \(n\) が与えられる。\(A^n\)、\(\sum_{i<n}A^i\)、\(\sum_{i<n}iA^i\) を求める。

## API

`semiring_power_sums(base,n,one,zero,add,multiply[,scale])`

指数 `n` は `uint64_t`。`one` は乗法単位元、`zero` は加法単位元。
`power` は $n$ 乗、`sum` と `index_sum` は指数 \(0,\ldots,n-1\) についての和と重み付き和。
`scale(x,k)` は半環の加法で $x$ を $k$ 回足す操作で、$k=0$ なら `zero`。半環の要素へ `k` を変換して掛ける操作とは限らない。省略時は二進加算で求める。
乗算の可換性や除算は不要。0項ではコールバックを呼ばず、乗法単位元・加法単位元・加法単位元を返す。

## 計算量

$n>0$ はビット長を $B$ として、半環の乗算は $O(B)$ 回。`scale` を指定する場合は加算と `scale` も各 $O(B)$ 回。省略した場合の加算は $O(B^2)$ 回。$n=0$ では定数回。
領域は半環要素の定数個。

## 使用例

~~~cpp
#include "daily/linear-algebra/SemiringPowerSums.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const auto r=eez::daily::semiring_power_sums(2LL,4,1LL,0LL,
        [](auto a,auto b){return a+b;},[](auto a,auto b){return a*b;});
    assert(r.power==16 && r.sum==15 && r.index_sum==34);
}
~~~
