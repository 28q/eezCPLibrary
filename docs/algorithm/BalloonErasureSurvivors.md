---
title: 削除要素とその両隣の積の報酬の最大化（残存列指定）
documentation_of: ../../daily/algorithm/BalloonErasureSurvivors.hpp
---

一点を削除する時点で残存する左右隣の値と自身の値の積を得る。指定した値列を残し、その総得点を最大化する。 最大報酬と削除する元添字の順序。

## API

`eez::daily::balloon_erasure_survivors(p,q,limit)`

場外の隣人の値は 1。P の値域は 0～10000、既定 N≤250、絶対上限 500。不正な初期値は `std::out_of_range`、予算超過は `std::length_error`、目標が部分列でなければ `std::nullopt`。

**計算量：** $O(N^3+MN^2)$ 時間、$O(N^2+MN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BalloonErasureSurvivors.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,5,8},q;
    auto a=balloon_erasure_survivors(p,q);
    assert(a && a->reward==167 && a->erase.size()==4);
}
~~~

## 成立する理由

残す二つの要素の間は独立。両端を残して隙間の最後に点 k を消す報酬はその両端と k の積なので、左右の最適報酬にそれを足し最大化する。続いて Q の各値に対応させる元添字を DP で選び、隙間の最適報酬を合算する。重複値のどの出現を残すかも最適化の対象。

**関連問題：** [LeetCode 312: Burst Balloons](https://leetcode.com/problems/burst-balloons/)（全削除の場合）
