---
title: 間隔制約つき交互増減部分列の要素和を最大化する
documentation_of: ../../daily/algorithm/SpacedZigzagScore.hpp
---

隣り合う選択位置の間を $K$ 以上空けた非空部分列から、狭義に交互増減するものの最大和と添字列を求める。

## API

`eez::daily::spaced_zigzag_score(a,k)`

score と0始まりの positions。K は正。1項は常に可。空列は nullopt。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SpacedZigzagScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(spaced_zigzag_score({5,4,2},2)->score==7);
}
~~~

## 成立する理由

最後の増減方向別の最適部分列を持つ。候補を K 項遅らせて登録し、狭義に小さい・大きい値域の最大を二本の Fenwick 木から取得して親を逆にたどる。

**関連問題：** [LC3915](https://leetcode.com/problems/maximum-sum-of-alternating-subsequence-with-distance-at-least-k/)
