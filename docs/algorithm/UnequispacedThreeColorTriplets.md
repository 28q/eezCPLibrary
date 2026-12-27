---
title: 等間隔でない異色三つ組を中央位置別に数える
documentation_of: ../../daily/algorithm/UnequispacedThreeColorTriplets.hpp
---

3色の列から相異なる色の3位置 $i<j<k$ を選び、$j-i\ne k-j$ となる選び方を各中央位置について求める。

## API

`eez::daily::unequispaced_three_color_triplets(a)`

戻り列の j 番目が中央位置 j の答え。 色は0,1,2。各位置の答えは int64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、返り値を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/UnequispacedThreeColorTriplets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(unequispaced_three_color_triplets({0,0,1,2})[2]==1);
}
~~~

## 成立する理由

左側・右側の2色の個数積から全候補を数え、中央から同じ距離にあるペアだけ個別に引く。

**関連問題：** [ABC162D](https://atcoder.jp/contests/abc162/tasks/abc162_d)
