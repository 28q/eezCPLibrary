---
title: 二列から空でない接頭辞を一つずつ選び平均を最大化する
documentation_of: ../../daily/algorithm/JointPrefixMaximumAverage.hpp
---

二つの整数列から非空接頭辞を一つずつ取り出す。結合した列の要素平均が最大になる二つの長さを求める。

## API

`eez::daily::joint_prefix_maximum_average(first,second)`

最適な接頭辞長、合計値を返すので分母は二つの長さの和。どちらかが空なら nullopt。 列長は異なってよい。浮動小数に丸めず有理比較し、同率なら長さの組が辞書順最小のものを選ぶ。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(M+N\log M)$ 回の有理比較、空間 $O(M)$（第一列長 $N$、第二列長 $M$）。

## 使用例

~~~cpp
#include "daily/algorithm/JointPrefixMaximumAverage.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=joint_prefix_maximum_average({1,100},{5,6}); assert(p && p->first==2 && p->second==1 && p->sum==106);
}
~~~

## 成立する理由

累積和の点を置くと求めたい平均は、第一列を反転配置した始点から第二列の点に向かう傾きである。第二列の点の上側凸包だけを残すと各始点からの傾きは単峰となり、最初の最大点を二分探索できる。

**関連問題：** [CSES3361](https://cses.fi/problemset/task/3361)
