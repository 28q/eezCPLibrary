---
title: バイト列のアフィンギャップ局所アラインメント
documentation_of: ../../daily/string/LocalAffineAlignment.hpp
---

## 問題

2つのバイト列と、文字を対応させる得点およびギャップの費用に対して、両列から連続区間を1つずつ選ぶ。
区間内の文字を順番に対応させ、得点からギャップの費用を引いた値が最大になる整列と対象区間を求める。
両区間を空にする得点0の解も許す。

## API

- `eez::daily::local_affine_alignment(a,b,pair_score={},gap={},traceback=true)`。`pair_score(x,y)` は2つの `unsigned char` を受け取り、`int` や `int64_t` などの整数得点を返す。既定の一致は2、不一致は−1。
- `LocalAffineGaps{first_open,first_extend,second_open,second_extend}` は`first_*` は第1列だけ、`second_*` は第2列だけの文字を消費する列の費用。長さ $L$ の連続ギャップには `open` と $(L-1)$ 回の `extend` を課す。ギャップの側が変わると開き直す。
- 返値は `score`、0始まり半開区間の `first_range,second_range` と `columns`。列は `AlignmentColumn::pair`、`first_only`、`second_only`。`traceback=false` では `columns` が空になるが、区間と得点は返る。同点の最適解ではいずれか1つを選ぶ。
- 最大得点が0なら空区間2つを返す。得点は $[-10^{12},10^{12}]$、ギャップ費用は $[0,10^{12}]$。得点・ギャップ費用の範囲外は `std::invalid_argument`。合計長が $9\times10^6$ を超える場合は `std::length_error`。

~~~cpp
#include "daily/string/LocalAffineAlignment.hpp"
#include <cassert>
int main() {
    const auto v=eez::daily::local_affine_alignment("xxABC","ABCyy");
    assert(v.score==6 && v.first_range.first==2 && v.second_range.second==3);
}
~~~

## 計算量

任意の位置から整列を開始できる動的計画法。最後の列が文字対か、どちらの側のギャップかを状態とする。
両列の長さを $N,M$ として、非空の場合、得点関数をちょうど $NM$ 回呼ぶ。1回にかかる時間を最低1単位として $T$ とすると時間 $O(NMT)$。空間は復元ありで $O(NM)$、なしで $O(M)$。一方が空なら、得点関数を使わず定数時間・領域で返る。

参考：[Smith–Waterman の局所整列](https://doi.org/10.1016/0022-2836(81)90087-5)、[Gotoh のアフィンギャップ](https://doi.org/10.1016/0022-2836(82)90398-9)。
