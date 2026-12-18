---
title: 固定個数の組合せの順位と逆引き
documentation_of: ../../daily/algorithm/CombinationIndex.hpp
---

$0,\dots,N-1$ から $K$ 個を重複なく選ぶ組合せに対して、同じ個数の組合せ内での順位と逆引きを求める。

## API

- `bounded_binomial_count(n,k,cap)`：$\binom nk$ が `cap` 以下ならその値、超過なら `std::nullopt`。$k>n$ は0。
- `colex_combination_rank(n,a)`：組合せ $a$ を昇順の配列で受け取る。最大の異なる要素で比較する colex 順の0始まり順位を返す。64ビット超過は `std::nullopt`。
- `colex_combination_unrank(n,k,rank)`：指定順位の組合せを返す。組合せの総数が64ビットを超えても順位が収まればよい。

## 計算量

二項係数は $O(\min(K,N-K))$ 回以下の最大公約数で計算する。順位は $K$ 回の二項係数、逆引きは $O(K\log(N+1))$ 回の二項係数を使う。逆引きの出力領域は $O(K)$。

~~~cpp
#include "daily/algorithm/CombinationIndex.hpp"
#include <cassert>
int main() {
    const std::vector<std::uint64_t> a{1,3,5};
    const auto k=eez::daily::colex_combination_rank(7,a);
    assert(k && *k==14 && eez::daily::colex_combination_unrank(7,3,*k)==a);
}
~~~
