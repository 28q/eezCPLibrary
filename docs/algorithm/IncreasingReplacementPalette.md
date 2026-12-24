---
title: 共通の置換候補で狭義増加列へ直す
documentation_of: ../../daily/algorithm/IncreasingReplacementPalette.hpp
---

整数列 P の各点を何度でも使える共通候補の値に置換し、狭義増加列にする。 最小置換回数と修正済み列。

## API

`eez::daily::increasing_replacement_palette(p,bank,budget)`

元値は候補に無くてもその位置で保持可能。不能は std::nullopt、既定 800 万セル超過は std::length_error。

**計算量：** 和集合の相異値数 $U$、入力全長 $L$ として $O(L\log L+NU)$ 時間、$O(L+NU)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IncreasingReplacementPalette.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,5,3,6,7},b{1,3,2,4};
    auto a=increasing_replacement_palette(p,b);
    assert(a && a->moves==1 && a->result[1]==2);
}
~~~

## 成立する理由

元値と候補をまとめて座標圧縮し、直前の値ごとに最少編集回数を持つ。次を値 v にする費用は、元値なら 0、共通候補なら 1。それより小さい直前値の最小費用は順位走査で維持する。前駆の順位をたどって実際の列へ戻す。
