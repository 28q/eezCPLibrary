---
title: 同じ正方形を重ねずに置くとき辺全体が一致する対数を最大化する
documentation_of: ../../daily/algorithm/SquareFullSideContactLimit.hpp
---

同じ大きさの正方形N枚を平面に重ならず置く。角や辺の一部分だけでなく、一辺全体が一致する正方形対の最大個数と最適な配置寸法を求める。

## API

`square_full_side_contact_limit(n)`。左揃えで完全な行の後に端数行を置く。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquareFullSideContactLimit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=square_full_side_contact_limit(7); assert(x.pairs==8 && x.width*x.full_rows+x.tail==7);
}
~~~
{% endraw %}

## 正当性

全辺接触で連結な各成分は一つの正方格子に乗る。別成分は回転・移動して境界の一辺を付けられるので最適解を連結にできる。H行W列にまたがる配置の露出辺は少なくとも2(H+W)。HW≥Nを満たす最小のH+Wは幅を⌈√N⌉としたコンパクトな配置で達成される。

## 計算量・制約

$1\le N\le10^{18}$。整数二分探索で時間 $O(\log N)$、空間 $O(1)$。
