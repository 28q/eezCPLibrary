---
title: 各点の許容区間と辺ごとの段差から高さ列を構成する
documentation_of: ../../daily/algorithm/BandedFenceConstruction.hpp
---

各位置の高さを整数区間から選ぶ。隣接する高さの差の絶対値が辺ごとの上限を超えない列を一つ求める。

## API

`eez::daily::banded_fence_construction(lo, hi, step)`

条件を満たす高さ列、または構成不能。 空列は空の解。長さの不一致、逆順の区間または負の段差は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域ともに $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/BandedFenceConstruction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=banded_fence_construction({1,2,5},{1,6,5},{2,2}); assert(x && (*x)[1]==3);
}
~~~

## 成立する理由

位置 $i$ の可能値全体が閉区間なら、次の可能値はそれを両側に辺の上限まで伸ばし、次点の区間と交差したもの。整数の穴は生じない。最後から逆に直前の可能区間へ丸めれば全辺を満たす。

**関連問題：** [CF1469C](https://codeforces.com/problemset/problem/1469/C)
