---
title: 円環上の 1,2,…,N の加算による列変換の可否
documentation_of: ../../daily/algorithm/CircularStaircaseAdditions.hpp
---

整数列 $P,Q$ に対して、円環上の好きな位置から順に $1,2,\ldots,N$ を全周に加算して $Q$ を作れるか判定する。

## API

`eez::daily::circular_staircase_additions(p,q)`

開始位置別の非負の使用回数。不能なら `nullopt`。 長さの不一致は `invalid_argument`。空列の答えは空列。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/CircularStaircaseAdditions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=circular_staircase_additions({0,0,0},{3,1,2});
    assert(x && *x==std::vector<std::int64_t>({0,1,0}));
}
~~~

## 成立する理由

全体の増加量から操作回数 $T$ は一意。$d_i=Q_i-P_i$ とすると、隣接差は $d_i-d_{i-1}=T-Nc_i$（$c_i$ は位置 $i$ で1を足す回数）。各 $c_i$ が非負整数なら和は $T$。構成結果は目標と全隣接差および総和が一致するので十分。

**関連問題：** [AGC010 B](https://atcoder.jp/contests/agc010/tasks/agc010_b)
