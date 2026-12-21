---
title: 固定個数の組合せの順位と逆引き
documentation_of: ../../daily/algorithm/CombinationIndex.hpp
---

$0,\dots,N-1$ から $K$ 個を重複なく選ぶ組合せに対して、同じ個数の組合せ内での順位と逆引きを求める。

## API

- `bounded_binomial_count(n,k,cap)`：$\binom nk$ が `cap` 以下ならその値、超過なら `nullopt`。
  $k>n$ では $0$、`cap` を省略した場合は `UINT64_MAX`。
- `colex_combination_rank(n,a)`：組合せ $a$ を昇順の配列で受け取る。最大の異なる要素が小さい方を先にする colex 順の $0$ 始まり順位を返します。
  重複、逆順、または範囲外の要素は `std::invalid_argument`。順位が `UINT64_MAX` を超えれば `nullopt`。ただしあふれを検出した後も、残りの要素の妥当性は検査します。
- `colex_combination_unrank(n,k,rank)`：指定順位の組合せを昇順で返します。範囲外の順位や $k>n$ は `nullopt`。
  全組合せ数が `UINT64_MAX` を超えても、指定順位が実在し表現できれば復元できます。空組合せの順位は $0$。有効な順位でも、出力配列の長さが型の上限を超える場合は `std::length_error`。

## 計算量

二項係数は $O(\min(K,N-K))$ 回以下の最大公約数で計算する。順位は $K$ 回の二項係数、逆引きは $O(K\log N)$ 回の二項係数を使う（$N\le1$ では定数回）。逆引きの出力領域は $O(K)$。

~~~cpp
#include "daily/algorithm/CombinationIndex.hpp"
#include <cassert>
int main() {
    const std::vector<std::uint64_t> a{1,3,5};
    const auto k=eez::daily::colex_combination_rank(7,a);
    assert(k && *k==14 && eez::daily::colex_combination_unrank(7,3,*k)==a);
}
~~~
