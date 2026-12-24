---
title: 隣接要素を加算結合して最長の非減少列を残す
documentation_of: ../../daily/algorithm/NondecreasingSegmentSumMerges.hpp
---

正整数列の隣接二要素を和にまとめ、非減少な結果列の要素数を最大にする。 最適な各区間の右端（排他的）。最少結合回数は N−区間数。

## API

`eez::daily::nondecreasing_segment_sum_merges(p,budget)`

P は正に限る。既定 400 万表セルで、超過は std::length_error。非正値は std::nullopt。

**計算量：** $O(N^2\log N)$ 時間、$O(N^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NondecreasingSegmentSumMerges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{5,2,2};
    auto a=nondecreasing_segment_sum_merges(p);
    assert(a && a->size()==1 && a->front()==3);
}
~~~

## 成立する理由

各結合結果は連続区間の和。すでに k−1 区間になった接頭辞 j ごとに、その最小の最終区間和 d を保持する。次の右端 i に接続できる条件は $S_i\ge S_j+d$。接続可能な j のうち最も右なら、今回の最終和を最小にでき、将来に最も有利である。各層で閾値を並べ替えて走査し、前駆を記録する。
