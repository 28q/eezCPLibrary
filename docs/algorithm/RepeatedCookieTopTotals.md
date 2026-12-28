---
title: ちょうどK個を重複可で選ぶ全多重集合の上位X個の評価合計を求める
documentation_of: ../../daily/algorithm/RepeatedCookieTopTotals.hpp
---

各品種には評価値があり、同一品種を何個でも選べる。個数がちょうど $K$ の選び方は品種ごとの個数だけで区別する。 評価合計の降順上位 $X$ 個を返す。同点でも異なる品種個数なら重複して返し、全通りより多い要求は全て返す。

## API

`repeated_cookie_top_totals(values,k,x)`。kは非負32ビット。出力上限100万。K=0は空の選び方一つ。

~~~cpp
#include "daily/algorithm/RepeatedCookieTopTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{20,10};auto z=repeated_cookie_top_totals(a,4,3);assert((z==std::vector<std::int64_t>{80,70,60}));
}
~~~

## 正当性と計算量

評価降順0位の品を基準に、残りの品種番号だけを非減少な列にする。最後の番号を一つ増やすか最後と同番号を一つ足すと、評価は増えない。非空列の親は、最後が直前と同じなら末尾を消す、異なれば末尾を減らす（単独の番号1だけは空へ）ことで一意。優先キューで高い順に列挙できる。

品種数 $N$、実出力件数 $T$ で時間 $O(N\log N+T\log(T+2))$、空間 $O(N+T)$。
