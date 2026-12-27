---
title: 各連続成分サイズが最後に存在する活性化時刻を求める
documentation_of: ../../daily/algorithm/ActivationRunLastTimes.hpp
---

一直線の $N$ 点を、与えられた順列の順に一つずつ有効にする。長さ $s$ の極大有効区間が存在する最後の時刻を全長について求める。

## API

`eez::daily::activation_run_last_times(order)`

返り値 [s] は最後の時刻（1 始まり）、出現しなければ -1。添字 0 は未使用。 点は 0 始まり。入力が順列でなければ invalid_argument。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ActivationRunLastTimes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto t=activation_run_last_times({2,4,0,1,3}); assert(t[1]==4 && t[5]==5);
}
~~~

## 成立する理由

活性化で消えるのは左右に接する二成分だけで、その消滅直前が各長さの存在時刻である。各成分の両端に長さを書いて連結し、同じ長さが後にも存在したなら後の消滅で上書きする。最後の全体成分は時刻 $N$。

**関連問題：** [LC1562](https://leetcode.com/problems/find-latest-group-of-size-m/)
