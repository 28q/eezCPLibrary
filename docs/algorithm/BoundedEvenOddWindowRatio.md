---
title: 偶数と奇数の個数比が指定分数以下の区間を数える
documentation_of: ../../daily/algorithm/BoundedEvenOddWindowRatio.hpp
---

整数列のうち奇数を一つ以上含み、偶数個数と奇数個数の比が $A/B$ 以下となる非空区間を求める。

## API

`eez::daily::bounded_even_odd_window_ratio(a,numer,denom)`

各右端で終わる該当区間数。A は非負、B は正。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BoundedEvenOddWindowRatio.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(bounded_even_odd_window_ratio({2,2,2},1,1)==std::vector<int>(3));
}
~~~

## 成立する理由

偶数に B、奇数に −A を与えると区間和が0以下という条件になる。奇数なしの非空区間は正なので含まれない。累積値間の大小関係を座圧 Fenwick 木で数える。

**関連問題：** [LC4013](https://leetcode.com/problems/count-subarrays-with-even-odd-ratio-ii/)
