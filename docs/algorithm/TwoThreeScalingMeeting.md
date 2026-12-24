---
title: 2 倍または 3 倍して全要素を同じ値にする
documentation_of: ../../daily/algorithm/TwoThreeScalingMeeting.hpp
---

正整数の各要素を 1 手で 2 倍または 3 倍にできる。 共通値と、そこまでの総乗算回数の最小の組を求める。

## API

名前空間は `eez::daily`。`multiply_two_three_meeting(values)`。0 や達成不能なら `nullopt`。空なら共通値 1・0 手とする。共通値は 64 bit。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TwoThreeScalingMeeting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=multiply_two_three_meeting(A{12,18}); assert(r && r->first==36 && r->second==2);
}
~~~

## 正当性と計算量

各整数から 2 と 3 の因子のみを取り切った残りは不変で、全員で一致が必要十分。共通値が持つ 2 の個数と 3 の個数は、入力での各最大個数以上が必要。両方をちょうど最大にして不足分だけ掛ければ最少である。32 bit 入力なら共通値は入力最大の二乗以下。

要素数 $N$、最大値 $M$ に対して時間 $O(N\log M)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
