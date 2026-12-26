---
title: 参加・不参加の全員が規模に納得できる人数を列挙する
documentation_of: ../../daily/algorithm/HappyParticipationSizes.hpp
---

各人にしきい値がある。参加者は参加人数が自分の値より大きいときだけ、不参加者は参加人数が自分の値より小さいときだけ満足する。 全員が満足できる参加人数を昇順に返す。

## API

`happy_participation_sizes(thresholds)` は人数の列を返す。人数は非負32ビット、しきい値は符号付き32ビット。各解 $k$ の参加者はしきい値が $k$ 未満の人に一意に決まる。

~~~cpp
#include "daily/algorithm/HappyParticipationSizes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,1}; assert((happy_participation_sizes(a)==std::vector<std::size_t>{0,2}));
}
~~~

## 正当性と計算量

$k$ 人の場合、しきい値 $k$ と等しい人は参加・不参加のどちらでも不満。他はしきい値が $k$ 未満の人だけを参加させればよい。この人の数が $k$ で、同値がない条件を整列後の左右の境界で調べる。

時間 $O(N\log N)$、空間 $O(N)$。
