---
title: 一度だけ現れる値を持つ区間を右端別に数える
documentation_of: ../../daily/algorithm/SingletonBearingWindowCounts.hpp
---

整数列の各右端に対して、ちょうど一度だけ出現する値が少なくとも一つある連続区間の個数を求める。

## API

`eez::daily::singleton_bearing_window_counts(a)`

出力 [r] は r を含み r で終わる合法区間数。 同じ区間に一度だけ登場する値が複数あっても1回。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SingletonBearingWindowCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((singleton_bearing_window_counts({1,1,2})==std::vector<int>{1,1,3}));
}
~~~

## 成立する理由

値ごとに、直近の出現を含みその前の出現を含まない左端区間を一つ持つ。右端を進めると一つの値の左端区間だけが置換される。既存の区間被覆木でその和集合の長さを保つ。

**関連問題：** [ABC346G](https://atcoder.jp/contests/abc346/tasks/abc346_g)
