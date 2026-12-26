---
title: 下位四分の一を除く採点で相手に追いつく追加試合数を求める
documentation_of: ../../daily/algorithm/RankedQuartersPursuit.hpp
---

同数の得点を持つ二人について、それぞれ全試合の下位 $\lfloor N/4\rfloor$ 回を捨てて合計点を出す。追加試合では自分が満点 $M$、相手が0点を得る。 自分の合計点が相手以上になる最少の追加試合数を求める。

## API

`ranked_quarters_pursuit(own,rival,max_score=100)`。同長の非負32ビット列で全点が満点以下。試合数は32ビット以内。

~~~cpp
#include "daily/algorithm/RankedQuartersPursuit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a(4,0),b(4,100); assert(ranked_quarters_pursuit(a,b)==4);
}
~~~

## 正当性と計算量

追加 $x$ 回で採用は $K=N+x-\lfloor(N+x)/4\rfloor$ 回。自分は追加満点を優先し、相手は元の高得点を優先するため降順累積和で比較できる。追加1回で採用数が変わらなければ相手は不変、1増えれば相手の増加は満点以下で自分には満点が加わる。よって差は単調非減少。$4N$ 回で元の点をすべて捨てられるので十分。

時間 $O(N\log N)$、空間 $O(N)$。
