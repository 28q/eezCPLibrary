---
title: 開始費用と日産を持つ独立な生産ラインで、正味の目標量に達する最初の日を求める
documentation_of: ../../daily/algorithm/IndependentSetupPaybackDay.hpp
---

各ラインは初日に一度だけ開始費用を払い、以後毎日決まった数量を生産する。任意の組合せを並行稼働でき、開始費用は最終産出から差し引く。 正味産出の目標に達する最短日数と、その日に正の寄与を持つライン番号を返す。達成不能なら解なし。

## API

`independent_setup_payback_day(lines,goal)`。各ラインは(日産,開始費用)の非負32ビット整数、目標は $10^{18}$ 以下。目標0の解は0日。

~~~cpp
#include "daily/algorithm/IndependentSetupPaybackDay.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {2,2},{3,2} };auto z=independent_setup_payback_day(a,6);assert(z && z->day==2 && z->lines.size()==2);
}
~~~

## 正当性と計算量

日数 $d$ を固定すると、各ラインの正味産出は独立し、正のものだけ採用するのが最適。合計は日数について単調。残り目標を一つで達成できるかは除算で先に検査するので、総産出の大きい場合も積はあふれない。

ライン数 $N$、単独達成の最短時間上界 $H$ で時間 $O(N\log(H+2))$、空間 $O(N)$。
