---
title: 点ごとの単価で値を減らし厳密なジグザグにする
documentation_of: ../../daily/algorithm/WeightedZigzagDecrements.hpp
---

位置 i の高さを 1 減らす費用が異なる整数列で、大小関係が交互になる列を作る。 最小費用と完成列。

## API

`eez::daily::weighted_zigzag_decrements(p,price)`

結果は int64_t で入力最小値より低くてもよい。長さ不一致は std::nullopt、最適費用自体が 64 ビットを超える場合は std::overflow_error。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/WeightedZigzagDecrements.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,2,2};
    std::vector<std::uint32_t> c{1,5,1};
    assert(weighted_zigzag_decrements(p,c)->cost==2);
}
~~~

## 成立する理由

偶数位置か奇数位置のどちらかが谷。山を低くしても隣の谷に対する条件が厳しくなるだけなので、山は元のままが最善。各谷は左右の山の小さい方より 1 小さくなるまで必要な分だけ下げる。この二通りの費用を比較する。
