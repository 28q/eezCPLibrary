---
title: 厳密子孫全体の単位減算と親側一点加算による根値最大化
documentation_of: ../../daily/algorithm/RootCreditByDescendantLevies.hpp
---

## 問題

非負残高のある木で、非葉駅に 1 加算し、その厳密な全子孫から各 1 を引く。途中も非負に保つときの根の最大残高を求める。

## API

`root_credit_by_descendant_levies(parent,balance)`。残高は非負 32 bit、結果は 64 bit。根しかない木では操作できない。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

部分木全体から一様に引ける上限を考える。葉ではその残高。内部駅の残高が子から引ける最小上限以上ならその上限をそのまま使う。低ければこの駅を一回補うたび子孫の余力を一回消費するため、両者の平均の床が上限。子から先に補い、最後に根で徴収すれば途中も負にならない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RootCreditByDescendantLevies.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(root_credit_by_descendant_levies({-1,0,1},{2,1,7})==6);
}
~~~
{% endraw %}
