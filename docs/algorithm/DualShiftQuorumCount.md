---
title: 各位置を A・B・両方に割り当てて二つの総和下限を満たす割当数
documentation_of: ../../daily/algorithm/DualShiftQuorumCount.hpp
---

各日はAのみ、Bのみ、両方のいずれかが勤務する。個人ごとの日別得点と必要合計点を与える。 両方の下限を満たす異なる配置の総数を正確に返す。

## API

`dual_shift_quorum_count(shifts,goal_a,goal_b)`。各得点は32ビット非負、日数24以下。

~~~cpp
#include "daily/algorithm/DualShiftQuorumCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {5,3} }; assert(dual_shift_quorum_count(a,1,1)==1);
}
~~~

## 正当性と計算量

日を二分し、半分ごとの得点対を三択で列挙する。左の得点対をAの昇順に見れば、右で必要なA得点は非増加。Aを満たす右候補を取り込みながら、Bの座標圧縮とFenwick木でBも足りるものを数える。重複した得点でも割当は別なので度数を加算する。

時間 $O(N3^{\lceil N/2\rceil})$、空間 $O(3^{\lceil N/2\rceil})$。
