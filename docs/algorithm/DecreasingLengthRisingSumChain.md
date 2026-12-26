---
title: 長さが一つずつ減り和が増える非交差区間を最も多く選ぶ
documentation_of: ../../daily/algorithm/DecreasingLengthRisingSumChain.hpp
---

列から左順で互いに交わらない区間を残す。長さが順に $k,k-1,\ldots,1$、区間和が厳密増加となる最大の $k$ を求める。

## API

`eez::daily::decreasing_length_rising_sum_chain(a)`

選べる区間数の最大値。空列は零。 入力は正に限らず任意の int。隣り合う区間は可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\sqrt N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DecreasingLengthRisingSumChain.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(decreasing_length_rising_sum_chain({1,1,4})==2);
}
~~~

## 成立する理由

長さ $k-1$ から始まる有効な鎖について、各接尾辞で先頭区間の和の最大値を持つ。その値より小さい区間和を左に付ければ鎖を延ばせる。必要な総長は三角数なので、段数は平方根で抑えられる。

**関連問題：** [CF1582E](https://codeforces.com/contest/1582/problem/E)
