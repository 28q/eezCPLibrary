---
title: 等サイズ分割における各組の r 番目値の総和最大化
documentation_of: ../../daily/algorithm/RankedShareGroups.hpp
---

全品を大きさ $s$ の組に分け、各組の価値の降順で $r$ 番目の品を受け取る。 取り分総和の最大値と、実現する組の元添字を求める。

## API

`ranked_share_groups(values,s,r)`。$1\le r\le s$、品数は $s$ の倍数かつ32ビット以内。符号付き32ビット値。返値は最大和 `score` と各組の元添字 `groups`。

~~~cpp
#include "daily/algorithm/RankedShareGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{2,4,1,2,7,8}; auto g=ranked_share_groups(a,3,2); assert(g.score==9 && g.groups.size()==2);
}
~~~

## 正当性と計算量

全品を降順とする。各組の第 $r$ 位をさらに降順に並べたとき、先頭 $j$ 組にはその $j$ 番目以上の品が少なくとも $jr$ 個必要。従って $j$ 番目は全体の第 $jr$ 位以下。上位を $r$ 個ずつに区切って各組に割り当て、残りの小さい品で $s$ 枠まで埋めれば全上界に同時に達する。

時間 $O(N\log N)$、空間 $O(N)$。
