---
title: 長さ制限付き最適二進接頭符号
documentation_of: ../../daily/optimization/LengthLimitedPrefixCode.hpp
---

## 問題

記号の重みと符号語の長さ上限が与えられる。上限を守る接頭符号のうち、重み付き符号長を最小にする長さを求める。

## API

`length_limited_prefix_code<T>(weights,max_length)`

重みは非負。上限を満たせなければ `nullopt`。一つだけの記号には空の符号語を割り当てる。
`lengths` は元の記号順の長さ、`weighted_length` は重み付き合計。符号語自体は生成しない。
固定幅整数で重みの和が表せなくなった場合は例外。比較と加算の順序が整合する正確な型を選ぶ。
\(L\) は長さ上限と \(n-1\) のうち小さい方。

参考: [Larmore and Hirschberg, A Fast Algorithm for Optimal Length-Limited Huffman Codes](https://ics.uci.edu/~dhirschb/pubs/LenLimHuff.pdf)。

## 計算量

時間 \(O(n\log(n+1)+nL)\)、領域 \(O(nL+n)\)。

## 使用例

~~~cpp
#include "daily/optimization/LengthLimitedPrefixCode.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const std::vector<long long> w{1,1,1,100};
    const auto p=eez::daily::length_limited_prefix_code<long long>(w,2).value();
    assert(p.weighted_length==206 && p.lengths==std::vector<std::size_t>({2,2,2,2}));
}
~~~
