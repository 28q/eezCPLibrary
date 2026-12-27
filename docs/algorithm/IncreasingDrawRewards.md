---
title: 直前より大きい目の間だけ得られる報酬の期待値を求める
documentation_of: ../../daily/algorithm/IncreasingDrawRewards.hpp
---

$1,\ldots,N$ が一様に出るサイコロを繰り返し、目が直前の目以下なら終了する。厳密に大きな目には対応報酬を一度得る。初期の目ごとに将来の総報酬の期待値を求める。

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
