---
title: 一人の実績が変わったあと首位の顔ぶれが変わったか調べる
documentation_of: ../../daily/algorithm/ChangingOutputLeaders.hpp
---

全員が同じ初期得点で始め、一回に一人の得点だけが増減する。最高点の全員を順位表の首位として掲示する。 各更新で首位集合が変わったかと現在の最高得点を求める。

## API

`ChangingOutputLeaders(n,initial,static_baseline)`。第三引数 true なら得点が初期値のまま動かない追加集団を置く。`change(i,delta)` が変化有無、`top()` が最高値または空。表示順は無視。64ビット得点範囲外への加算は例外。

~~~cpp
#include "daily/algorithm/ChangingOutputLeaders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ChangingOutputLeaders l(2); assert(l.change(0,3)); assert(!l.change(0,2)); assert(l.change(1,5) && l.top()==5);
}
~~~

## 正当性と計算量

更新対象以外の得点は変わらない。対象が更新前後とも首位でなければ他の首位は不変。参加・脱落なら必ず変化する。前後とも首位なら、他の首位が加入または離脱した場合に限り首位人数が変わる（更新方向の片側のみ）。従って対象の首位所属と首位人数だけで判定できる。

人数 $N$・異なる得点数 $D$ で初期化 $O(N)$、更新 $O(\log(D+2))$、最高値照会 $O(1)$、空間 $O(N+D)$。
