---
title: 部分集合の所属反転と集合サイズの一括加算
documentation_of: ../../daily/algorithm/ActiveCohortRewards.hpp
---

各操作で指定位置の所属を反転し、その直後に所属する全要素へ現在の集合の要素数を加える。 全操作後の各位置の累積加算値を求める。

## API

`active_cohort_rewards(n,toggles)` は空席から開始。人は0始まり、各人の64ビット得点を返す。人数・手数は非負32ビット。

~~~cpp
#include "daily/algorithm/ActiveCohortRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> t{0,1,0}; auto a=active_cohort_rewards(3,t); assert((a==std::vector<std::uint64_t>{3,3,0}));
}
~~~

## 正当性と計算量

全体に配った一人当たりの点を時刻方向に累積する。入場の直前の累積点を覚えておけば、退場直前の累積点との差がこの出席期間の得点になる。最後まで出席している期間も同じ差分で閉じる。

時間 $O(N+Q)$、空間 $O(N)$。
