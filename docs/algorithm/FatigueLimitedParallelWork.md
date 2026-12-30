---
title: 担当 i に k 項を割り振る費用 t[i]k(k+1)/2 の最大値最小化
documentation_of: ../../daily/algorithm/FatigueLimitedParallelWork.hpp
---

整数 H と係数 t[i] が与えられる。非負整数 k[i] に対し Σk[i]=H、費用 t[i]k[i](k[i]+1)/2 の最大値を最小化する。

## API

`eez::daily::fatigue_limited_parallel_work(times,h)`

time と総和が H の非負整数列 units を返す。 各単価は正。H は0以上。正の仕事量で担当者0人は不正。最適時間が int64_t に入らない場合は overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $T$ を答えとして $O(N\log(H+2)\log(T+2))$ 時間、出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FatigueLimitedParallelWork.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=fatigue_limited_parallel_work({2,1,1},4); assert(p.time==3);
}
~~~

## 成立する理由

締切を固定し、三角数を払える最大単位数を各担当者で二分探索する。全員の容量総和が仕事量以上なら達成でき、最小の締切から分担も復元できる。

**関連問題：** [LC3296](https://leetcode.com/problems/minimum-number-of-seconds-to-make-mountain-height-zero/)
