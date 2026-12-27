---
title: 1歩または2歩で初めて目標以上に達する時刻の分布を求める
documentation_of: ../../daily/algorithm/OneTwoStepFinishLaw.hpp
---

各回、確率 $P/100$ で2、他の場合に1だけ位置が増える。目標以上に初到達する時刻の確率分布と期待値を求める。

## API

`eez::daily::one_two_step_finish_law(target,percent_two)`

probability[t] は t 回で初到達する確率、expected は期待回数。法 998244353 で返す。 $0\le H<998244353,\;0\le P\le100$。目標 0 は直ちに終了。

**計算量：** 法を $p$ として $O(H+\log p)$ 時間、$O(H)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OneTwoStepFinishLaw.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=one_two_step_finish_law(3,100); assert(q.probability[2]==1 && q.expected==2);
}
~~~

## 成立する理由

t−1 回後の位置が H−1 なら必ず終了し、H−2 なら次が2のときだけ終了する。各到達確率はそれまでの2歩の回数の二項分布であり、増加のみなので以前の通過を除く必要はない。

**関連問題：** [ABC280E](https://atcoder.jp/contests/abc280/tasks/abc280_e)
