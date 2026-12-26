---
title: 隣接する許可ペアを消しきる手順数
documentation_of: ../../daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp
---

列の元の添字に対するペアの許可集合が与えられる。現在隣り合う許可ペアを選び続けて全員を消す手順を、実行順まで区別して数える。

## API

`eez::daily::adjacent_friendly_pair_erase_histories(n,pairs,mod)`

指定した正の法で手順数を返す。空列の空手順も数える。 n は元の人数（偶数）、pairs は相異なる添字の組。左右順は不問で、重複登録しても操作種類は増えない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^3+E)$ 時間、$O(N^2)$ 空間（$E$ は登録ペア数）。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(adjacent_friendly_pair_erase_histories(4,{ {0,1},{2,3} },100)==2);
}
~~~

## 成立する理由

左端の相手を固定する。間の全員が消えてからそのペアを消す部分手順と、相手より右の独立な部分手順を、各側の順序を保って交ぜる。交ぜ方には二項係数を用い、逆元を使わず Pascal の漸化式で求める。

**関連問題：** [ABC217F](https://atcoder.jp/contests/abc217/tasks/abc217_f)
