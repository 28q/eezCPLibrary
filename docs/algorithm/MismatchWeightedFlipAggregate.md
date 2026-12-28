---
title: 残り不一致数を費用に掛けるビット修正の最短費用を全入力対で合計する
documentation_of: ../../daily/algorithm/MismatchWeightedFlipAggregate.hpp
---

各位置の反転費用 $c_i$ が与えられる。反転時に目標と異なる位置数を $D$ として $Dc_i$ を支払う。すべての二値列の順序対について最小費用を合計する。

## API

`eez::daily::mismatch_weighted_flip_aggregate(costs)`

総和を法 1000000007 で返す。同じ二列の費用は0。 各費用は非負 int。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MismatchWeightedFlipAggregate.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(mismatch_weighted_flip_aggregate({2})==4);
}
~~~

## 成立する理由

正しい位置を余分に反転して後で戻す手は除去しても他の費用を増やさない。不一致は安い順に直す。各選択位置は自分自身の1回分と、後に直す各位置との組の分だけ課金される。部分集合全体への各寄与を足してから初期列数を掛ける。

**関連問題：** [ABC150E](https://atcoder.jp/contests/abc150/tasks/abc150_e)
