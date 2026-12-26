---
title: 二度の降雨の間に湖を乾かす日を割り当てる
documentation_of: ../../daily/algorithm/RainDryLakeAssignment.hpp
---

正数がその湖への降雨、零が任意の湖を一つ乾かせる日を表す。水が残る湖へ再び雨が降らないよう、晴れの日の排水先を決める。

## API

`eez::daily::rain_dry_lake_assignment(weather)`

実現する日別の割当。雨日は `-1`、使わない晴天は `0`、使う晴天は湖番号。不能なら `nullopt`。 列中の負数は `invalid_argument`。湖番号は正で同じ番号が再登場してよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RainDryLakeAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=rain_dry_lake_assignment({1,2,0,0,2,1}); assert(p && (*p)[2]==2 && (*p)[3]==1);
}
~~~

## 成立する理由

同じ湖の連続した雨を一組の締切要求とみなす。再び雨が降るたび、直前の雨より後の未使用晴天のうち最も早い日を割り当てる。より遅い日を使った解と交換すれば、後続要求に残る日は不利にならない。

**関連問題：** [LC1488](https://leetcode.com/problems/avoid-flood-in-the-city/)
