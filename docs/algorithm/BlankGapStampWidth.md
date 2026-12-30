---
title: 禁止点を避ける共通長区間による全許可点の最小被覆数
documentation_of: ../../daily/algorithm/BlankGapStampWidth.hpp
---

列の一部の位置は禁止点、それ以外を許可点とする。正の共通長を一つ決め、禁止点を含まない同じ長さの区間を重複可で選ぶ。全許可点を覆う最小区間数を求める。

## API

`eez::daily::blank_gap_stamp_width(length, blocked)`

選んだ共通幅と最少回数。全て禁止位置なら幅 0・0 回。 禁止位置は 0 始まり・順不同・重複可。負の長さ、不正な位置は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 禁止点を $B$ 個として時間 $O(B\log B)$、領域 $O(B)$。

## 使用例

~~~cpp
#include "daily/algorithm/BlankGapStampWidth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=blank_gap_stamp_width(7,{0,3}); assert(p.width==2 && p.stamps==3);
}
~~~

## 成立する理由

正の各空白区間について、スタンプ幅はその区間長を超えられない。最大の合法幅は最小の空白長であり、各区間を覆う回数の下界である長さ割る幅の切り上げは幅が大きいほど小さい。最後だけ重ねればこの下界を実現できる。

**関連問題：** [ABC185D](https://atcoder.jp/contests/abc185/tasks/abc185_d)
