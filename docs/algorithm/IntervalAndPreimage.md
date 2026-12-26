---
title: 各区間のANDの指定から非負整数列を構成する
documentation_of: ../../daily/algorithm/IntervalAndPreimage.hpp
---

区間ごとのビット AND が指定される。全ての等式を同時に満たす非負の 32-bit 整数列があるか判定し、あるなら各点で不要なビットを立てない解を構成する。

## API

`eez::daily::interval_and_preimage(n, observations)`

ビット包含に関して全解で最小の列、または `nullopt`。 各 `AndObservation{left,right,value}` は 0 始まり・非空半開区間。不正指定は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** ビット幅 32 を固定し、時間・領域 $O(N+M)$。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalAndPreimage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=interval_and_preimage(3,{ {0,2,1},{1,3,2} }); assert(p && *p==std::vector<std::uint32_t>({1,3,2}));
}
~~~

## 成立する理由

ある区間で指定値のビットが 1 なら、区間全点でそのビットを立てる必要がある。その和集合だけを立てた列が最小候補。指定ビット 0 の区間に消えている点が一つでもあるかを接頭個数で確かめれば、不必要なビットを追加しても救えない矛盾を検出できる。

**関連問題：** [CF482B](https://codeforces.com/problemset/problem/482/B)
