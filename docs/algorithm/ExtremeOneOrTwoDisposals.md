---
title: 最小二要素または最大一要素を K 回削除する残存和最大化
documentation_of: ../../daily/algorithm/ExtremeOneOrTwoDisposals.hpp
---

整数の袋から、現在最小の二品を一緒に取り除くか、最大の一品を取り除く手をちょうど $K$ 回行う。 残る総和の最大値と二品除去の回数を返す。

## API

`extreme_one_two_disposals(a,k)`。符号付き32ビット値、品数は32ビット以内。空にすることも許す。$K>N$ は不可能として `nullopt`。

~~~cpp
#include "daily/algorithm/ExtremeOneOrTwoDisposals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,2,4,8,10}; auto v=extreme_one_two_disposals(a,2); assert(v && v->retained==12 && v->doubles==1);
}
~~~

## 正当性と計算量

二品除去が $t$ 回で全体から $K+t$ 品以内を取る限り、順番によらず下位 $2t$ 個と上位 $K-t$ 個がなくなる。逆に条件を満たす $t$ はどの順でも実行可能。両側を除いた範囲和を累積和で比較する。

時間 $O(N\log N)$、空間 $O(N)$。
