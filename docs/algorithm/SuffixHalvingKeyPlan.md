---
title: 宝箱を開けるたびに料金を払うか残り全体を半減する
documentation_of: ../../daily/algorithm/SuffixHalvingKeyPlan.hpp
---

順番に箱を開け、今の額から固定料金を引いて得るか、未開封の全額を切捨て半減してから無料で得るかを選ぶ。 最大純利益と各箱の鍵の選択。

## API

`eez::daily::suffix_halving_key_plan(p,price)`

halves[i]=true は今回も半減する無料鍵。P と料金は非負、違反は std::nullopt。N≤INT_MAX。

**計算量：** $O(WN)$ 時間、$O(N+W)$ 空間。入力語長 $W=32$。

## 使用例

~~~cpp
#include "daily/algorithm/SuffixHalvingKeyPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{8,4};
    auto a=suffix_halving_key_plan(p,3);
    assert(a && a->gain==7 && !a->halves[0] && a->halves[1]);
}
~~~

## 成立する理由

今の箱に届いた時点の残りの値は、それまでの無料鍵の回数にしか依存しない。非負 int の値は 31 回で全て 0 になるので、それ以降は同一状態とみなせる。各箱を後ろから、有料で状態維持・無料で一段移動の二択として計算し選択ビットを残す。
