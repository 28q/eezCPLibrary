---
title: 隣り合う横棒を置かないあみだくじの到着列別の個数
documentation_of: ../../daily/algorithm/LadderRowConfigurations.hpp
---

W 本の縦線に H 段の横棒を置き、同じ段に隣接する横棒がない配置だけを許す。指定列から下りたときの到着列別の配置数を求める。

## API

`ladder_row_configurations(h,w,start,mod)`。1≤W≤16、開始列0始まり。与えた既設横棒を修復する問題ではなく、すべてのH段の配置の計数。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LadderRowConfigurations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((ladder_row_configurations(1,3,0,100)==std::vector<std::uint32_t>{2,1,0}));
}
~~~
{% endraw %}

## 正当性

1段の横棒集合をビットマスクで列挙し、隣接する1がないマスクだけ採用する。各列から左・右・そのままへの個数が分かるので、独立なH段を3方向の遷移としてDPで積み重ねる。

## 計算量・制約

時間 $O(W2^W+HW)$、領域 $O(W)$。
