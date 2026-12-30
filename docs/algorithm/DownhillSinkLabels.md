---
title: 厳密な標高降下の有向グラフで到達する終点の一意性分類
documentation_of: ../../daily/algorithm/DownhillSinkLabels.hpp
---

標高の各マスから四近傍の厳密に低い全マスに流れる。各出発点について、水がたどり着く窪地が一つならその番号、複数なら分水嶺を返す。

## API

`downhill_sink_labels(heights)`。同じ標高の隣同士には流れない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DownhillSinkLabels.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=downhill_sink_labels({{1,3,2}}); assert((v[0]==std::vector<std::int32_t>{0,-1,2}));
}
~~~
{% endraw %}

## 正当性

標高の昇順で処理する。低い隣がなければ自身が窪地。すべての低い隣が同じ窪地だけに流れるときに限り、その窪地が唯一の終点になる。

## 計算量・制約

$S=HW$ に対して時間 $O(S\log S)$、空間 $O(S)$。
