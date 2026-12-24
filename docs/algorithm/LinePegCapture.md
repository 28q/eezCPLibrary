---
title: 隣の駒を飛び越えて取り除き指定配置を作る
documentation_of: ../../daily/algorithm/LinePegCapture.hpp
---

## 問題

長さ22以下の一次元盤と0/1配置 $P,Q$ が与えられる。駒が隣の駒を越えて空きマスへ着地し、越えた駒を除いて $Q$ を作る手順を求める。

## API

`line_peg_capture(p,q)` は可否・飛ぶ駒の始点と着地点を返す。

非二値や長さ違いは invalid_argument。22を超えると length_error とし、不可能とは区別する。1操作で駒数が1減るので、成功する手順の長さはすべて同じ。

## 計算量

N は入力要素数。 時間 $O(N2^N)$、領域 $O(2^N)$。

## なぜ正しいか

各長さ3の並びで 110→001 または 011→100 だけを許す。盤面をビット列にし、駒数が目標に達したら一致を確認する。全遷移で駒数が減るので、失敗済み盤面を記録した深さ優先探索で完全に判定できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LinePegCapture.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,0}, q{0,0,1};
    auto s=line_peg_capture(p,q);assert(s && s->size()==1);
}
~~~
{% endraw %}
