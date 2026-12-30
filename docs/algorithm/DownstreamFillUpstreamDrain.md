---
title: 部分木の一括設定と根へのパスの一括解除
documentation_of: ../../daily/algorithm/DownstreamFillUpstreamDrain.hpp
---

## 問題

木の各貯水槽が空の状態から、指定槽の下流全体を満たす、指定槽から根までを空にする、指定槽が満水か調べるという操作を処理する。

## API

`DownstreamFillUpstreamDrain(parent)`。`fill(v)` は v を含む全子孫を満たし、`drain(v)` は v から根までを空にする。`full(v)` が現在の状態を返す。初期状態は全て空。

## 計算量

構築 $O(N)$、更新・照会 $O(\log N)$、空間 $O(N)$。

## なぜ正しいか

ある点が水を得る最後の時刻は、その点が属する部分木への一括充填の最終時刻。失う最後の時刻は、その点の部分木内で行った排水の最終時刻。前者は部分木への時刻上書きと一点取得、後者は排水点の時刻と部分木最大で保てる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DownstreamFillUpstreamDrain.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    DownstreamFillUpstreamDrain net(std::vector<int>{-1,0,0});
    net.fill(0); net.drain(1);
    assert(!net.full(0) && !net.full(1) && net.full(2));
}
~~~
{% endraw %}
