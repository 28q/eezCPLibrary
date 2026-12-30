---
title: 隣接位置と左右対称位置が異色になる3彩色の最小費用
documentation_of: ../../daily/algorithm/ReflectedHousePainting.hpp
---

偶数長の列の各位置に3色の費用が与えられる。隣接位置および左右対称位置の両端を異色にする最小彩色費用を求める。

## API

`eez::daily::reflected_house_painting(cost)`

最小塗装費用。費用は負でもよい。 偶数長のみ。奇数長は `invalid_argument`。空列は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 固定 3 色で時間 $O(N)$、補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/ReflectedHousePainting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<int,3>> c(4,{1,5,9}); assert(reflected_house_painting(c)==12);
}
~~~

## 成立する理由

外から内に家を二軒ずつ塗る。決定済みの家に対する新しい制約は、左右それぞれの直前の色だけなので、その 2 色を状態にして全候補を比較する。異なる 2 色を列挙すれば中央の隣接制約も満たす。

**関連問題：** [LC3429](https://leetcode.com/problems/paint-house-iv/)
