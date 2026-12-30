---
title: 両端値が等しく経路上の最大値が端点値となる木パス数
documentation_of: ../../daily/algorithm/SummitLevelGoodTreePaths.hpp
---

## 問題

標高付き木に対し、両端の標高が同じで、道中の標高がそれを越えない単純路の個数を求める。単独の駅も数える。

## API

`summit_level_good_tree_paths(parent, height)`。標高は `int32_t`、結果は `uint64_t`。

## 計算量

時間 $O(N\log N)$、補助空間 $O(N)$。

## なぜ正しいか

ある標高 $h$ を端点とする道が使えるのは、$h$ 以下の点だけでその両端がつながる場合だけ。このため標高の低い順に点を有効化して隣点を合併し、今回の標高の点を成分ごとに数えて非順序対を足す。途中に同標高の点がいくつあってもよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SummitLevelGoodTreePaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(summit_level_good_tree_paths({-1,0,1},{2,2,2})==6);
}
~~~
{% endraw %}
