---
title: 現在値から定数減算して取得するか接尾辞を半減して取得する総和最大化
documentation_of: ../../daily/algorithm/SuffixHalvingKeyPlan.hpp
---

整数列を先頭から順に処理する。各段階で先頭値から固定費用を引いた値を得るか、残りの全値を切り捨て半減してから先頭値を得る。得られる総和を最大化する。 最大純利益と各箱の鍵の選択。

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
