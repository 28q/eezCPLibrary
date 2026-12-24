---
title: 値の書き換えで連続する N 種類を一つずつ集める
documentation_of: ../../daily/algorithm/ContinuousBagReplacement.hpp
---

$N$ 個の値を持つ多重集合に対して、1 手で 1 要素を任意の非負整数に書き換えられる。 連続する $N$ 個の異なる値を一つずつ持つための最少手数を求める。

## API

名前空間は `eez::daily`。`minimum_contiguous_value_replacements(values)`。最終値は 32 bit の範囲を超えてもよい。空なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ContinuousBagReplacement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_contiguous_value_replacements(A{1,2,2,3,20})==2);
}
~~~

## 正当性と計算量

残せる元の品はすべて異なる値で、その最大最小差は $N-1$ 以下。逆にこの条件を満たす異なる値群は、非負の長さ $N$ の値区間に拡張でき、足りないものを余った個体に書いて完成する。従って重複除去した整列値を尺取りする。

要素数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
