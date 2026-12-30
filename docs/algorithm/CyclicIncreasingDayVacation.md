---
title: 連結した 1,…,L_i の周期列から固定長区間の最大和
documentation_of: ../../daily/algorithm/CyclicIncreasingDayVacation.hpp
---

長さ L[i] の等差数列 (1,2,…,L[i]) を順に連結してできる周期列から、長さ X の連続区間を選ぶ。その区間和の最大値と開始位置を求める。

## API

`eez::daily::cyclic_increasing_day_vacation(months,days)`

最大報酬と終了する月・日（0始まりの月、1始まりの日）。零日なら終了月は -1。 各月は正の日数。選ぶ日数は零以上かつ一周期以下。一周期の三角数の総和が int64_t に入らない入力は overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(1)$ 作業空間。

## 使用例

~~~cpp
#include "daily/algorithm/CyclicIncreasingDayVacation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=cyclic_increasing_day_vacation({1,4},3); assert(p.reward==9 && p.month==1);
}
~~~

## 成立する理由

終点が月末でないとする。終点の日番号に一を足した値が始点以上なら、右へずらしても損をせず、始点の月が変われば始端番号は一に戻る。そうでなければ始点の日番号が終点より大きいので、左へずらすたび損をせず、始点の月が変わる前に終点が前月末に達する。従って月末で終わる最適窓がある。二周期を走査し、余分な月初分を三角数で引く。

**関連問題：** [CF1358D](https://codeforces.com/contest/1358/problem/D)
