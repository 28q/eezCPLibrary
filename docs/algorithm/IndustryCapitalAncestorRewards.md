---
title: K 頂点選択で非選択祖先数の選択頂点別総和最大化
documentation_of: ../../daily/algorithm/IndustryCapitalAncestorRewards.hpp
---

## 問題

首都を根とする木でちょうど K 駅を産業駅とし、残りを観光駅にする。各産業駅から首都までに通る観光駅数の総和を最大化する。

## API

`industry_capital_ancestor_rewards(parent,k)`。木の根を首都とする。$0\le k\le N$。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

産業駅の下に観光駅があるなら二者を交換しても、途中の観光駅分は増え、産業祖先が一つ減る他の産業駅にも損はない。よって産業駅の子孫も産業駅となる最適解がある。そのとき各産業駅 $v$ は深さから産業祖先の組を引くことに寄与し、降順の利得 $d(v)-(|T_v|-1)$ で選べばよい。この値は子ほど厳密に大きく、選択は自動的に子孫閉となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IndustryCapitalAncestorRewards.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto [s,chosen]=industry_capital_ancestor_rewards({-1,0,1,0},1);
    assert(s==2 && chosen.front()==2);
}
~~~
{% endraw %}
