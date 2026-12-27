---
title: 累積値が上限を超すと零に戻る区間処理の最終状態を数える
documentation_of: ../../daily/algorithm/ThresholdOverflowResetSubarrays.hpp
---

非負整数列から区間を選び、零から左順に各値を足す。上限を超えるたび累積値を零に戻す。最後に累積値が正のまま終わる区間の個数を求める。

## API

`eez::daily::threshold_overflow_reset_subarrays(a,limit)`

全区間の個数と、各開始位置からの個数。 上限は非負の int64_t。零の要素にも対応する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThresholdOverflowResetSubarrays.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto r=threshold_overflow_reset_subarrays({1,1,1},1); assert(r.total==4);
}
~~~

## 成立する理由

各始点から初回の超過点までは、最初の正の値を読んだ後だけ終点にできる。超過点で累積値が零になるので、その後の成功数は次の始点の答えそのもの。初回超過点は非負性により二ポインタで求まり、答えは右から足せる。

**関連問題：** [CF1994C](https://codeforces.com/contest/1994/problem/C)
