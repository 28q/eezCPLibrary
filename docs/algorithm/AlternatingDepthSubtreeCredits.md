---
title: 配送木の下流で世代ごとに増減が反転する加算
documentation_of: ../../daily/algorithm/AlternatingDepthSubtreeCredits.hpp
---

## 問題

木のある駅に与えた増分を下流へ伝え、親子を一段下るたびに増減の符号を逆にする。更新の合間に各駅の現在量を答える。

## API

`AlternatingDepthSubtreeCredits(parent,initial)`、`add(v,x)`、`get(v)`。初期値・増分は符号付き 32 bit、結果は符号付き 64 bit。64 bit の蓄積を保証するため、更新回数は最大 $2^{31}-1$。

## 計算量

構築 $O(N)$、更新・照会 $O(\log N)$、空間 $O(N)$。

## なぜ正しいか

値を $(-1)^{\mathrm{depth}}$ 倍して扱うと、祖先からの交互符号の加算は、部分木全体への一定加算に変わる。DFS 順の連続区間に遅延加算し、照会駅の深さに応じて符号を戻す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingDepthSubtreeCredits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    AlternatingDepthSubtreeCredits net(std::vector<int>{-1,0,1},std::vector<std::int32_t>{2,3,4});
    net.add(0,5); net.add(1,2);
    assert(net.get(0)==7 && net.get(1)==0 && net.get(2)==7);
}
~~~
{% endraw %}
