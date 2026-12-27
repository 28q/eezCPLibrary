---
title: 接頭辞の重複最大値で置換し続けた全状態の総和
documentation_of: ../../daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp
---

非負整数列の各位置を、その接頭辞に二回以上出現する最大値（無ければ 0）で同時に置換する。全要素が 0 になるまで、初期状態を含む全状態の要素総和を求める。

## API

`eez::daily::repeated_prefix_duplicate_maximum_sum(a)`

総和を int64_t で返す。表現できないときは overflow_error。 値 0 と空列も可。出現回数は毎回の変換で数え直す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(repeated_prefix_duplicate_maximum_sum({2,2,2})==12);
}
~~~

## 成立する理由

一回の変換で列は非減少になる。二回目の列では末尾以外の正の定数区間が二要素以上続くため、次回からは 0 を先頭に加える一つの右シフトになる。後続の総和は残り長さを重みにして一括で足せる。

**関連問題：** [CF1990C](https://codeforces.com/contest/1990/problem/C)
