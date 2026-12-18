---
title: 下降位置をちょうど指定した順列数
documentation_of: ../../daily/math/DescentSetPermutationCount.hpp
---

## 問題

順列の長さ $n$ と下降位置の集合に対して、その位置でのみ下降する順列の個数を求める。

## API

`eez::daily::descent_set_permutation_count<T>(n,descents[,choose])`

下降位置は $1\le i<n$ で $p_{i-1}>p_i$ を表す。昇順で重複のない添字列を渡す。範囲外・非昇順・重複のある入力には `invalid_argument`。
デフォルトは Pascal の加法で二項係数を作り、包除で数える。結果型 `T` には加算・減算・乗算が必要で、除算はしないため合成数法でも使える。
`choose` を渡す場合は、同じ係数域で $\binom ab$ を返す `choose(a,b)` を用意する。
下降位置が空なら、長さ0を含めて答えは1。

## 計算量

下降位置の個数を $d$ とする。

- `choose` 付き：$d>0$ で二項係数を $O(d^2)$ 回照会し、ほかに時間 $O(d^2)$、追加領域 $O(d)$。$d=0$ の照会は長さが正なら1回、空順列なら0回。
- デフォルト版：時間 $O(n^2)$、追加領域 $O(n)$。$d=0$ なら定数時間・空間。

## 使用例

~~~cpp
#include "daily/math/DescentSetPermutationCount.hpp"
#include <cassert>
int main() {
    const std::vector<std::size_t> d{1};
    assert(eez::daily::descent_set_permutation_count<long long>(3,d)==2);
}
~~~
