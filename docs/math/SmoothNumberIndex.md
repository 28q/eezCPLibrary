---
title: 指定素因数だけからなる整数の順位・個数
documentation_of: ../../daily/math/SmoothNumberIndex.hpp
---

## 問題

利用できる素数の集合と上限に対して、その素数だけを使う正整数の区間個数と k 番目の値を求める。

## API

- `SmoothNumberIndex(primes, limit, max_products=1000000)`:
  1 以上 limit 以下を対象とし、1 は素数集合が空でも含む。重複素数をまとめる。
  渡す値は実際に素数であること。2 未満は拒否するが、素数判定はしない。
  片側でも積の保存数が予算を超えれば std::length_error。
- `count_leq(x)` / `count_range(a,b)`: 上限以内の \\([1,x]\\) / \\([a,b]\\) の該当数。
  引数・結果は uint64_t。
- `kth(rank)`: 0-indexed の昇順順位。範囲外なら std::nullopt。

## 計算量

片側の列挙数を \\(L,R\\)、入力素数数を \\(P\\)、正の上限を \\(U\\) とする。
前計算は \\(O(P\log P+P(L+R)+L\log L+R\log R)\\)、保存領域 \\(O(L+R)\\)。
各個数は \\(O(L+R)\\)、順位選択は \\(O((L+R)(1+\log U))\\)。
素因数分解の一意性により、各整数は左右のちょうど一組に対応する。
積の比較は除算で行い、閾値を超える乗算を避ける。素数群が大きいと列挙数は急増する。

## 使用例

~~~cpp
#include "daily/math/SmoothNumberIndex.hpp"
#include <cassert>
int main() {
    const eez::daily::SmoothNumberIndex index({2,3},20);
    assert(index.count_leq(10)==7);
    assert(index.kth(5)==8);
}
~~~
