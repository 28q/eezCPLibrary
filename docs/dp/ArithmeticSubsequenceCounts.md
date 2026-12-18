---
title: 長さごとの等差部分列数
documentation_of: ../../daily/dp/ArithmeticSubsequenceCounts.hpp
---

## 問題

符号付き整数列が与えられる。取り出す位置を区別し、各長さの等差部分列の個数を求める。

## API

`arithmetic_subsequence_counts<T>(values)`

入力は `span<const int64_t>`。部分列の添字は昇順で、連続である必要はない。公差のキーは符号と大きさを分けており、符号付き 64 ビットには収まらない差も比較できる。
戻り値の添字が長さで、長さ0は空列の1通り、長さ1・2ではすべての添字の選び方が等差部分列になる。公差 0 と負の公差も数える。
係数型 $T$ に加法と0・1が必要。中間値を含めてあふれない型または剰余型を使う。

[AtCoder ABC362 E: Count Arithmetic Subsequences](https://atcoder.jp/contests/abc362/tasks/abc362_e) は長さ 1 以上の出力を用いる例。

## 計算量

時間 \(O(n^3)\)、領域 \(O(n^2)\)

## 使用例

~~~cpp
#include "daily/dp/ArithmeticSubsequenceCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::int64_t> a{1,2,3,2,3};
    const auto got=eez::daily::arithmetic_subsequence_counts<long long>(a);
    assert(got==std::vector<long long>({1,5,10,3,0,0}));
}
~~~
