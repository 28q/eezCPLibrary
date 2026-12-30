---
title: 一様頂点部分集合の木最小連結部分木に含まれる未選択頂点数の期待値
documentation_of: ../../daily/algorithm/ExpectedUnmarkedSeedHubs.hpp
---

## 問題

木の各駅を独立に確率二分の一で選ぶ。選択駅を全てつなぐ最小部分木に含まれる未選択駅の個数の期待値を求める。

## API

`expectation(parent)` に根を `-1` とする親配列を渡す。独立公平選択の期待値を $10^9+7$ 上で返す。選択駅がゼロまたは一駅の時、中継数はゼロ。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

頂点 $v$ が中継になるのは、$v$ が未選択で、$v$ を削除した後の二つ以上の成分に選択駅がある場合に限る。そのような選び方は $2^{N-1}-1-\sum_C(2^{|C|}-1)$ 通り。これを各頂点で足して全選び方 $2^N$ で割る。成分サイズは根付き木の部分木サイズで得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExpectedUnmarkedSeedHubs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1};assert(ExpectedUnmarkedSeedHubs::expectation(p)==125000001);
}
~~~
{% endraw %}
