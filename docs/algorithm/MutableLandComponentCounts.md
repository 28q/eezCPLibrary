---
title: セル設定の時系列に対する陸地連結成分数
documentation_of: ../../daily/algorithm/MutableLandComponentCounts.hpp
---

初期二値盤とセルを0または1に設定する更新列に対し、初期および各更新後に存在する1の四近傍連結成分数を求める。

## API

`mutable_land_component_counts(initial,writes)`。同値の再代入も時刻を一つ進める。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MutableLandComponentCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=mutable_land_component_counts({"101"},{{{0,1},true},{{0,1},false}}); assert((p==std::vector<int>{2,1,2}));
}
~~~
{% endraw %}

## 正当性

各隣接辺が両端とも1である期間を半開区間として列挙し、時間軸の区間木へ登録する。深さ優先走査中はロールバックDSUでその時刻の辺のみを合併。陸地数から成功した合併回数を引くと成分数になる。

## 計算量・制約

$V=HW$ とし時間 $O((V+Q)\log(Q+2)\log(V+2))$、空間 $O((V+Q)\log(Q+2))$。
