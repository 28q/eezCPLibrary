---
title: 部分木の指定深度にある駅ラベルを回文に並べられるか
documentation_of: ../../daily/algorithm/SubtreeDepthStationPalindrome.hpp
---

## 問題

根付き木の各駅に記号がある。問い合わせる部分木と絶対深度にちょうど一致する全駅の記号を取り出し、回文に並べられるか判定する。

## API

`SubtreeDepthStationPalindrome(parent,label)` は一駅一記号（0–63）で索引を作る。`can(u,h)` の深さ $h$ は根を 0 とする。対象が空なら `true`。

## 計算量

構築時間・空間 $O(N)$、各照会 $O(\log N)$。

## なぜ正しいか

同深度の駅を DFS の入時刻順に並べると、指定部分木に属す駅は連続範囲になる。範囲の二端は二分探索できる。各ラベルを一ビットに符号化し、累積 XOR の差から奇数回現れる記号を得る。奇数の記号が高々一種類なら、かつそのときに限り回文を作れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SubtreeDepthStationPalindrome.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0},c{0,1,2};SubtreeDepthStationPalindrome h(p,c);
    assert(!h.can(0,1) && h.can(1,1));
}
~~~
{% endraw %}
