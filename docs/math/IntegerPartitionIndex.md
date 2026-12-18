---
title: 整数分割の個数・順位・復元
documentation_of: ../../daily/math/IntegerPartitionIndex.hpp
---

## 問題

合計 \(n\) と部分の上限が与えられる。整数分割の個数、辞書順の順位、指定順位の整数分割を求める。

## API

`IntegerPartitionIndex(n[,max_part,distinct]), count(), rank(parts), kth(k)`

部分は正で非増加順に並べ、その列同士を辞書順の昇順に並べる。順位は0始まり。
たとえば $n=4$ では `[1,1,1,1]` が順位0、`[4]` が最後。$n=0$ には空分割が1個ある。`distinct=true` なら各部分を相異なるものに限定する。
`count()` は \(2^{64}\) 未満なら `value`。それ以上なら `at_least_two_to_64=true` とし、`value` は0を返す。この場合の0は個数ではない。
`kth(uint64_t k)` は有効な順位なら分割、個数未満でなければ `nullopt`。個数が $2^{64}$ 以上ならすべての `uint64_t` 順位が有効。`rank` は不正な分割、または順位が \(2^{64}\) 以上で `nullopt`。
\(M\) は \(n\) と指定した部分上限の小さい方。\(L\) は照会で扱う分割の長さ。

## 計算量

構築と領域 \(O((n+1)(M+1))\)、順位 \(O(L+1)\)、復元 \(O(1+L\log(M+1))\)。

## 使用例

~~~cpp
#include "daily/math/IntegerPartitionIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::IntegerPartitionIndex index(4);
    assert(index.count().value==5 && index.kth(2).value()==std::vector<std::size_t>({2,2}));
    assert(index.rank(std::vector<std::size_t>{4})==4);
}
~~~
