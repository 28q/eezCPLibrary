---
title: 開始前の棄権者を指定し、トーナメントの各回戦に発生する不戦勝数を求める
documentation_of: ../../daily/algorithm/KnockoutWalkoverRounds.hpp
---

完全二分の固定トーナメント表があり、開始前に一部の番号の選手が棄権する。両方不在なら勝者なし、一方だけなら不戦勝とする。 各回戦の不戦勝の件数と総数を返す。

## API

`knockout_walkover_rounds(rounds,withdrawn)`。rounds≤20、選手番号は0始まり。重複する棄権指定は無視する。

~~~cpp
#include "daily/algorithm/KnockoutWalkoverRounds.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{2,3};auto z=knockout_walkover_rounds(2,a);assert(z.total==1 && z.rounds[1]==1);
}
~~~

## 正当性と計算量

各部分木に一人でも選手がいれば、その部分からは一人だけ次へ進む。子の出場有無の排他的論理和がその対戦の不戦勝で、親の出場有無は論理和である。

枠数 $B=2^R$、棄権入力数 $W$ で時間 $O(B+W)$、空間 $O(B)$。
