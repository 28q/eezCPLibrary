---
title: 最小長つき最大平均区間
documentation_of: ../../daily/optimization/MaximumDensitySegment.hpp
---

整数列と最小長に対して、長さが下限以上の連続区間のうち、平均が最大になる区間とその平均を求める。

## API

- `eez::daily::maximum_density_segment(a, minimum_length)`：`int64_t` の列と正の下限 $L$ を受け取る。`numerator` は区間和、`denominator` は区間長、`left,right` は0始まりの半開区間 $[l,r)$ の両端。分数は約分しない。同じ平均値なら辞書順最小の $(l,r)$。
- $L=0$ は `invalid_argument`。入力長 $N$ が上限内で $L>N$ なら `nullopt`（値の検査はしない）。

## 制約（適用条件）

- $N>10^6$ なら `length_error`、要素の絶対値が $10^6$ を超えると `out_of_range`。有効範囲では平均を符号付き64ビット整数の交差積で厳密に比較し、負の平均にも対応する。
- 接頭辞和の点列から下側凸包を作り、傾きの最大値を二分探索。$1\le L\le N$ で、二分探索する終点の個数を $Q=N-L+1$ とする。$Q\ge2$ なら時間 $O(N+Q\log Q)$、$Q=1$ なら $O(N)$。領域は $O(N)$。

検索例：平均が最大の区間、長さ下限つき平均最大、maximum density segment.

## 使用例

~~~cpp
#include "daily/optimization/MaximumDensitySegment.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::int64_t a[]{-10, 9, 0, 9};
    const auto best = maximum_density_segment(a, 2);
    assert(best && best->left == 1 && best->right == 4);
    assert(best->numerator == 18 && best->denominator == 3);
}
~~~
