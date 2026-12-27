---
title: 全チームが同点になる総当たりの結果を最少引き分け数で構成する
documentation_of: ../../daily/algorithm/EqualTableDrawSchedule.hpp
---

全チームが他の各チームと一試合ずつ対戦する。勝ちは3点、引き分けは双方1点、負けは0点。 全員同点となる結果のうち引き分けが最少のものを定数時間で個別照会できる形で返す。

## API

`EqualTableDrawSchedule(n)` の `draws()` は引分数、`result(i,j)` は $i$ の勝ち・引分・負けを1,0,-1で返す。チーム数は正、同一チームとの対戦は例外。

~~~cpp
#include "daily/algorithm/EqualTableDrawSchedule.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    EqualTableDrawSchedule t(4); assert(t.draws()==2 && t.result(0,2)==0 && t.result(0,1)==1);
}
~~~

## 正当性と計算量

チームを円に並べ、時計回りの短い側が勝つ。正反対なら引き分け。全員の勝・分・負数が等しい。引分数を $d$ とすると、総得点 $3N(N-1)/2-d$ は $N$ の倍数でなければならず、偶数チームでは $d\equiv N/2\pmod N$、奇数では0件が最小。

準備・一対戦の照会ともに時間・空間 $O(1)$。
