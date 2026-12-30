---
title: 集合列の順列で隣接二集合の積集合サイズの総和を最小化
documentation_of: ../../daily/algorithm/CommonPerformerChangeOrder.hpp
---

各演目の出演者集合が与えられる。すべての演目をちょうど一度ずつ並べ、隣り合う両演目に出る人を一人一回ずつ数える。 早着替え総数の最小値と、達成する演目の順番を返す。

## API

<code>common_performer_change_order(masks)</code>。出演者64種類以下はビット集合、演目 $N\le18$。添字は0始まり。

~~~cpp
#include "daily/algorithm/CommonPerformerChangeOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> v{1,3,2};auto r=common_performer_change_order(v);assert(r.first==1 && r.second.size()==3);
}
~~~

## 正当性と計算量

二演目間の費用は出演者集合の共通部分の大きさ。使用した演目集合と最後の演目を固定すると、次の追加費用は最後の演目だけで決まる。

時間 $O(2^N N^2)$、空間 $O(2^N N)$。
