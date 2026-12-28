---
title: 読み手固有の歩数で数え直す円環から、全員の脱落順を求める
documentation_of: ../../daily/algorithm/CallerStepCircleElimination.hpp
---

読み手を1と数え、指定された歩数の位置にいる人を除く。その直後の人が次の読み手となる。初期の読み手も指定する。 生存者を末尾に含む除去順を返す。

## API

`caller_step_circle_elimination(steps,start=0)`。1〜100万人、歩数は正の64ビット。

~~~cpp
#include "daily/algorithm/CallerStepCircleElimination.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{8,2,4,2};assert((caller_step_circle_elimination(a)==std::vector<std::size_t>{3,1,0,2}));
}
~~~

## 正当性と計算量

生存者の順位に読上数−1を足し、生存数の剰余を取る。削除後は同じ順位（末尾なら0）が次に読む。Fenwick木の累積順位選択で元番号に戻す。

時間 $O(N\log(N+2))$、空間 $O(N)$。
