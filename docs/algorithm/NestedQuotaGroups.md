---
title: 各サイズ以上の品数にそれぞれ上限がある組へ、全品を最少組数で配る
documentation_of: ../../daily/algorithm/NestedQuotaGroups.hpp
---

各品のサイズは $1,\ldots,K$。どの組も各 $t$ について、サイズ $t$ 以上の品を $c_t$ 個まで含められる。 必要な組数が最少となる元添字による組分けを返し、不可能なら解なし。

## API

`nested_quota_groups(sizes,caps)`。caps[t-1] はサイズ $t$ 以上の上限。上限が単調でなくてもよく、上限0は該当品を禁止する。

~~~cpp
#include "daily/algorithm/NestedQuotaGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{1,2,2,3}, cap{4,1,1}; assert(nested_quota_groups(a,cap)->size()==3);
}
~~~

## 正当性と計算量

各 $t$ について該当する品数を上限で割り上げた値が組数の下界。これらの最大値を $G$ とし、サイズの降順に $G$ 組を巡回して配ると、任意の接頭辞で各組の件数の差は高々1。したがって全ての上限を同時に満たす。

時間 $O(N\log N+K)$、空間 $O(N+K)$。
