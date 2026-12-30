---
title: 先頭5項から3項を削除して同値3項組の個数を最大化
documentation_of: ../../daily/algorithm/FiveCardTripleHarvest.hpp
---

長さ3Nの整数列に対して、先頭5項から任意の3項を削除する。削除3項がすべて同じ値なら1点を得る。最後の3項の得点も含め、得点を最大化する。

## API

`eez::daily::five_card_triple_harvest(cards)`

各段の先頭5枚に残す2枚の順は問わない。 $1\le N\le20000$、異なる値数 $D\le3000$。値は任意 int。

**計算量：** $O(ND+D^2+N\log N)$ 時間、$O(D^2+N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FiveCardTripleHarvest.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(five_card_triple_harvest({1,2,1,1,2,2})==2);
}
~~~

## 成立する理由

二枚の持越しの値を状態にする。旧二枚を残す場合は全状態に共通の加点。旧一枚と新一枚を残す遷移は旧一枚固定の最大値と、捨てる二枚・旧一枚が同値の場合だけを調べる。新二枚を残す遷移も全体の最大と同値対だけで足りる。

**関連問題：** [ABC176F](https://atcoder.jp/contests/abc176/tasks/abc176_f)
