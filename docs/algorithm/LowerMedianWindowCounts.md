---
title: 下側中央値が指定値の連続区間を右端別に数える
documentation_of: ../../daily/algorithm/LowerMedianWindowCounts.hpp
---

整数列と値 $v$ に対して、各右端で終わる連続区間のうち、下側中央値が $v$ のものを数える。

## API

`eez::daily::lower_median_window_counts(a,v)`

出力 [r] は右端 r を含む区間数。偶数長では中央の小さい方を選ぶ。 値の重複と不在を許す。長さは $N\le\lfloor\mathrm{INT\_MAX}/4\rfloor$。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/LowerMedianWindowCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=lower_median_window_counts({1,2,2},2); assert((v==std::vector<int>{0,1,3}));
}
~~~

## 成立する理由

各項をしきい値以上なら +1、それ以外なら -1 とする。下側中央値がしきい値以上となるのは区間和が正の場合に限る。接頭和が一つ変動するたびに、それ未満の累積度数を定数時間で更新し、しきい値以上・超の差を取る。

**関連問題：** [LC2488](https://leetcode.com/problems/count-subarrays-with-median-k/)
