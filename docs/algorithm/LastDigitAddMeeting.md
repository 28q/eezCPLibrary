---
title: 一の位を自分に足して全値をそろえる
documentation_of: ../../daily/algorithm/LastDigitAddMeeting.hpp
---

各手で一つの整数 $x$ を $x+(x\bmod 10)$ にできる。 全要素の共通値と最少総手数、または不可能を返す。

## API

名前空間は `eez::daily`。`last_digit_add_meeting(values)`。空なら (0,0)。固定点（末尾 0）も扱う。共通値は 64 bit。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/LastDigitAddMeeting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=last_digit_add_meeting(A{2,4,8}); assert(r && r->first==8 && r->second==3);
}
~~~

## 正当性と計算量

末尾 0 は停止し、5 は一手で停止する。他の末尾は高々一手で 2,4,8,6 の周期へ入る（既に周期なら 0 手）。この 4 手で値はちょうど 20 増える。初期最大値 $M$ を超え $M+10$ までに全ての周期への入口を過ぎるので、そこでまだ交点があるなら $M+30$ までに一つある。候補値を小さい順に調べ、20 刻みを一括で進める。値は固定点以外で狭義増加なので最初の共通値が最短。

要素数 $N$ に対して時間 $O(N)$、追加空間 $O(1)$。
