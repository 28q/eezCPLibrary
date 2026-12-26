---
title: 接頭辞を予算内で買って得る加算列を辞書順最大にする
documentation_of: ../../daily/algorithm/LexicographicPrefixPurchase.hpp
---

長さごとに価格が定まる接頭辞への $+1$ を予算内で何度でも買える。ゼロ列から作れる辞書順最大の列を求める。

## API

`eez::daily::lexicographic_prefix_purchase(costs, budget)`

辞書順最大の各位置の値。隣との差（最後は値そのもの）が各接頭辞の購入回数になる。 価格は全て正。0 以下は `invalid_argument`。予算・購入回数は `uint64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/LexicographicPrefixPurchase.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=lexicographic_prefix_purchase({2,4,5},12); assert(p==std::vector<std::uint64_t>({6,0,0}));
}
~~~

## 成立する理由

右に同価格以下の接頭辞があればそちらへの買い替えが常に有利。右からの厳密最安点だけを残すと価格が増加する。最安を最大回数買って先頭を確定し、残予算で次の長さへ差額だけを払って可能な限り昇格させる。この昇格は既に確定した成分を変えない。

**関連問題：** [CF1870D](https://codeforces.com/problemset/problem/1870/D)
