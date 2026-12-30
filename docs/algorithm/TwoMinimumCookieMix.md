---
title: 最小二値を重み付き和に置換して全値を閾値以上にする最少回数
documentation_of: ../../daily/algorithm/TwoMinimumCookieMix.hpp
---

毎手もっとも小さい 2 値 $x\le y$ を選び、1 個の値 $x+2y$ に混ぜる。 全値が基準以上になるまでの手数または不可能を返す。

## API

名前空間は `eez::daily`。`minimum_cookie_mixes(values,threshold)`。基準は 32 bit。空の袋は条件を満たす。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/TwoMinimumCookieMix.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_cookie_mixes(A{1,2,3,9,10,12},7)==2);
}
~~~

## 正当性と計算量

同値のどれを選んでも得られる多重集合は同じで、進行は決定的。最小値が基準未満で 2 個未満なら不可能。基準以上の値どうしの大小は停止まで関係せず、基準で打ち切った値をヒープで扱えば桁あふれを防げる。

初期要素数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
