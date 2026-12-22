---
title: 長さ制限付き最適二進接頭符号
documentation_of: ../../daily/optimization/LengthLimitedPrefixCode.hpp
---

## 問題

記号の重みと符号語の長さ上限が与えられる。上限を守る接頭符号のうち、重み付き符号長を最小にする長さを求める。

## API

`length_limited_prefix_code<T>(weights,max_length)`

入力は `span<const T>`。負の重み、および浮動小数点の非有限値は `std::invalid_argument`。
記号数 $N\ge2$ で $$\mathrm{max\_length}<\lceil\log_2 N\rceil$$ なら `nullopt`。
記号数0なら長さ配列は空、記号数1なら長さ0を返し、どちらも重み付き合計は0。
`lengths` は元の記号順の長さ、`weighted_length` は重み付き合計。符号語自体は生成しない。
組み合わせた中間の重みや最終費用が固定幅整数に収まらない場合は `std::overflow_error`。
浮動小数点で計算途中が非有限になる場合も同じ例外。最適性を厳密に扱う用途では丸めのない係数型を使う。
$$L=\min(\mathrm{max\_length},N-1)$$ とする（$N\ge2$）。

参考: [Larmore and Hirschberg, A Fast Algorithm for Optimal Length-Limited Huffman Codes](https://ics.uci.edu/~dhirschb/pubs/LenLimHuff.pdf)。

## 計算量

可行な $N\ge2$ では時間・領域ともに $O(NL)$。$L\ge\lceil\log_2 N\rceil$ なので、最初の整列時間もこの上界に含まれる。
長さ上限が不足するときは重み検査と結果配列の初期化だけで時間・領域 $O(N)$。$N\le1$ は定数。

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
