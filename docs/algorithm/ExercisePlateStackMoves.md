---
title: 順に指定されるプレートの多重集合を最少の積み降ろしで用意する
documentation_of: ../../daily/algorithm/ExercisePlateStackMoves.hpp
---

各運動に必要な種類別プレート枚数が順に与えられる。一本のバーの端に一枚ずつ積み降ろしする。運動時は枚数が一致すれば内側の順番は任意。 空で始まり空で終わる全手順の最少操作回数を求める。

## API

`exercise_plate_stack_moves(counts)` は同じ幅の非負32ビット行を受け、64ビット回数を返す。全運動の枚数合計の2倍が64ビットを超す場合は例外。

~~~cpp
#include "daily/algorithm/ExercisePlateStackMoves.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>> a{ {1,0},{1,1},{0,1} }; assert(exercise_plate_stack_moves(a)==6);
}
~~~

## 正当性と計算量

区間の各種類の最小枚数を合計したものを $C$ とする。この $C$ 枚は底に置き続けてよい。任意経路で各種の下側からその最小枚数だけを無視すると残余の合法経路になり、出入りに少なくとも $2C$ 手を省けるからである。残余では全運動を通して存在する種類がなく、最初の底の一枚も必ず外れる。従ってある連続する運動の間に残余が空になる。区間をそこで分け、左右の最少手数和から二重に数えた底の出入り $2C$ を引いたものの最小を採る。

運動数 $E$、品種数 $W$ として時間 $O(E^2W+E^3)$、空間 $O(E^2+W)$。
