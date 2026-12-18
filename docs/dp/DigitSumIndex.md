---
title: 桁の和による整数の順位・復元
documentation_of: ../../daily/dp/DigitSumIndex.hpp
---

## 問題

整数の上限 \(U\)、基数 \(b\)、桁和 \(S\) が与えられる。\([0,U]\) の該当する整数の個数、順位、指定順位の値を求める。

## API

`DigitSumIndex(upper,base,digit_sum), count(), kth(k), rank(x)`

\(2\le b\le36\)、上限は符号なし64ビット、基数と桁和は `unsigned`。基数が範囲外なら `std::invalid_argument`。可能な桁和を超えた場合は空の索引になり、桁 DP 表を作らない。桁数をそろえるための先頭 0 は桁和を変えない。
順位は 0 始まり、数値順。`kth(k)` は個数以上の順位、`rank(x)` は範囲外または桁和が違う値に対して `std::nullopt`。数字 0 は桁和 0 のときだけ含む。
前処理の内部で大きい桁 DP 個数は飽和させるが、指定範囲での結果は 64 ビットに正確に収まる。\(D\) は桁数。

[Codeforces 919B: Perfect Number](https://codeforces.com/problemset/problem/919/B) は十進桁和 10 の例。

## 計算量

前処理 \(O(Db(S+1))\)、領域 \(O(D(S+1))\)、`count()` は $O(1)$、`kth` と `rank` は $O(Db)$。

## 使用例

~~~cpp
#include "daily/dp/DigitSumIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::DigitSumIndex index(98,10,10);
    assert(index.kth(0)==19 && index.rank(28)==1);
}
~~~
