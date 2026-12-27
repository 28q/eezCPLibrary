---
title: 任意の一マスを反転した後の連結成分数を全て求める
documentation_of: ../../daily/algorithm/SingleToggleComponentProfile.hpp
---

二値盤に対し、他のマスを保ち一マスだけ0↔1と反転する。1の四近傍連結成分数が各マスの反転によっていくつになるかを求める。

## API

`single_toggle_component_profile(occupied)` は `{initial, after}`。全セルの結果はそれぞれ元の盤からの独立な1操作。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleToggleComponentProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [base,after]=single_toggle_component_profile({"111"}); assert(base==1 && after[0][1]==2);
}
~~~
{% endraw %}

## 正当性

追加では隣りの異なる成分数 d を数え、成分数を1−dだけ変える。削除では点双連結分解でその1頂点を除いた成分数を求める。これらから一様な単点塗り・消去後の期待値も計算できる。

## 計算量・制約

時間・空間 $O(HW)$。
