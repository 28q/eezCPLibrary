---
title: 区間を下側中央値で上書きして指定値に揃える
documentation_of: ../../daily/algorithm/MedianOverwriteConsensus.hpp
---

整数列に対し、任意の非空区間をその下側中央値で塗りつぶせる。全要素を指定値 $T$ に揃えられるか判定する。

## API

`eez::daily::median_overwrite_consensus(a, target)`

到達可否。操作回数の最小化は扱わない。 空列では真。長さ $2$ の中央値は小さいほう。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/MedianOverwriteConsensus.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(median_overwrite_consensus({3,0,2,0,1},1)); assert(!median_overwrite_consensus({1,0,0,1},1));
}
~~~

## 成立する理由

目標値は元から必要である。また $T$ 以上の二点が距離 2 以内になければ、長さ 2 以上の区間で $T$ 以上が過半数になることはなく、個数を増やせない。逆にそのような二点があれば長さ 2 または 3 の高い塊を作り、元の $T$ を消さずその隣まで広げられる。そこを長さ 2 の下側中央値で $T$ にし、隣接する二つの $T$ から長さ 3 の操作で左右へ増やせる。最初の塊に $T$ が含まれる場合は、その操作の中央値を $T$ にするか、隣接する大きな値との長さ 2 の操作を先に行う。

**関連問題：** [CF1350D](https://codeforces.com/problemset/problem/1350/D)
