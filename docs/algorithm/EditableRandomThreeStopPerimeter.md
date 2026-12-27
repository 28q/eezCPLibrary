---
title: 道路長の更新に追従する無作為三駅周回の平均距離
documentation_of: ../../daily/algorithm/EditableRandomThreeStopPerimeter.hpp
---

## 問題

木の道路長を一本ずつ更新する。一様に選ばれた相異なる三駅を一周する距離の期待値を各更新後に求める。

## API

`EditableRandomThreeStopPerimeter(parent,length)`（3 駅以上）。`set(v,w)` は駅 `v` の親辺長を更新。`pair_sum()` は順序なし駅対距離の整数和、`expectation()` は `long double`。長さは非負 32 bit。和が `uint64_t` を超える入力・更新は `overflow_error`。

## 計算量

構築 $O(N)$、更新・照会 $O(1)$、空間 $O(N)$。

## なぜ正しいか

辺の片側に $s$ 駅あると $s(N-s)$ 対がそこを通る。各辺の距離和への係数は変化しないので一本の差し替えは定数時間。無作為な三駅の三辺はそれぞれ一様な無順序駅対だから、周回期待値は $6\sum_{u<v}d(u,v)/(N(N-1))$。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EditableRandomThreeStopPerimeter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    EditableRandomThreeStopPerimeter c(std::vector<int>{-1,0,1},std::vector<std::uint32_t>{0,2,3});
    assert(c.pair_sum()==10 && c.expectation()==10);
    c.set(1,1); assert(c.expectation()==8);
}
~~~
{% endraw %}
