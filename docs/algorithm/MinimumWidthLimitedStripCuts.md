---
title: 長さ下限と値幅上限を満たすブロックへ最少本数で切る
documentation_of: ../../daily/algorithm/MinimumWidthLimitedStripCuts.hpp
---

列を非空連続区間に分割し、各区間の長さを $L$ 以上、最大値と最小値の差を $S$ 以下とする。必要な最少区間数と切れ目を求める。

## API

`eez::daily::minimum_width_limited_strip_cuts(a,min_length,max_spread)`

最適な各区間の直後の添字。不能なら nullopt。 $L>0$、$S\ge0$。空列の分割は零本。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumWidthLimitedStripCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=minimum_width_limited_strip_cuts({1,2,8,9},2,1); assert(p && (*p==std::vector<int>{2,4}));
}
~~~

## 成立する理由

窓の最大・最小を二つの両端キューで持ち、各右端で幅を守る最も左の始点を進める。長さ下限で決まる最も右の始点との間から、接頭辞の分割数が最小の位置を別の単調キューで選んで親にする。

**関連問題：** [CF487B](https://codeforces.com/contest/487/problem/B)
