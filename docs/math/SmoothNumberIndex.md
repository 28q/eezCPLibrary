---
title: 指定素因数だけからなる整数の順位・個数
documentation_of: ../../daily/math/SmoothNumberIndex.hpp
---

## 問題

利用できる素数の集合と上限に対して、その素数だけを使う正整数の区間個数と k 番目の値を求める。

## API

- `SmoothNumberIndex(primes, limit, max_products=1000000)`:
  1以上 `limit` 以下が対象。`limit=0` なら空、正なら1は素数集合が空でも含む。重複素数をまとめ、上限を超える素数は積の列挙に使わない。
  渡す値は実際に素数であること。2未満は `std::invalid_argument` だが素数判定は行わず、合成数を渡した場合に異なる積を重複なく数える保証はない。
  `max_products` は左右それぞれの保存個数の上限（どちらも1を含む）であって、全体の格子状の組数の上限ではない。超過は `std::length_error`。上限が正の場合の予算0も拒否する。
- `count_leq(x)` / `count_range(a,b)`: 上限以内の $[1,x]$ / $[a,b]$ の該当数。
  引数・結果は `std::uint64_t`。索引の上限を超える右端は切り詰め、逆順区間は個数0。
- `kth(rank)`: 値の昇順の0始まり順位。範囲外なら `std::nullopt`。

## 計算量

片側の列挙数を $L,R$、入力素数数を $P$、正の上限を $U$ とする。
前計算は $O(P\log P+P(L+R)+L\log L+R\log R)$、保存領域 $O(L+R)$。
各個数は $O(L+R)$、順位選択は $U\ge2$ で $O((L+R)\log U)$。上限1では順位照会1回分の費用だけ。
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
