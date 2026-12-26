---
title: 区間長の倍数を各点へ足して三手以内で目標列にする
documentation_of: ../../daily/algorithm/LengthMultipleRangeAlignment.hpp
---

区間を選び、その長さの任意の整数倍を各位置に独立に加える。整数列 $P$ を同長の $Q$ にする三手以内の手順を求める。

## API

`eez::daily::length_multiple_range_alignment(from,to)`

各手の半開区間と位置ごとの加算量。最短性は保証しない。 両列は同長。加算量は int64_t。零効果の手は省く。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間（出力を含む）。

## 使用例

~~~cpp
#include "daily/algorithm/LengthMultipleRangeAlignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=length_multiple_range_alignment({1,4,2},{7,-1,3}); assert(!p.empty() && p.size()<=3);
}
~~~

## 成立する理由

長さ $N-1$ の接頭辞では、現在値と目標との差の剰余に応じて $N-1$ の倍数を足し、差を $N$ の倍数にする。末尾一点を合わせてから、全区間の一手で残りを消す。長さ零・一は別扱い。

**関連問題：** [CF1396A](https://codeforces.com/contest/1396/problem/A)
