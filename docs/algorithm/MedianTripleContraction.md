---
title: 隣り合う三点を中央値一個に縮約する
documentation_of: ../../daily/algorithm/MedianTripleContraction.hpp
---

連続する三要素を中央値一個に置換し、列 P を指定列 Q にできるか判定する。 可能なら各三分割とその中央値を、実行順に返す。

## API

`eez::daily::median_triple_contraction(p,q,n_limit)`

既定 N≤56、最大 64。予算超過は `std::length_error`、不能は `std::nullopt`。各 join の [left,middle1),[middle1,middle2),[middle2,right) は既に一要素に縮約済みの元区間。成功時は $(N-M)/2$ 手。

**計算量：** $O(N^4+MN^2)$ 時間、$O(N^2+MN)$ 空間（最大 64 相異値）。

## 使用例

~~~cpp
#include "daily/algorithm/MedianTripleContraction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,0,2,5},q{2,5};
    auto a=median_triple_contraction(p,q);
    assert(a && a->size()==1 && a->front().value==2);
}
~~~

## 成立する理由

各生き残りは奇数長の連続区間からできる。全ての奇数長区間の可能な最終値を、P に現れる値の 64 ビット集合で記録。最後の三分割で中央値 v を得るには、一つの子が v を持ち、残る二つから v 以下と v 以上を選べれば必要十分。各集合の最小・最大順位だけでこの条件を集約する。最後に目標の各値に対応する区間分割を DP で選び、成功した三分割を後順に出力する。
