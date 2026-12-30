---
title: 禁止ビット列を除くハミング距離総和の最小化
documentation_of: ../../daily/algorithm/ForbiddenDrinkPreferences.hpp
---

長さ $P$ のビット列の多重集合 $W$ と禁止集合 $F$ に対し、$x\notin F$ かつ $\sum_{w\in W}d_H(x,w)$ が最小となる長さ $P$ のビット列 $x$ と最小値を求める。同値なら辞書順最小、全候補が禁止されていれば解なし。

関連する一般版: [禁止ビット列を除くハミング距離総和最小化](../string/WordRepetitionAndSelection.hpp.html#text-unlisted-binary-preference-optimum)。

## API

`forbidden_drink_preferences(width,wishes,forbidden)`。明示したビット語のみ、長さ1000まで・禁止語の総長200万まで。

~~~cpp
#include "daily/algorithm/ForbiddenDrinkPreferences.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::string> w{"00","00","11"}, f{"00"}; auto z=forbidden_drink_preferences(2,w,f); assert(z && z->complaints==3 && z->recipe=="01");
}
~~~

## 正当性と計算量

ハミング距離総和の各座標の寄与は独立。禁止列のトライ木で、存在しない枝に入った後は各座標の多数決で最適化できる。存在する枝だけ逆順 DP で比較し、禁止葉の費用は無限大とする。同値なら 0 の枝を優先すると辞書順最小解になる。

入力列数 $N$、禁止列数 $F$、長さ $P$ で時間 $O((N+F)(P+1)+P)$、空間 $O(FP+P+1)$。
