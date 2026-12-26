---
title: 独立に有効化する区間で各点を一度だけ覆う確率
documentation_of: ../../daily/algorithm/ExactOnceRandomSegmentCover.hpp
---

整数点列と半開区間が与えられる。区間ごとに指定された確率で独立に塗るとき、全ての点がちょうど一度塗られる確率を求める。

## API

`eez::daily::exact_once_random_segment_cover(n,segments)`

法 $998244353$ での確率の値。 各区間は $0\le l<r\le N$。分子・分母は $0\le p\le q<998244353$, $q>0$。必ず塗る区間も、決して塗らない区間も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M\log P)$ 時間、$O(N+M)$ 空間。$P=998244353$。

## 使用例

~~~cpp
#include "daily/algorithm/ExactOnceRandomSegmentCover.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(exact_once_random_segment_cover(2,{ {0,1,1,1},{1,2,1,2} })==499122177);
}
~~~

## 成立する理由

必須区間同士が重なれば不可能。その他の全区間が不採用である確率を先に掛け、採用する区間だけオッズ $p/(q-p)$ を掛け直す。必須区間と衝突する任意区間は採用できない。残る集合のうち完全被覆となるものは端点をつなぐ道と一対一。

**関連問題：** [CF2125D](https://codeforces.com/contest/2125/problem/D)
