---
title: 数字 0〜8 を +1、9 を 1,0 に置換する反復後の総桁数
documentation_of: ../../daily/algorithm/DecimalGrowthPopulation.hpp
---

十進数字の多重集合に対し、全数字を同時に 0〜8 なら次の数字、9 なら 1 と 0 の二数字へ置き換える。 指定反復回数後の数字の総数を指定法で求める。

## API

`DecimalGrowthPopulation table(max_steps,mod=1000000007)`。 `table.total(digits,steps)` は指定世代後の合計。各粒は0..9。前計算範囲外は例外。入力粒数 $N$ とは別に世代数上限 $S$ を決める。

~~~cpp
#include "daily/algorithm/DecimalGrowthPopulation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DecimalGrowthPopulation table(10); std::vector<std::uint8_t> a{1,9,1,2}; assert(table.total(a,1)==5);
}
~~~

## 正当性と計算量

0 から $t$ 世代後の粒数を $f(t)$ とすると $t<10$ では 1。10世代で 0 と 1 に分かれ、1 は 0 より一世代進んでいるので、その後は $f(t)=f(t-10)+f(t-9)$。数字 $d$ の初期粒から $s$ 世代後は $f(s+d)$。各粒は相互作用しないため独立に加算する。

前計算時間・空間 $O(S+1)$、一照会 $O(N)$。
