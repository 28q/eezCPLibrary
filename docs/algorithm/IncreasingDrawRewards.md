---
title: 直前値を超える限りの離散一様抽出の累積重み期待値
documentation_of: ../../daily/algorithm/IncreasingDrawRewards.hpp
---

1,…,N を独立一様に抽出する。直前値以下なら終了し、真に大きい場合は対応重みを得て繰り返す。初期値ごとに将来の重み和の期待値を求める。

## API

`eez::daily::increasing_draw_rewards(values)`

初期の目 $0,\ldots,N$ 別の期待値を法 998244353 で返す。初期が 0 の場合は一投目が常に有効。 列長 $1\le N<998244353$。報酬は符号付き int。番号 $y$ の値は values[y-1]。

**計算量：** $O(N)$ 時間、出力以外の追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/IncreasingDrawRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=increasing_draw_rewards({7}); assert((q==std::vector<int>{7,0}));
}
~~~

## 成立する理由

初期の目 $i$ から継続する候補は $j>i$ のみで、それぞれ報酬と $j$ から先の期待値が加わる。候補の合計を降順に一つずつ更新すると各初期値を定数時間で処理できる。

**関連問題：** [ABC326E](https://atcoder.jp/contests/abc326/tasks/abc326_e)
