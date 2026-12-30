---
title: 狭義増加二列の共通値での遷移による経路重み最大化
documentation_of: ../../daily/algorithm/TwoRoadCheckpointCollection.hpp
---

狭義増加する二列のどちらかの先頭から右へ進み、同じ値の位置でのみ他方の列へ移動できる。いずれかの末尾までに通った値の総和を最大化する。 最大総和と各列を読んだ半開区間の列。

## API

`eez::daily::two_road_checkpoint_collection(a,b)`

共通点は二重に数えない。road=0 は A、1 は B。負数可、片方が空ならその空列を選んでもよい。非増加入力は std::nullopt。各列長≤INT_MAX。

**計算量：** $O(N+M)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoRoadCheckpointCollection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> a{2,4,5,8,10},b{4,6,8,9};
    auto s=two_road_checkpoint_collection(a,b);
    assert(s && s->gain==30);
}
~~~

## 成立する理由

連続する共通点の間では、どちらか一方の列を全て通る以外にない。各共通点で自由に乗り換えられるため、両列の区間和の大きい方を独立に選ぶ。二点同時走査で共通点と各区間和を求める。
