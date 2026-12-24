---
title: 対称な要素対の絶対差をすべて同じにする
documentation_of: ../../daily/algorithm/MirroredDifferenceChanges.hpp
---

範囲 [0,K] の整数列の一点を同範囲の任意値に変え、左右対称な全ペアに同じ絶対差を持たせる。 最小編集数、共通差、その完成列。

## API

`eez::daily::mirrored_difference_changes(p,k)`

奇数長の中央は変更しない。不正値は std::nullopt。N≤INT_MAX。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MirroredDifferenceChanges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,1,2,4,3};
    auto a=mirrored_difference_changes(p,4);
    assert(a && a->moves==2);
}
~~~

## 成立する理由

対を x≤y とすると、元の差なら 0 手、$0\le d\le\max(y,K-x)$ なら一方だけで可能、それ以外は 2 手。従って「1 手以下で済む対」は d を大きくすると減る一方であり、既存差に一致したときだけ追加で 1 手安い。0 と各既存差だけを評価すればよい。
