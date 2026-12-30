---
title: 右・下・両方向の未定義セルの補完と単調路の組数
documentation_of: ../../daily/algorithm/AllDirectionLabelPaths.hpp
---

右・下・両方を許す標識と未指定マスのある盤を与える。各未指定を三種いずれかに決め、許可された方向で左上から右下へ進む経路との組を何通り作れるか求める。

## API

`all_direction_label_paths(board)`。R は右、D は下、X は両方、? は未指定。終点の標識も補完する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AllDirectionLabelPaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(all_direction_label_paths({"??"})==6);
}
~~~
{% endraw %}

## 正当性

各未指定標識を三種から一様に選ぶと、ある一方向を通せる確率は2/3。単調路は同じマスを二度訪れず、現在地の標識は到達確率と独立。期待経路数をDPで足し、最後に全補完数を掛ける。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(W)$。
