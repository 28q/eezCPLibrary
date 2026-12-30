---
title: 現在の仕事を必ず残す各接頭辞で予算内の最少一時削除を求める
documentation_of: ../../daily/algorithm/IndependentExamPrefixDrops.hpp
---

非負整数列の各接頭辞に対し、最後の要素を必ず残し、要素和が指定上限以下となるように他の要素を最少個数削除する。各問い合わせは独立に扱う。

## API

`eez::daily::independent_exam_prefix_drops(a,budget)`

各位置の最少削除数。現在の仕事だけで超過した位置は −1。 削除の効果は次の位置へ持ち越さない。予算は非負 int64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IndependentExamPrefixDrops.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((independent_exam_prefix_drops({3,4,2,9},6)==std::vector<int>{0,1,1,-1}));
}
~~~

## 成立する理由

残せる過去件数は所要時間の短い順に取ると最大。時間を座標圧縮し、累積件数と累積時間を二本の Fenwick 木で記録。予算内で丸ごと使える時間帯と次の同値グループの一部を数える。

**関連問題：** [CF1185C2](https://codeforces.com/contest/1185/problem/C2)
