---
title: 無作為に二項を差で縮約した列の二次モーメントを求める
documentation_of: ../../daily/algorithm/RandomOrderedDifferenceMoments.hpp
---

整数列の相異なる二位置を順序つき一様に選び、両方を除いて差を追加する。各残存長で総和の二乗と各項二乗和の期待値を求める。

## API

`eez::daily::random_ordered_difference_moments(a)`

添字 k に残り k 項の sum_square と squares_sum を法998244353で返す。1≤N<998244353。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/RandomOrderedDifferenceMoments.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(random_ordered_difference_moments({1,4})[1].sum_square==9);
}
~~~

## 成立する理由

二項 x,y の代わりに x−y を残すと、総和 S は S−2y、二乗和 U は U−2xy。順序つき二位置で平均すれば、次の時刻の二つの期待値は現在の S² と U の期待値だけから決まる。

**関連問題：** [ABC450G](https://atcoder.jp/contests/abc450/tasks/abc450_g)
