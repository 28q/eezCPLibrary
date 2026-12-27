---
title: 三つの有界整数を和の順・辞書順に順位付けする
documentation_of: ../../daily/algorithm/SumLayeredTripleRank.hpp
---

三つの正整数の各上限が与えられる。三つ組を成分和の昇順、同じ和は辞書順で並べ、指定順位の三つ組またはその逆を求める。

## API

`eez::daily::SumLayeredTripleRank(a,b,c)`

1 始まりの rank / unrank を行う。成分は重複してよい。 各上限 $1\ldots10^6$、指定順位は $1\ldots ABC$。不正な上限・順位・三つ組は例外。

**計算量：** 順位取得 $O(1)$、逆順位 $O(\log(A+B+C))$ 時間。追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/SumLayeredTripleRank.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    SumLayeredTripleRank f(2,2,2); assert((f.unrank(3)==std::array<int,3>{1,2,1})); assert(f.rank({1,2,1})==3);
}
~~~

## 成立する理由

正の三つ組に対して上限違反を包除する。和の上限には三次の二項係数、和が固定なら二次の二項係数が使える。和と第一成分を二分探索すれば残り二成分は等差順で決まる。

**関連問題：** [ABC200E](https://atcoder.jp/contests/abc200/tasks/abc200_e)
