---
title: 全区間を二群に分け、群内の共通整数点数の和を最大化する
documentation_of: ../../daily/algorithm/DoubleIntervalConsensusSplit.hpp
---

閉整数区間が二本以上与えられる。各区間をどちらか一群に入れ、両方を空でないようにする。 二つの共通部分に含まれる整数点数の和の最大値を返す。

## API

`double_interval_consensus_split(intervals)`。32ビット符号付き端点。区間は空でない。

~~~cpp
#include "daily/algorithm/DoubleIntervalConsensusSplit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>>a{ {1,4},{2,5},{3,8} };assert(double_interval_consensus_split(a)==9);
}
~~~

## 正当性と計算量

最大左端と最小右端を取る区間が同群なら、他群を一本だけに縮めてもその一方の共通部分は縮まらない。別群なら、最小右端を持つ群の最大左端以下で始まる区間をその群へ移してよい。これにより左端順での一切れ目になる。他群が空になる場合は singleton の場合に戻せる。よって各一本とその補集合、または各接頭辞と接尾辞を試せばよい。

時間 $O(N\log N)$、空間 $O(N)$。
